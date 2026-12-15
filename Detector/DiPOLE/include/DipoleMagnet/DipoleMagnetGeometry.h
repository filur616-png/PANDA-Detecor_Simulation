// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef DIPOLE_MAGNET_GEOMETRY_H
#define DIPOLE_MAGNET_GEOMETRY_H

#include "globals.hh"
#include "G4LogicalVolume.hh"

class G4LogicalVolume;

class DipoleMagnetGeometry
{
public:
  DipoleMagnetGeometry() = default;
  ~DipoleMagnetGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fUpperMagnetLogical = nullptr;
  G4LogicalVolume* fLowerMagnetLogical = nullptr;
  G4LogicalVolume* fSolidHole1Logical = nullptr;
  G4LogicalVolume* fSolidHole2Logical = nullptr;
};

#endif
