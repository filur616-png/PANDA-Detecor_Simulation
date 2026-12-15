// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "BarrelTof/BarrelTofSD.h"
#include "BarrelTof/BarrelTofOutput.h"
#include "BarrelTof/BarrelTofOutput.h"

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
// BarrelTof: detektorspecifika kolumner
// ============================================================

BarrelTofSD::BarrelTofSD(const G4String& sdName)
  : PandaSD(sdName, BarrelTofOutput::Instance())
{
}

namespace
{
  G4int RingNumber(const std::string& label)
  {
    const auto& names = BarrelTofOutput::RingNames();
    for (std::size_t i = 0; i < names.size(); ++i)
    {
      if (names[i] == label) return static_cast<G4int>(i) + 1;
    }
    return -1;
  }
}

void BarrelTofSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(RingNumber(s.subDetector)));
  cols.push_back(Num(BetaTof(s)));
}

// "first" = träffen med lägst tid (den som en TOF-analys använder)
void BarrelTofSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  std::set<G4int> bars;
  std::set<G4int> rings;
  const HitSegment* first = nullptr;

  for (const auto& h : hits)
  {
    bars.insert(h.copyNo);
    rings.insert(RingNumber(h.subDetector));
    if (first == nullptr || h.timeIn < first->timeIn) first = &h;
  }

  cols.push_back(Int(static_cast<long long>(bars.size())));
  cols.push_back(Int(static_cast<long long>(rings.size())));

  if (first == nullptr)
  {
    for (int i = 0; i < 6; ++i) cols.push_back("");
    return;
  }

  cols.push_back(Int(first->copyNo));
  cols.push_back(Int(RingNumber(first->subDetector)));
  cols.push_back(Num(first->posIn.x() / cm));
  cols.push_back(Num(first->posIn.y() / cm));
  cols.push_back(Num(first->posIn.z() / cm));
  cols.push_back(Int(first->pdg));
}
