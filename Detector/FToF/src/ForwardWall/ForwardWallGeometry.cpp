// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "ForwardWall/ForwardWallGeometry.h"
#include "ForwardWall/ForwardWallSD.h"
#include "ForwardWall/ForwardWallOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "PANDA/PANDAMaterialManager.h"

#include "G4Material.hh"
#include "G4Box.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"

#include "G4SDManager.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4Exception.hh"
#include "G4ios.hh"

// -----------------------------------------------------------------------------
// Construct
// -----------------------------------------------------------------------------

void ForwardWallGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception(
       "ForwardWallGeometry::Construct",
       "FTOF001",
       FatalException,
       "worldL is nullptr."
    );
    return;
  }

  G4cout << "ForwardWallGeometry: bygger FToF-väggen..." << G4endl;

  G4Material* BC408 =
     PANDAMaterialManager::GetMaterial("BC408");
  if (BC408 == nullptr)
  {
    G4Exception(
       "ForwardWallGeometry::Construct",
       "FTOF002",
       FatalException,
       "Could not retrieve BC408 material."
    );
    return;
  }

  const G4double px = 5600.0 * mm;
  const G4double py = 1400.0 * mm;
  const G4double pz = 25.0 * mm;

  const G4double holeX = 200.0 * mm;
  const G4double holeY = 200.0 * mm;
  const G4double holeZ = 26.0 * mm;

  auto* wall = new G4Box( "FToFWallSolid", px / 2.0, py / 2.0, pz / 2.0);

  auto* hole = new G4Box( "FToFBeamHoleSolid", holeX / 2.0, holeY / 2.0, holeZ / 2.0);

  auto* wallWithHole = new G4SubtractionSolid("FToFWallWithHole",wall,hole);

  fFToFLogical = new G4LogicalVolume(wallWithHole,BC408, "FToFWallLogical");

  new G4PVPlacement(nullptr,G4ThreeVector(0.0, 0.0, 7000.0 * mm),fFToFLogical,"FToFWall",
     worldL,false,0,false);

  auto* visAttributes =
     new G4VisAttributes(G4Colour(1.0, 0.0, 1.0, 1.0));

  visAttributes->SetVisibility(true);
  visAttributes->SetForceSolid(true);

  fFToFLogical->SetVisAttributes(visAttributes);

  G4cout << "ForwardWallGeometry: FToF-väggen skapad." << G4endl;
}

// -----------------------------------------------------------------------------
// Sensitive detector
// -----------------------------------------------------------------------------

void ForwardWallGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new ForwardWallSD("ForwardWallSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "ForwardWallGeometry::ConstructSDandField",
         "FTOF_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fFToFLogical == nullptr)
  {
    G4Exception(
       "ForwardWallGeometry::ConstructSDandField",
       "FTOF003",
       FatalException,
       "FToF logical volume has not been constructed."
    );
    return;
  }

  attach(fFToFLogical, "FToF");

  G4cout << "ForwardWall: sensitive detector registered, CSV output in "
     << ForwardWallOutput::Instance().Directory() << G4endl;
}
