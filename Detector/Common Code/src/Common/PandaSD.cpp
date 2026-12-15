// ##########################################################################
// This code implements a so-called Sensitive Detector. Its task is to record when 
// particles pass through the detector's sensitive volumes, collect information 
// regarding the particles' motion and energy, and forward this information to 
// DetectorOutput, which saves it into CSV files.
// 
// It is this class that links Geant4’s particle transport with the custom 
// system for recording and saving detector hits.
// ##########################################################################

#include "Common/PandaSD.h"

#include <algorithm>
#include <cstdlib>
#include <set>

#include "G4Event.hh"
#include "G4EventManager.hh"
#include "G4LogicalVolume.hh"
#include "G4NavigationHistory.hh"
#include "G4OpticalPhoton.hh"
#include "G4ParticleDefinition.hh"
#include "G4PhysicalConstants.hh"
#include "G4Run.hh"
#include "G4RunManager.hh"
#include "G4Step.hh"
#include "G4StepPoint.hh"
#include "G4SystemOfUnits.hh"
#include "G4TouchableHandle.hh"
#include "G4Track.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VProcess.hh"

namespace
{
  
  constexpr G4int kOpticalPhotonPdg = 50000050;

 
  constexpr G4double kHcEVnm = 1239.84198;
}

// ============================================================
// 
// ============================================================

PandaSD::PandaSD(const G4String& sdName, DetectorOutput& output)
  : G4VSensitiveDetector(sdName),
    fOutput(output)
{
}

void PandaSD::AddVolume(const G4LogicalVolume* logical,
                        const std::string& subDetector)
{
  if (logical != nullptr)
  {
    fLabels[logical] = subDetector;
  }
}

const std::string& PandaSD::LabelOf(const G4LogicalVolume* logical) const
{
  const auto it = fLabels.find(logical);
  if (it != fLabels.end())
  {
    return it->second;
  }
  return fEmptyLabel;
}

// ============================================================
// 
// ============================================================

void PandaSD::Initialize(G4HCofThisEvent*)
{
  fHits.clear();
  fOpen = false;
  fOpenVolume = nullptr;

  auto* eventManager = G4EventManager::GetEventManager();
  const G4Event* event =
    (eventManager != nullptr) ? eventManager->GetConstCurrentEvent()
                              : nullptr;
  fEventID = (event != nullptr) ? event->GetEventID() : -1;

  const auto* runManager = G4RunManager::GetRunManager();
  const G4Run* run =
    (runManager != nullptr) ? runManager->GetCurrentRun() : nullptr;
  fRunID = (run != nullptr) ? run->GetRunID() : 0;

  BeginEvent();
}

// ============================================================
// 
// ============================================================

G4bool PandaSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
  if (!Accept(step))
  {
    return false;
  }

  const G4Track* track = step->GetTrack();
  const G4StepPoint* pre = step->GetPreStepPoint();
  const G4VPhysicalVolume* volume =
    pre->GetTouchableHandle()->GetVolume();

  const G4bool continuing =
    fOpen &&
    fCurrent.trackID == track->GetTrackID() &&
    fOpenVolume == volume &&
    pre->GetStepStatus() != fGeomBoundary;

  if (!continuing)
  {
    if (fOpen)
    {
      CloseSegment();
    }
    OpenSegment(step);
  }

  UpdateSegment(step);

  const G4StepPoint* post = step->GetPostStepPoint();
  if (post->GetStepStatus() == fGeomBoundary ||
      track->GetTrackStatus() != fAlive)
  {
    CloseSegment();
  }

  return true;
}

// ============================================================
// 
// ============================================================

void PandaSD::OpenSegment(const G4Step* step)
{
  const G4Track* track = step->GetTrack();
  const G4StepPoint* pre = step->GetPreStepPoint();
  const G4TouchableHandle touchable = pre->GetTouchableHandle();
  const G4VPhysicalVolume* volume = touchable->GetVolume();
  const G4LogicalVolume* logical = volume->GetLogicalVolume();
  const G4ParticleDefinition* particle = track->GetDefinition();

  fCurrent = HitSegment();
  fOpen = true;
  fOpenVolume = volume;
  fOpenTransform = touchable->GetHistory()->GetTopTransform();

  HitSegment& s = fCurrent;

  s.trackID = track->GetTrackID();
  s.parentID = track->GetParentID();
  s.isOptical = (particle == G4OpticalPhoton::OpticalPhotonDefinition());
  s.pdg = s.isOptical ? kOpticalPhotonPdg : particle->GetPDGEncoding();
  s.charge = particle->GetPDGCharge();
  s.mass = particle->GetPDGMass();
  s.creatorProcess = (track->GetCreatorProcess() != nullptr)
                       ? track->GetCreatorProcess()->GetProcessName()
                       : "primary";

  const std::string& label = LabelOf(logical);
  s.subDetector = label.empty() ? logical->GetName() : label;
  s.volume = logical->GetName();
  s.copyNo = touchable->GetCopyNumber(0);
  s.copyParent =
    (touchable->GetHistoryDepth() >= 2) ? touchable->GetCopyNumber(1) : -1;

  s.posIn = pre->GetPosition();
  s.momIn = pre->GetMomentum();
  s.vertexPos = track->GetVertexPosition();
  s.vertexDir = track->GetVertexMomentumDirection();

  s.ekinIn = pre->GetKineticEnergy();
  s.beta = pre->GetBeta();
  s.timeIn = pre->GetGlobalTime();
  s.localTimeIn = pre->GetLocalTime();
  s.trackLenIn = track->GetTrackLength() - step->GetStepLength();
}

