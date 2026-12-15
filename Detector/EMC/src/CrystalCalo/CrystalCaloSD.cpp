// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "CrystalCalo/CrystalCaloSD.h"
#include "CrystalCalo/CrystalCaloOutput.h"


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

CrystalCaloSD::CrystalCaloSD(const G4String& sdName)
  : PandaSD(sdName, CrystalCaloOutput::Instance())
{
}

G4bool CrystalCaloSD::IsElectromagnetic(const HitSegment& s)
{
  return s.pdg == 11 || s.pdg == -11 || s.pdg == 22;
}

void CrystalCaloSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  cols.push_back(PandaCsv::Num(IsElectromagnetic(s) ? s.edep / GeV : 0.0));
}

void CrystalCaloSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  double edepRegion[3] = {0.0, 0.0, 0.0};
  G4int nRegion[3] = {0, 0, 0};
  double edepEM = 0.0;

  double sumW = 0.0;
  G4ThreeVector sumPos(0.0, 0.0, 0.0);
  double sumT = 0.0;

  for (const auto& h : hits)
  {
    G4int region = -1;
    if (h.subDetector == "gemc") region = 0;
    else if (h.subDetector == "dEMCfw") region = 1;
    else if (h.subDetector == "dEMCbw") region = 2;

    if (region >= 0)
    {
      edepRegion[region] += h.edep;
      nRegion[region] += 1;
    }

    if (IsElectromagnetic(h))
    {
      edepEM += h.edep;
    }

    const G4ThreeVector mid = 0.5 * (h.posIn + h.posOut);
    sumW += h.edep;
    sumPos += h.edep * mid;
    sumT += h.edep * h.timeIn;
  }

  cols.push_back(Num(edepRegion[0] / GeV));
  cols.push_back(Num(edepRegion[1] / GeV));
  cols.push_back(Num(edepRegion[2] / GeV));
  cols.push_back(Num(edepEM / GeV));
  cols.push_back(Int(nRegion[0]));
  cols.push_back(Int(nRegion[1]));
  cols.push_back(Int(nRegion[2]));

  if (sumW > 0.0)
  {
    const G4ThreeVector c = sumPos / sumW;
    cols.push_back(Num(c.x() / cm));
    cols.push_back(Num(c.y() / cm));
    cols.push_back(Num(c.z() / cm));
    cols.push_back(Num(c.theta() / deg));
    cols.push_back(Num(c.phi() / deg));
    cols.push_back(Num(sumT / sumW / ns));
  }
  else
  {
    for (int i = 0; i < 6; ++i) cols.push_back("");
  }
}
