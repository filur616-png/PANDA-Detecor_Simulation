// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "ShashlikCalo/ShashlikCaloSD.h"
#include "ShashlikCalo/ShashlikCaloOutput.h"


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

ShashlikCaloSD::ShashlikCaloSD(const G4String& sdName)
  : PandaSD(sdName, ShashlikCaloOutput::Instance())
{
}

G4double ShashlikCaloSD::DepthOf(const HitSegment& s)
{
  const G4double layerThickness = kLeadThickness + kScintThickness;
  return LayerOf(s) * layerThickness + kLeadThickness
         + 0.5 * kScintThickness;
}

void ShashlikCaloSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  cols.push_back(Int(LayerOf(s)));
  cols.push_back(Int(CellOf(s)));
  cols.push_back(Num(DepthOf(s) / cm));
}

void ShashlikCaloSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  std::map<G4int, double> moduleEnergy;
  std::set<std::pair<G4int, G4int>> cells;

  double sumW = 0.0, sumDepth = 0.0, sumX = 0.0, sumY = 0.0;

  for (const auto& h : hits)
  {
    moduleEnergy[h.copyParent] += h.edep;
    cells.insert({h.copyParent, h.copyNo});

    const G4ThreeVector mid = 0.5 * (h.posIn + h.posOut);
    sumW += h.edep;
    sumDepth += h.edep * DepthOf(h);
    sumX += h.edep * mid.x();
    sumY += h.edep * mid.y();
  }

  cols.push_back(Int(static_cast<long long>(moduleEnergy.size())));
  cols.push_back(Int(static_cast<long long>(cells.size())));

  if (sumW <= 0.0)
  {
    for (int i = 0; i < 7; ++i) cols.push_back("");
    return;
  }

  G4int maxModule = -1;
  double eMax = 0.0;
  for (const auto& kv : moduleEnergy)
  {
    if (kv.second > eMax) { eMax = kv.second; maxModule = kv.first; }
  }

  const double xc = sumX / sumW;
  const double yc = sumY / sumW;
  double sumR2 = 0.0;
  for (const auto& h : hits)
  {
    const G4ThreeVector mid = 0.5 * (h.posIn + h.posOut);
    sumR2 += h.edep * ((mid.x() - xc) * (mid.x() - xc) +
                       (mid.y() - yc) * (mid.y() - yc));
  }

  cols.push_back(Num(eMax / GeV));
  cols.push_back(Int(maxModule));
  cols.push_back(Num(eMax / sumW));
  cols.push_back(Num(sumDepth / sumW / cm));
  cols.push_back(Num(xc / cm));
  cols.push_back(Num(yc / cm));
  cols.push_back(Num(std::sqrt(sumR2 / sumW) / cm));
}
