// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "GemStation/GemStationSD.h"
#include "GemStation/GemStationOutput.h"
#include "GemStation/GemStationOutput.h"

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

GemStationSD::GemStationSD(const G4String& sdName)
  : PandaSD(sdName, GemStationOutput::Instance())
{
}

namespace
{
  G4int StationIndex(const std::string& label)
  {
    const auto& names = GemStationOutput::StationNames();
    for (std::size_t i = 0; i < names.size(); ++i)
    {
      if (names[i] == label) return static_cast<G4int>(i);
    }
    return -1;
  }
}

void GemStationSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(StationIndex(s.subDetector) + 1));
  cols.push_back(Num(DedxKeVPerCm(s)));
}

void GemStationSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  const std::size_t n = GemStationOutput::StationNames().size();
  std::vector<G4int> nHits(n, 0);
  std::vector<double> edep(n, 0.0);

  for (const auto& h : hits)
  {
    const G4int index = StationIndex(h.subDetector);
    if (index < 0) continue;
    nHits[index] += 1;
    edep[index] += h.edep;
  }

  G4int stationsHit = 0;
  for (G4int v : nHits)
  {
    cols.push_back(Int(v));
    if (v > 0) ++stationsHit;
  }
  for (double v : edep)
  {
    cols.push_back(Num(v / GeV));
  }
  cols.push_back(Int(stationsHit));
}
