// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "CrystalCalo/CrystalCaloGeometry.h"
#include "CrystalCalo/CrystalCaloSD.h"
#include "CrystalCalo/CrystalCaloOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "PANDA/PANDAMaterialManager.h"

#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4Tubs.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"
#include "G4SDParticleFilter.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4Exception.hh"
#include "G4ios.hh"

// ============================================================
// Construct EMC geometry
// ============================================================

void CrystalCaloGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception(
       "CrystalCaloGeometry::Construct",
       "EMC001",
       FatalException,
       "World logical volume is null."
    );
    return;
  }

  G4cout << "PANDA: constructing EMC geometry" << G4endl;

  // --------------------------------------------------------
  // Material
  // --------------------------------------------------------

  G4Material* PbWO4 =
     PANDAMaterialManager::GetMaterial("PbWO4");

  if (PbWO4 == nullptr)
  {
    G4Exception(
       "CrystalCaloGeometry::Construct",
       "EMC002",
       FatalException,
       "PbWO4 material is not available."
    );
    return;
  }

  // --------------------------------------------------------
  // EMC BARREL
  // --------------------------------------------------------

  const G4double minEMC = 460.0 * mm;
  const G4double maxEMC = 750.0 * mm;
  const G4double zEMC = 820.0 * mm;

  auto* emcBarrelSolid = new G4Tubs(
     "EMC_Barrel_Solid",
     minEMC,
     maxEMC,
     zEMC,
     0.0 * deg,
     twopi
  );

  fEMCBarrelLogical = new G4LogicalVolume(
     emcBarrelSolid,
     PbWO4,
     "EMC_Barrel_Logical"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0., 0., 0.),
     fEMCBarrelLogical,
     "EMC_Barrel",
     worldL,
     false,
     0,
     false
  );

  auto* barrelVis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 1.0, 0.5)
  );

  barrelVis->SetVisibility(true);
  barrelVis->SetForceSolid(true);

  fEMCBarrelLogical->SetVisAttributes(barrelVis);

  // --------------------------------------------------------
  // EMC FORWARD
  // --------------------------------------------------------

  const G4double minEMCForward = 187.0 * mm;
  const G4double maxEMCForward = 864.0 * mm;
  const G4double zEMCForward = 100.0 * mm;

  auto* emcForwardSolid = new G4Tubs(
     "EMC_Forward_Solid",
     minEMCForward,
     maxEMCForward,
     zEMCForward,
     0.0 * deg,
     twopi
  );

  fEMCForwardLogical = new G4LogicalVolume(
     emcForwardSolid,
     PbWO4,
     "EMC_Forward_Logical"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0., 0., 2100.0 * mm),
     fEMCForwardLogical,
     "EMC_Forward",
     worldL,
     false,
     0,
     false
  );

  auto* forwardVis = new G4VisAttributes(
     G4Colour(0.5, 1.0, 0.5, 1.0)
  );

  forwardVis->SetVisibility(true);
  forwardVis->SetForceSolid(true);

  fEMCForwardLogical->SetVisAttributes(forwardVis);

  // --------------------------------------------------------
  // EMC BACKWARD
  // --------------------------------------------------------

  const G4double minEMCBackward = 310.0 * mm;
  const G4double maxEMCBackward = 750.0 * mm;
  const G4double zEMCBackward = 110.1 * mm;

  auto* emcBackwardSolid = new G4Tubs(
     "EMC_Backward_Solid",
     minEMCBackward,
     maxEMCBackward,
     zEMCBackward,
     0.0 * deg,
     twopi
  );

  fEMCBackwardLogical = new G4LogicalVolume(
     emcBackwardSolid,
     PbWO4,
     "EMC_Backward_Logical"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0., 0., -1000.0 * mm),
     fEMCBackwardLogical,
     "EMC_Backward",
     worldL,
     false,
     0,
     false
  );

  auto* backwardVis = new G4VisAttributes(
     G4Colour(0.5, 0.5, 0.5, 0.5)
  );

  backwardVis->SetVisibility(true);
  backwardVis->SetForceSolid(true);

  fEMCBackwardLogical->SetVisAttributes(backwardVis);

  G4cout << "PANDA: EMC geometry constructed" << G4endl;
}

// ============================================================
// Construct sensitive detectors
// ============================================================

void CrystalCaloGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();


  auto* sd = new CrystalCaloSD("CrystalCaloSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "CrystalCaloGeometry::ConstructSDandField",
         "EMC_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fEMCBarrelLogical != nullptr)   attach(fEMCBarrelLogical, "gemc");
  if (fEMCForwardLogical != nullptr)  attach(fEMCForwardLogical, "dEMCfw");
  if (fEMCBackwardLogical != nullptr) attach(fEMCBackwardLogical, "dEMCbw");

  G4cout << "CrystalCalo: sensitive detector registered, CSV output in "
     << CrystalCaloOutput::Instance().Directory() << G4endl;
}
