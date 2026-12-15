// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "DipoleMagnet/DipoleMagnetGeometry.h"
#include "DipoleMagnet/DipoleMagnetSD.h"
#include "DipoleMagnet/DipoleMagnetOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Element.hh"

#include "G4Torus.hh"
#include "G4Tubs.hh"
#include "G4Box.hh"

#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4ios.hh"

#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"
#include "G4VPrimitiveScorer.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

// ============================================================
// CONSTRUCT GEOMETRY
// ============================================================

void DipoleMagnetGeometry::Construct(
   G4LogicalVolume* worldLV)
{
  if (worldLV == nullptr)
  {
    G4cerr
       << "ERROR: Magnet received a null world logical volume!"
       << G4endl;
    return;
  }

  G4cout << "Construct: bygger PANDA Magnet..."
     << G4endl;

  // ========================================================
  // MATERIALS
  // ========================================================

  G4NistManager* nist = G4NistManager::Instance();
  G4Material* vacuum =
     nist->FindOrBuildMaterial("G4_Galactic");

  G4Material* pipeM =
     nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");

  G4Material* copper =
     nist->FindOrBuildMaterial("G4_Cu");

  // ========================================================
  // XC06 STEEL MATERIAL
  // ========================================================

  G4Material* XC06 =
     G4Material::GetMaterial("XC06", false);

  if (XC06 == nullptr)
  {
    XC06 = new G4Material(
       "XC06",
       7.85 * g / cm3,
       10
    );

    XC06->AddElement(nist->FindOrBuildElement("Fe"), 0.99249);
    XC06->AddElement(nist->FindOrBuildElement("C"), 0.00040);
    XC06->AddElement(nist->FindOrBuildElement("Mn"), 0.00330);
    XC06->AddElement(nist->FindOrBuildElement("Si"), 0.00180);
    XC06->AddElement(nist->FindOrBuildElement("Ni"), 0.00050);
    XC06->AddElement(nist->FindOrBuildElement("Cr"), 0.00080);
    XC06->AddElement(nist->FindOrBuildElement("Mo"), 0.00020);
    XC06->AddElement(nist->FindOrBuildElement("Cu"), 0.00040);
    XC06->AddElement(nist->FindOrBuildElement("S"), 0.00005);
    XC06->AddElement(nist->FindOrBuildElement("P"), 0.00006);
  }

  // ========================================================
  // UPPER MAGNET COIL
  // ========================================================

  auto magUpperSolid = new G4Torus(
     "upperMagnet",
     0.0,
     60.0 * mm,
     820.0 * mm,
     0.0,
     360.0 * deg
  );

  fUpperMagnetLogical = new G4LogicalVolume(
     magUpperSolid,
     copper,
     "upperMagnet"
  );

  auto rotMag1 = new G4RotationMatrix();
  rotMag1->rotateX(100.0 * deg);
  new G4PVPlacement(
     rotMag1,
     G4ThreeVector(0.0, 500.0 * mm, 3800.0 * mm),
     fUpperMagnetLogical,
     "upperMagnet",
     worldLV,
     false,
     0,
     true
  );

  auto upperVis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 1.0)
  );

  upperVis->SetVisibility(true);
  upperVis->SetForceSolid(true);

  fUpperMagnetLogical->SetVisAttributes(upperVis);

  // ========================================================
  // LOWER MAGNET COIL
  // ========================================================

  auto magLowerSolid = new G4Torus(
     "lowerMagnet",
     0.0,
     60.0 * mm,
     820.0 * mm,
     0.0,
     360.0 * deg
  );

  fLowerMagnetLogical = new G4LogicalVolume(
     magLowerSolid,
     copper,
     "lowerMagnet"
  );

  auto rotMag2 = new G4RotationMatrix();
  rotMag2->rotateX(80.0 * deg);

  new G4PVPlacement(
     rotMag2,
     G4ThreeVector(0.0, -500.0 * mm, 3800.0 * mm),
     fLowerMagnetLogical,
     "lowerMagnet",
     worldLV,
     false,
     0,
     true
  );

  auto lowerVis = new G4VisAttributes(
     G4Colour(0.5, 0.0, 0.0)
  );

  lowerVis->SetVisibility(true);
  lowerVis->SetForceSolid(true);

  fLowerMagnetLogical->SetVisAttributes(lowerVis);

  // ========================================================
  // SOLID HOLE 1
  // ========================================================

  auto solidHole1 = new G4Tubs(
     "solidhole1",
     0.0,
     740.0 * mm,
     190.0 * mm,
     0.0,
     360.0 * deg
  );

  fSolidHole1Logical = new G4LogicalVolume(
     solidHole1,
     pipeM,
     "solidhole1"
  );

  auto rotMag3 = new G4RotationMatrix();
  rotMag3->rotateX(90.0 * deg);

  new G4PVPlacement(
     rotMag3,
     G4ThreeVector(0.0, 570.0 * mm, 3800.0 * mm),
     fSolidHole1Logical,
     "solidhole1",
     worldLV,
     false,
     0,
     true
  );

  auto hole1Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );

  hole1Vis->SetVisibility(true);
  hole1Vis->SetForceSolid(true);

  fSolidHole1Logical->SetVisAttributes(hole1Vis);

  // ========================================================
  // SOLID HOLE 2
  // ========================================================

  auto solidHole2 = new G4Tubs(
     "solidhole2",
     0.0,
     740.0 * mm,
     190.0 * mm,
     0.0,
     360.0 * deg
  );
  fSolidHole2Logical = new G4LogicalVolume(
     solidHole2,
     pipeM,
     "solidhole2"
  );

  auto rotMag4 = new G4RotationMatrix();
  rotMag4->rotateX(90.0 * deg);

  new G4PVPlacement(
     rotMag4,
     G4ThreeVector(0.0, -570.0 * mm, 3800.0 * mm),
     fSolidHole2Logical,
     "solidhole2",
     worldLV,
     false,
     0,
     true
  );

  auto hole2Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );

  hole2Vis->SetVisibility(true);
  hole2Vis->SetForceSolid(true);

  fSolidHole2Logical->SetVisAttributes(hole2Vis);

  // ========================================================
  // YOKE 1
  // ========================================================

  auto magYoke1Solid = new G4Box(
     "Yoke1",
     5300.0 * mm / 2.0,
     1440.0 * mm / 2.0,
     1480 * mm / 2.0
  );

  auto magYoke1Logical = new G4LogicalVolume(
     magYoke1Solid,
     XC06,
     "Yoke1"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0.0, -1500.0 * mm, 3800.0 * mm),
     magYoke1Logical,
     "Yoke1",
     worldLV,
     false,
     0,
     true
  );

  auto yoke1Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );

  yoke1Vis->SetVisibility(true);
  yoke1Vis->SetForceSolid(true);
  yoke1Vis->SetForceAuxEdgeVisible(false);

  magYoke1Logical->SetVisAttributes(yoke1Vis);

  // ========================================================
  // YOKE 2
  // ========================================================

  auto magYoke2Solid = new G4Box(
     "Yoke2",
     1700.0 * mm / 2.0,
     1550.0 * mm / 2.0,
     1480 * mm / 2.0
  );

  auto magYoke2Logical = new G4LogicalVolume(
     magYoke2Solid,
     XC06,
     "Yoke2"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(1800.0 * mm, 0.0, 3800.0 * mm),
     magYoke2Logical,
     "Yoke2",
     worldLV,
     false,
     0,
     true
  );

  auto yoke2Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );

  yoke2Vis->SetVisibility(true);
  yoke2Vis->SetForceSolid(true);
  yoke2Vis->SetForceAuxEdgeVisible(false);

  magYoke2Logical->SetVisAttributes(yoke2Vis);

  // ========================================================
  // YOKE 3
  // ========================================================

  auto magYoke3Solid = new G4Box(
     "Yoke3",
     1700.0 * mm / 2.0,
     1550.0 * mm / 2.0,
     1480 * mm / 2.0
  );
  auto magYoke3Logical = new G4LogicalVolume(
     magYoke3Solid,
     XC06,
     "Yoke3"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(-1800.0 * mm, 0.0, 3800.0 * mm),
     magYoke3Logical,
     "Yoke3",
     worldLV,
     false,
     0,
     true
  );

  auto yoke3Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );

  yoke3Vis->SetVisibility(true);
  yoke3Vis->SetForceSolid(true);
  yoke3Vis->SetForceAuxEdgeVisible(false);

  magYoke3Logical->SetVisAttributes(yoke3Vis);

  // ========================================================
  // YOKE 4
  // ========================================================

  auto magYoke4Solid = new G4Box(
     "Yoke4",
     5300.0 * mm / 2.0,
     1440.0 * mm / 2.0,
     1480 * mm / 2.0
  );

  auto magYoke4Logical = new G4LogicalVolume(
     magYoke4Solid,
     XC06,
     "Yoke4"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0.0, 1500.0 * mm, 3800.0 * mm),
     magYoke4Logical,
     "Yoke4",
     worldLV,
     false,
     0,
     true
  );

  auto yoke4Vis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0)
  );
  yoke4Vis->SetVisibility(true);
  yoke4Vis->SetForceSolid(true);
  yoke4Vis->SetForceAuxEdgeVisible(false);

  magYoke4Logical->SetVisAttributes(yoke4Vis);

  // ========================================================
  // FINISHED
  // ========================================================

  G4cout << "PANDA Magnet geometry constructed." << G4endl;
}

// ============================================================
// SENSITIVE DETECTORS
// ============================================================

void DipoleMagnetGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();


  auto* sd = new DipoleMagnetSD("DipoleMagnetSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "DipoleMagnetGeometry::ConstructSDandField",
         "MAGNET_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fUpperMagnetLogical != nullptr) attach(fUpperMagnetLogical, "mag1");
  if (fLowerMagnetLogical != nullptr) attach(fLowerMagnetLogical, "mag2");
  if (fSolidHole1Logical != nullptr)  attach(fSolidHole1Logical, "mag3");
  if (fSolidHole2Logical != nullptr)  attach(fSolidHole2Logical, "mag4");

  G4cout << "DipoleMagnet: sensitive detector registered, CSV output in "
     << DipoleMagnetOutput::Instance().Directory() << G4endl;
}
