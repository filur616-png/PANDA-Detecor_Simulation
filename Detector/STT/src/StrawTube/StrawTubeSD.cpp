// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "StrawTube/StrawTubeSD.h"
#include "StrawTube/StrawTubeOutput.h"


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
// S
// ============================================================

StrawTubeSD::StrawTubeSD(const G4String& sdName)
  : PandaSD(sdName, StrawTubeOutput::Instance())
{
}


G4double StrawTubeSD::DriftRadius(const HitSegment& s)
{
  const double x0 = s.localIn.x(), y0 = s.localIn.y();
  const double dx = s.localOut.x() - x0, dy = s.localOut.y() - y0;
  const double len2 = dx * dx + dy * dy;

  double t = 0.0;
  if (len2 > 0.0)
  {
    t = -(x0 * dx + y0 * dy) / len2;
    t = std::min(1.0, std::max(0.0, t));
  }

  return std::hypot(x0 + t * dx, y0 + t * dy);
}

void StrawTubeSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(DigitsIn(s.volume)));
  cols.push_back(Num(DriftRadius(s) / mm));
  cols.push_back(Num(DedxKeVPerCm(s)));
}


void StrawTubeSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  std::set<G4int> tubes;
  std::set<G4int> layers;
  RunningStat drift;
  std::vector<double> dedx;

  for (const auto& h : hits)
  {
    tubes.insert(h.copyNo);
    layers.insert(DigitsIn(h.volume));
    drift.Add(DriftRadius(h) / mm);

    if (h.charge != 0.0)
    {
      const double d = DedxKeVPerCm(h);
      if (std::isfinite(d)) dedx.push_back(d);
    }
  }

  cols.push_back(Int(static_cast<long long>(tubes.size())));
  cols.push_back(Int(static_cast<long long>(layers.size())));
  cols.push_back(Num(drift.Mean()));

  if (dedx.empty())
  {
    cols.push_back("");
    return;
  }

  std::sort(dedx.begin(), dedx.end());
  const std::size_t keep =
    std::max<std::size_t>(1, static_cast<std::size_t>(0.7 * dedx.size()));

  double sum = 0.0;
  for (std::size_t i = 0; i < keep; ++i) sum += dedx[i];
  cols.push_back(Num(sum / keep));
}
