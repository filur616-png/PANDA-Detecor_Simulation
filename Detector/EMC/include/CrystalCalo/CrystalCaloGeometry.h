// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef CRYSTAL_CALO_GEOMETRY_H
#define CRYSTAL_CALO_GEOMETRY_H


#include "globals.hh"

class G4LogicalVolume;

class CrystalCaloGeometry
{
public:
  CrystalCaloGeometry() = default;
  ~CrystalCaloGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fEMCBarrelLogical = nullptr;
  G4LogicalVolume* fEMCForwardLogical = nullptr;
  G4LogicalVolume* fEMCBackwardLogical = nullptr;
};

#endif
