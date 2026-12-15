// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef GEM_STATION_GEOMETRY_H
#define GEM_STATION_GEOMETRY_H

#include "globals.hh"
#include <vector>

class G4LogicalVolume;

class GemStationGeometry
{
public:
  GemStationGeometry() = default;
  ~GemStationGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  struct GEMSensitiveVolume
  {
    G4LogicalVolume* logicalVolume = nullptr;
    const char* detectorName = nullptr;
  };
  std::vector<GEMSensitiveVolume> fSensitiveVolumes;
};

#endif
