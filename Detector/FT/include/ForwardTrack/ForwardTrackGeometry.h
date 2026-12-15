// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef FORWARD_TRACK_GEOMETRY_H
#define FORWARD_TRACK_GEOMETRY_H

#include "globals.hh"
#include <vector>

class G4LogicalVolume;

class ForwardTrackGeometry
{
public:
  ForwardTrackGeometry() = default;
  ~ForwardTrackGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  struct SensitiveVolume
  {
    G4LogicalVolume* logicalVolume = nullptr;
    const char* detectorName = nullptr;
  };
  std::vector<SensitiveVolume> fSensitiveVolumes;
};

#endif