void PandaSD::UpdateSegment(const G4Step* step)
{
  const G4StepPoint* post = step->GetPostStepPoint();

  fCurrent.edep += step->GetTotalEnergyDeposit();
  fCurrent.stepLength += step->GetStepLength();
  fCurrent.nSteps += 1;
  fCurrent.posOut = post->GetPosition();
  fCurrent.timeOut = post->GetGlobalTime();
}

void PandaSD::CloseSegment()
{
  if (!fOpen)
  {
    return;
  }

  fCurrent.localIn = fOpenTransform.TransformPoint(fCurrent.posIn);
  fCurrent.localOut = fOpenTransform.TransformPoint(fCurrent.posOut);


  const G4bool keep = fCurrent.isOptical || fCurrent.edep > 0.0;

  if (keep)
  {
    std::vector<std::string> extras;
    FillHitExtras(fCurrent, extras);
    fOutput.WriteHit(fRunID, fEventID, fCurrent, extras);

    fHits.push_back(fCurrent);
  }

  fOpen = false;
  fOpenVolume = nullptr;
}

// ============================================================
// 
// ============================================================

void PandaSD::EndOfEvent(G4HCofThisEvent*)
{
  if (fOpen)
  {
    CloseSegment();
  }

  EventSummary summary;
  summary.nHits = static_cast<G4int>(fHits.size());
  summary.tFirst = std::numeric_limits<double>::quiet_NaN();
  summary.tLast = std::numeric_limits<double>::quiet_NaN();

  std::set<G4int> tracks;
  std::set<G4int> primaries;

  for (const auto& h : fHits)
  {
    tracks.insert(h.trackID);
    if (h.parentID == 0)
    {
      primaries.insert(h.trackID);
    }

    summary.edepTotal += h.edep;

    if (std::isnan(summary.tFirst) || h.timeIn < summary.tFirst)
    {
      summary.tFirst = h.timeIn;
    }
    if (std::isnan(summary.tLast) || h.timeOut > summary.tLast)
    {
      summary.tLast = h.timeOut;
    }
  }

  summary.nTracks = static_cast<G4int>(tracks.size());
  summary.nPrimaryTracks = static_cast<G4int>(primaries.size());

  std::vector<std::string> extras;
  FillEventExtras(fHits, extras);
  fOutput.WriteEvent(fRunID, fEventID, summary, extras);

  fHits.clear();
}

// ============================================================
// 
// ============================================================

std::vector<std::string> PandaSD::OpticalColumnNames()
{
  return {
    "is_optical", "wavelength_nm", "creator_process",
    "vtx_x_cm", "vtx_y_cm", "vtx_z_cm",
    "vtx_dx", "vtx_dy", "vtx_dz"
  };
}

void PandaSD::FillOpticalColumns(const HitSegment& s,
                                 std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(s.isOptical ? 1 : 0));
  cols.push_back(Num(WavelengthNm(s)));
  cols.push_back(Text(s.creatorProcess));
  cols.push_back(Num(s.vertexPos.x() / cm));
  cols.push_back(Num(s.vertexPos.y() / cm));
  cols.push_back(Num(s.vertexPos.z() / cm));
  cols.push_back(Num(s.vertexDir.x()));
  cols.push_back(Num(s.vertexDir.y()));
  cols.push_back(Num(s.vertexDir.z()));
}

std::string PandaSD::ParticleClass(const HitSegment& s)
{
  if (s.isOptical)        return "optical";
  if (s.pdg == 22)        return "gamma";
  if (s.pdg == 11 || s.pdg == -11) return "electron";
  if (s.pdg == 13 || s.pdg == -13) return "muon";
  if (s.pdg == 2112)      return "neutron";
  if (s.charge != 0.0)    return "charged_hadron";
  return "other_neutral";
}

G4int PandaSD::DigitsIn(const std::string& name)
{
  const auto first = name.find_first_of("0123456789");
  if (first == std::string::npos)
  {
    return -1;
  }
  return std::atoi(name.c_str() + first);
}

G4double PandaSD::DedxKeVPerCm(const HitSegment& s)
{
  if (s.stepLength <= 0.0)
  {
    return std::numeric_limits<double>::quiet_NaN();
  }
  return (s.edep / keV) / (s.stepLength / cm);
}

G4double PandaSD::WavelengthNm(const HitSegment& s)
{
  if (s.isOptical && s.ekinIn > 0.0)
  {
    return kHcEVnm / (s.ekinIn / eV);
  }
  return std::numeric_limits<double>::quiet_NaN();
}

G4double PandaSD::BetaTof(const HitSegment& s)
{
  if (s.localTimeIn <= 0.0)
  {
    return std::numeric_limits<double>::quiet_NaN();
  }
  return s.trackLenIn / (c_light * s.localTimeIn);
}
