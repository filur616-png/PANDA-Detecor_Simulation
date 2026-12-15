// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef FORWARD_WALL_GEOMETRY_H
#define FORWARD_WALL_GEOMETRY_H

#include "globals.hh"

class G4LogicalVolume;

class ForwardWallGeometry
{
public:
  ForwardWallGeometry() = default;
  ~ForwardWallGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fFToFLogical = nullptr;
};

#endif
