// ##############################################################
// This code is responsible for analyzing particle hits within the detector’s sensitive 
// volumes and compiling detector-specific information.
// 
// It builds upon the common class PandaSD, which handles the basic registration of hits. 
// This class adds information specific to the detector—most notably particle classification 
// and energy deposition within the various volumes.
// ##############################################################

#include "VertexPixel/VertexPixelSD.h"
#include "VertexPixel/VertexPixelOutput.h"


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

VertexPixelSD::VertexPixelSD(const G4String& sdName)
  : PandaSD(sdName, VertexPixelOutput::Instance())
{
}

namespace
{
  std::string LayerName(const std::string& volume)
  {
    const std::string suffix = "_Logical";
    if (volume.size() > suffix.size() &&
        volume.compare(volume.size() - suffix.size(),
                       suffix.size(), suffix) == 0)
    {
      return volume.substr(0, volume.size() - suffix.size());
    }
    return volume;
  }
}

void VertexPixelSD::FillHitExtras(const HitSegment& s,
                          std::vector<std::string>& cols)
{
  cols.push_back(PandaCsv::Text(LayerName(s.volume)));
}

void VertexPixelSD::FillEventExtras(const std::vector<HitSegment>& hits,
                            std::vector<std::string>& cols)
{
  using namespace PandaCsv;

  G4int nBarrel = 0, nDisk = 0;
  double eBarrel = 0.0, eDisk = 0.0;
  std::set<G4int> sensors;
  std::set<std::string> layers;

  for (const auto& h : hits)
  {
    if (h.subDetector == "disk") { ++nDisk; eDisk += h.edep; }
    else { ++nBarrel; eBarrel += h.edep; }

    sensors.insert(h.copyNo);
    layers.insert(h.volume);
  }

  cols.push_back(Int(nBarrel));
  cols.push_back(Int(nDisk));
  cols.push_back(Num(eBarrel / GeV));
  cols.push_back(Num(eDisk / GeV));
  cols.push_back(Int(static_cast<long long>(sensors.size())));
  cols.push_back(Int(static_cast<long long>(layers.size())));
}
