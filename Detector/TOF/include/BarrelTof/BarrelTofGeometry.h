// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef BARREL_TOF_GEOMETRY_H
#define BARREL_TOF_GEOMETRY_H


#include "globals.hh"
#include <vector>

class G4LogicalVolume;

class BarrelTofGeometry
{
public:
  BarrelTofGeometry() = default;
  ~BarrelTofGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  struct TOFSensitiveVolume
  {
    G4LogicalVolume* logicalVolume = nullptr;
    G4String detectorName;
  };
  std::vector<TOFSensitiveVolume> fSensitiveVolumes;
};

#endif
