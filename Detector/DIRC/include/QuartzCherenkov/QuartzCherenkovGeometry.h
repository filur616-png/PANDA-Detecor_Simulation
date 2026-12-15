// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef QUARTZ_CHERENKOV_GEOMETRY_H
#define QUARTZ_CHERENKOV_GEOMETRY_H


#include "globals.hh"

class G4LogicalVolume;

class QuartzCherenkovGeometry
{
public:
  QuartzCherenkovGeometry() = default;
  ~QuartzCherenkovGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fBarLogical = nullptr;
  G4LogicalVolume* fPrismLogical = nullptr;
  G4LogicalVolume* fDiskLogical = nullptr;
  G4LogicalVolume* fPrismRingLogical = nullptr;
};

#endif
