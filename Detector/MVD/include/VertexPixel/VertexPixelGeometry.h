// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef VERTEX_PIXEL_GEOMETRY_H
#define VERTEX_PIXEL_GEOMETRY_H

#include "globals.hh"
#include <vector>

class G4LogicalVolume;

class VertexPixelGeometry
{
public:
  VertexPixelGeometry() = default;
  ~VertexPixelGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  G4LogicalVolume* fMotherLogical = nullptr;
  std::vector<G4LogicalVolume*> fSensitiveVolumes;
};

#endif
