// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "AerogelRing/AerogelRingSD.h"
#include "AerogelRing/AerogelRingOutput.h"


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
// AerogelRing: detektorspecifika kolumner
// ============================================================

AerogelRingSD::AerogelRingSD(const G4String& sdName)
  : PandaSD(sdName, AerogelRingOutput::Instance())
{
}

void AerogelRingSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  FillOpticalColumns(s, cols);
}

namespace
{

  void AppendRingColumns(const std::vector<std::pair<double, double>>& pts,
                         std::vector<std::string>& cols)
  {
    using namespace PandaCsv;

    if (pts.empty())
    {
      for (int i = 0; i < 4; ++i) cols.push_back("");
      return;
    }

    double cx = 0.0, cy = 0.0;
    for (const auto& p : pts) { cx += p.first; cy += p.second; }
    cx /= pts.size();
    cy /= pts.size();

    RunningStat radius;
    for (const auto& p : pts)
    {
      radius.Add(std::hypot(p.first - cx, p.second - cy));
    }

    cols.push_back(Num(cx));
    cols.push_back(Num(cy));
    cols.push_back(Num(radius.Mean()));
    cols.push_back(Num(radius.Rms()));
  }
}

void AerogelRingSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  G4int nCharged = 0;
  std::set<G4int> seen1, seen2;
  std::vector<std::pair<double, double>> pts1, pts2;
  RunningStat time, wavelength;

  for (const auto& h : hits)
  {
    if (!h.isOptical)
    {
      ++nCharged;
      continue;
    }

    const G4bool det1 = (h.subDetector == "photonDet1");
    const G4bool det2 = (h.subDetector == "photonDet2");
    if (!det1 && !det2) continue;

    auto& seen = det1 ? seen1 : seen2;
    if (!seen.insert(h.trackID).second) continue;

    (det1 ? pts1 : pts2).emplace_back(h.posIn.x() / cm, h.posIn.y() / cm);
    time.Add(h.timeIn / ns);
    wavelength.Add(WavelengthNm(h));
  }

  cols.push_back(Int(static_cast<long long>(seen1.size())));
  cols.push_back(Int(static_cast<long long>(seen2.size())));
  cols.push_back(Int(nCharged));
  cols.push_back(Num(wavelength.Mean()));
  cols.push_back(Num(time.Mean()));
  cols.push_back(Num(time.Rms()));

  AppendRingColumns(pts1, cols);
  AppendRingColumns(pts2, cols);
}
