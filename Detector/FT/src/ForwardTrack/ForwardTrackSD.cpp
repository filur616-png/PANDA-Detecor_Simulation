// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "ForwardTrack/ForwardTrackSD.h"
#include "ForwardTrack/ForwardTrackOutput.h"
#include "ForwardTrack/ForwardTrackOutput.h"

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

ForwardTrackSD::ForwardTrackSD(const G4String& sdName)
  : PandaSD(sdName, ForwardTrackOutput::Instance())
{
}

namespace
{
  G4int StationIndex(const std::string& label)
  {
    const auto& names = ForwardTrackOutput::StationNames();
    for (std::size_t i = 0; i < names.size(); ++i)
    {
      if (names[i] == label) return static_cast<G4int>(i);
    }
    return -1;
  }
}

void ForwardTrackSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(StationIndex(s.subDetector) + 1));
  cols.push_back(Num(DedxKeVPerCm(s)));
}

void ForwardTrackSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  std::vector<G4int> perStation(ForwardTrackOutput::StationNames().size(), 0);

  for (const auto& h : hits)
  {
    const G4int index = StationIndex(h.subDetector);
    if (index >= 0) perStation[index] += 1;
  }

  G4int stationsHit = 0;
  for (G4int n : perStation)
  {
    cols.push_back(Int(n));
    if (n > 0) ++stationsHit;
  }
  cols.push_back(Int(stationsHit));
}
