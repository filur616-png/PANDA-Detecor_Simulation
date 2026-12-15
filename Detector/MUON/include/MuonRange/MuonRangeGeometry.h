// ################################################################
// This code declares the class's functions and variables, which are then implemented in 
// DipoleMagnetGeometry.cpp.
//
// It describes which functions and data the class has access to.
// ################################################################

#ifndef MUON_RANGE_GEOMETRY_H
#define MUON_RANGE_GEOMETRY_H

#include "globals.hh"

class G4LogicalVolume;

class MuonRangeGeometry
{
public:
  MuonRangeGeometry() = default;
  ~MuonRangeGeometry() = default;

  void Construct(G4LogicalVolume* worldL);

  void ConstructSDandField();

private:

};

#endif
