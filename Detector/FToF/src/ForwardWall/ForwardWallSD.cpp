// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "ForwardWall/ForwardWallSD.h"
#include "ForwardWall/ForwardWallOutput.h"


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

ForwardWallSD::ForwardWallSD(const G4String& sdName)
  : PandaSD(sdName, ForwardWallOutput::Instance())
{
}

void ForwardWallSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  cols.push_back(PandaCsv::Num(BetaTof(s)));
}

void ForwardWallSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  const HitSegment* first = nullptr;
  for (const auto& h : hits)
  {
    if (first == nullptr || h.timeIn < first->timeIn) first = &h;
  }

  if (first == nullptr)
  {
    for (int i = 0; i < 4; ++i) cols.push_back("");
    return;
  }

  cols.push_back(Num(first->posIn.x() / cm));
  cols.push_back(Num(first->posIn.y() / cm));
  cols.push_back(Num(first->posIn.z() / cm));
  cols.push_back(Int(first->pdg));
}
