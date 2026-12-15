// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef AEROGEL_RING_GEOMETRY_H
#define AEROGEL_RING_GEOMETRY_H

#include "globals.hh"

class G4LogicalVolume;

class AerogelRingGeometry
{
public:
  AerogelRingGeometry() = default;
  ~AerogelRingGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fPhoton1L = nullptr;
  G4LogicalVolume* fPhoton2L = nullptr;
};

#endif
