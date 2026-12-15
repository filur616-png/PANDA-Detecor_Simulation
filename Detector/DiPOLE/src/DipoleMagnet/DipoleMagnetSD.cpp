// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "DipoleMagnet/DipoleMagnetSD.h"
#include "DipoleMagnet/DipoleMagnetOutput.h"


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

DipoleMagnetSD::DipoleMagnetSD(const G4String& sdName)
  : PandaSD(sdName, DipoleMagnetOutput::Instance())
{
}

void DipoleMagnetSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  cols.push_back(ParticleClass(s));
}


void DipoleMagnetSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  double edep[4] = {0.0, 0.0, 0.0, 0.0};
  std::map<std::string, G4int> classes;

  for (const auto& h : hits)
  {
    if (h.subDetector == "mag1") edep[0] += h.edep;
    else if (h.subDetector == "mag2") edep[1] += h.edep;
    else if (h.subDetector == "mag3") edep[2] += h.edep;
    else if (h.subDetector == "mag4") edep[3] += h.edep;

    classes[ParticleClass(h)] += 1;
  }

  for (double e : edep) cols.push_back(Num(e / GeV));

  cols.push_back(Int(classes["gamma"]));
  cols.push_back(Int(classes["electron"]));
  cols.push_back(Int(classes["muon"]));
  cols.push_back(Int(classes["neutron"]));
  cols.push_back(Int(classes["charged_hadron"]));
  cols.push_back(Int(classes["other_neutral"]));
}
