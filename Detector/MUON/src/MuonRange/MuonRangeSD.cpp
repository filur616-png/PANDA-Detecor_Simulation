// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "MuonRange/MuonRangeSD.h"
#include "MuonRange/MuonRangeOutput.h"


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

MuonRangeSD::MuonRangeSD(const G4String& sdName)
  : PandaSD(sdName, MuonRangeOutput::Instance())
{
}

void MuonRangeSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(DigitsIn(s.volume)));
  cols.push_back(Int((s.pdg == 13 || s.pdg == -13) ? 1 : 0));
}

void MuonRangeSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  const char* regions[3] = {"barrel", "cap", "wall"};

  G4int nHits[3] = {0, 0, 0};
  double edep[3] = {0.0, 0.0, 0.0};
  std::set<G4int> layers[3];
  G4int deepest[3] = {-1, -1, -1};
  G4int deepestPrimary[3] = {-1, -1, -1};
  std::set<G4int> muonTracks;

  for (const auto& h : hits)
  {
    if (h.pdg == 13 || h.pdg == -13)
    {
      muonTracks.insert(h.trackID);
    }

    for (int r = 0; r < 3; ++r)
    {
      if (h.subDetector != regions[r]) continue;

      const G4int layer = DigitsIn(h.volume);
      nHits[r] += 1;
      edep[r] += h.edep;
      layers[r].insert(layer);
      deepest[r] = std::max(deepest[r], layer);
      if (h.parentID == 0)
      {
        deepestPrimary[r] = std::max(deepestPrimary[r], layer);
      }
    }
  }

  for (int r = 0; r < 3; ++r) cols.push_back(Int(nHits[r]));
  for (int r = 0; r < 3; ++r) cols.push_back(Num(edep[r] / GeV));
  for (int r = 0; r < 3; ++r)
    cols.push_back(Int(static_cast<long long>(layers[r].size())));
  for (int r = 0; r < 3; ++r)
    cols.push_back(deepest[r] >= 0 ? Int(deepest[r]) : std::string());
  for (int r = 0; r < 3; ++r)
    cols.push_back(deepestPrimary[r] >= 0 ? Int(deepestPrimary[r])
                                          : std::string());
  cols.push_back(Int(static_cast<long long>(muonTracks.size())));
}
