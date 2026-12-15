// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "QuartzCherenkov/QuartzCherenkovSD.h"
#include "QuartzCherenkov/QuartzCherenkovOutput.h"


#include <set>
#include <map>
#include <algorithm>
#include <cmath>

#include "G4LogicalVolume.hh"
#include "G4OpticalPhoton.hh"
#include "G4PhysicalConstants.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4Track.hh"
#include "G4TouchableHandle.hh"
#include "G4VPhysicalVolume.hh"

// ============================================================
// 
// ============================================================

QuartzCherenkovSD::QuartzCherenkovSD(const G4String& sdName)
  : PandaSD(sdName, QuartzCherenkovOutput::Instance())
{
}

G4bool QuartzCherenkovSD::Accept(const G4Step* step)
{
  const G4Track* track = step->GetTrack();

  if (track->GetDefinition() != G4OpticalPhoton::OpticalPhotonDefinition())
  {
    return true;
  }

  const G4LogicalVolume* logical =
    step->GetPreStepPoint()->GetTouchableHandle()
      ->GetVolume()->GetLogicalVolume();

  if (LabelOf(logical) == "Bar")
  {
    if (track->GetCurrentStepNumber() == 1)
    {
      ++fPhotonsProducedInBar;
    }
    return false;
  }

  return true;
}

void QuartzCherenkovSD::BeginEvent()
{
  fPhotonsProducedInBar = 0;
}

void QuartzCherenkovSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  FillOpticalColumns(s, cols);
}

void QuartzCherenkovSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  G4int nChargedBar = 0;
  std::set<G4int> bars;
  std::set<G4int> prism, ring, disk;
  RunningStat time, wavelength;

  for (const auto& h : hits)
  {
    if (!h.isOptical)
    {
      if (h.subDetector == "Bar")
      {
        ++nChargedBar;
        bars.insert(h.copyNo);
      }
      continue;
    }

    std::set<G4int>* target = nullptr;
    if (h.subDetector == "Prism") target = &prism;
    else if (h.subDetector == "PrismRing") target = &ring;
    else if (h.subDetector == "Disk") target = &disk;

    if (target != nullptr && target->insert(h.trackID).second)
    {
      time.Add(h.timeIn / ns);
      wavelength.Add(WavelengthNm(h));
    }
  }

  cols.push_back(Int(fPhotonsProducedInBar));
  cols.push_back(Int(nChargedBar));
  cols.push_back(Int(static_cast<long long>(bars.size())));
  cols.push_back(Int(static_cast<long long>(prism.size())));
  cols.push_back(Int(static_cast<long long>(ring.size())));
  cols.push_back(Int(static_cast<long long>(disk.size())));
  cols.push_back(Int(static_cast<long long>(
    prism.size() + ring.size() + disk.size())));
  cols.push_back(Num(time.Mean()));
  cols.push_back(Num(time.Rms()));
  cols.push_back(Num(wavelength.Mean()));
}
