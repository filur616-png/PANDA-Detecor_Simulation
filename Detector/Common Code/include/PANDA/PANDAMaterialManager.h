// ###########################################################
// This code defines the class PANDAMaterialManager, which is responsible 
// for managing and providing the materials used in PANDA detectors within Geant4.
// 
// It is a helper class that allows materials to be defined in one place 
// and subsequently reused when building various detector geometries.
// ###########################################################


#ifndef PANDAMATERIALMANAGER_H
#define PANDAMATERIALMANAGER_H

class G4Material;

class PANDAMaterialManager
{
public:
    static void DefineMaterials();

    static G4Material* GetMaterial(const char* name);
};

#endif
