// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef SHASHLIK_CALO_GEOMETRY_H
#define SHASHLIK_CALO_GEOMETRY_H

#include "globals.hh"
#include "G4ThreeVector.hh"

class G4LogicalVolume;

class ShashlikCaloGeometry
{
public:
  ShashlikCaloGeometry() = default;
  ~ShashlikCaloGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fScintillatorLogical = nullptr;
};

#endif
