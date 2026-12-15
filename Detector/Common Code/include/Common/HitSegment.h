// #################################################################
// This code, HitSegment, represents a particle's path through a sensitive volume, 
// from entry to exit.
// All values ​​are stored in Geant4's internal units; the conversion 
// to specific units (cm, GeV, ns) takes place only when writing to the CSV file.
// #################################################################

#ifndef PANDA_HIT_SEGMENT_H
#define PANDA_HIT_SEGMENT_H

#include <string>

#include "G4ThreeVector.hh"
#include "globals.hh"

struct HitSegment
{
 
  G4int hitID = -1;

  
  G4int trackID = 0;
  G4int parentID = 0;      
  G4int pdg = 0;
  G4double charge = 0.0;
  G4double mass = 0.0;
  G4bool isOptical = false;
  std::string creatorProcess;

  
  std::string subDetector;
  std::string volume;
  G4int copyNo = -1;       
  G4int copyParent = -1;   

  
  G4ThreeVector posIn;
  G4ThreeVector posOut;
  G4ThreeVector localIn;   
  G4ThreeVector localOut;
  G4ThreeVector momIn;
  G4ThreeVector vertexPos;
  G4ThreeVector vertexDir;

  
  G4double ekinIn = 0.0;
  G4double beta = 0.0;
  G4double timeIn = 0.0;       
  G4double timeOut = 0.0;
  G4double localTimeIn = 0.0;  
  G4double trackLenIn = 0.0;   

  
  G4double stepLength = 0.0;
  G4double edep = 0.0;
  G4int nSteps = 0;
};

#endif
