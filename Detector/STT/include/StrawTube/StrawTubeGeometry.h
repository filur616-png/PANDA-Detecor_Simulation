// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef STRAW_TUBE_GEOMETRY_H
#define STRAW_TUBE_GEOMETRY_H


#include "globals.hh"
#include <vector>

class G4LogicalVolume;

class StrawTubeGeometry
{
public:
  StrawTubeGeometry() = default;
  ~StrawTubeGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:
  std::vector<G4LogicalVolume*> fSensitiveVolumes;
};

#endif
