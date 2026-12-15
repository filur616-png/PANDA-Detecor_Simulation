// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "QuartzCherenkov/QuartzCherenkovGeometry.h"
#include "QuartzCherenkov/QuartzCherenkovSD.h"
#include "QuartzCherenkov/QuartzCherenkovOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4Exception.hh"
#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4MaterialPropertiesTable.hh"

#include "G4Tubs.hh"
#include "G4Box.hh"
#include "G4GenericTrap.hh"

#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4Transform3D.hh"

#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"

#include "G4TwoVector.hh"
#include "G4RotationMatrix.hh"

#include "G4SDManager.hh"
#include "G4VSensitiveDetector.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4ios.hh"

#include <cmath>
#include <vector>

// ============================================================
// Construct DIRC geometry inside the PANDA mother volume
// ============================================================

void QuartzCherenkovGeometry::Construct(G4LogicalVolume* mother)
{
  if (!mother)
  {
    G4Exception(
       "QuartzCherenkovGeometry::Construct",
       "DIRC001",
       FatalException,
       "Mother logical volume is null."
    );
    return;
  }

  G4cout << "QuartzCherenkovGeometry: constructing DIRC" << G4endl;
  // ========================================================
  // MATERIAL
  // ========================================================

  auto* nist = G4NistManager::Instance();

  auto* quartz =
     nist->FindOrBuildMaterial("G4_SILICON_DIOXIDE");


  if (!quartz->GetMaterialPropertiesTable())
  {
    std::vector<G4double> energies = {
      1.9 * eV,
         4.1 * eV
    };

    std::vector<G4double> refractiveIndex = {
      1.47,
         1.47
    };

    std::vector<G4double> absorptionLength = {
      10.0 * m,
         10.0 * m
    };

    auto* mpt = new G4MaterialPropertiesTable();

    mpt->AddProperty(
       "RINDEX",
       energies,
       refractiveIndex
    );

    mpt->AddProperty(
       "ABSLENGTH",
       energies,
       absorptionLength
    );

    quartz->SetMaterialPropertiesTable(mpt);
  }

  // ========================================================
  // DIRC DISK
  // ========================================================

  auto* diskSolid = new G4Tubs(
     "DIRC_Disk",
     12.0 * mm,
     1056.0 * mm,
     10.0 * mm,
     0.0 * deg,
     360.0 * deg
  );

  fDiskLogical = new G4LogicalVolume(
     diskSolid,
     quartz,
     "DIRC_Disk"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0., 0., 1940. * mm),
     fDiskLogical,
     "DIRC_Disk",
     mother,
     false,
     0,
     false
  );

  auto* diskVis = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0, 0.5)
  );

  diskVis->SetVisibility(true);
  diskVis->SetForceSolid(true);
  fDiskLogical->SetVisAttributes(diskVis);

  // ========================================================
  // 
  // ========================================================

  const G4double ringLength = 140.0 * mm;

  const G4double ringInner = 1056.0 * mm;
  const G4double ringOuter = 1156.0 * mm;

  const G4int numberOfRingPrisms = 32;

  const G4double smallHeight = 10.0 * mm;

  const G4double deltaPhi =
     360.0 * deg / numberOfRingPrisms;

  const G4double halfPhi = deltaPhi / 2.0;

  const G4double rBottom = ringInner;
  const G4double rSmallTop = ringInner + smallHeight;
  const G4double rLargeTop = ringOuter;

  const G4double wBottom =
     rBottom * std::tan(halfPhi);

  const G4double wSmallTop =
     rSmallTop * std::tan(halfPhi);

  const G4double wLargeTop =
     rLargeTop * std::tan(halfPhi);

  std::vector<G4TwoVector> ringVertices = {

    {-wBottom, rBottom},
    {-wSmallTop, rSmallTop},
    { wSmallTop, rSmallTop},
    { wBottom, rBottom},

    {-wBottom, rBottom},
    {-wLargeTop, rLargeTop},
    { wLargeTop, rLargeTop},
    { wBottom, rBottom}
  };

  auto* ringSolid = new G4GenericTrap(
     "DIRC_Prism_Ring",
     ringLength / 2.0,
     ringVertices
  );

  fPrismRingLogical = new G4LogicalVolume(
     ringSolid,
     quartz,
     "DIRC_Prism_Ring"
  );

  auto* ringVis = new G4VisAttributes(
     G4Colour(1.0, 0.0, 1.0)
  );

  ringVis->SetVisibility(true);
  ringVis->SetForceSolid(true);

  fPrismRingLogical->SetVisAttributes(ringVis);

  for (G4int i = 0; i < numberOfRingPrisms; ++i)
  {
    const G4double phi = i * deltaPhi;

    auto* rotation = new G4RotationMatrix();

    rotation->rotateZ(phi - 90.0 * deg);

    new G4PVPlacement(
       rotation,
       G4ThreeVector(0., 0., 1940. * mm),
       fPrismRingLogical,
       "DIRC_Prism_Ring",
       mother,
       false,
       i,
       false
    );
  }

  // ========================================================
  // DIRC BARREL PRISMS
  // ========================================================

  const G4double prismLength = 300.0 * mm;
  const G4double prismWidth = 53.0 * mm;

  const G4double yBottom = -8.5 * mm;
  const G4double ySmall = 8.5 * mm;
  const G4double yLarge = 241.5 * mm;
  const G4double halfW = prismWidth / 2.0;

  std::vector<G4TwoVector> prismVertices = {

    {-halfW, yBottom},
    {-halfW, ySmall},
    { halfW, ySmall},
    { halfW, yBottom},

    {-halfW, yBottom},
    {-halfW, yLarge},
    { halfW, yLarge},
    { halfW, yBottom}
  };

  auto* prismSolid = new G4GenericTrap(
     "DIRC_Prism",
     prismLength / 2.0,
     prismVertices
  );

  fPrismLogical = new G4LogicalVolume(
     prismSolid,
     quartz,
     "DIRC_Prism_Logical"
  );

  auto* prismVis = new G4VisAttributes(
     G4Colour(1.0, 0.0, 1.0)
  );

  prismVis->SetVisibility(true);
  prismVis->SetForceSolid(true);

  fPrismLogical->SetVisAttributes(prismVis);

  // ========================================================
  // DIRC QUARTZ BARS
  // ========================================================

  const G4double barLength = 2400.0 * mm;
  const G4double barWidth = 53.0 * mm;
  const G4double barHeight = 17.0 * mm;

  const G4double radius = 950.0 * mm;

  const G4int numberOfBars = 48;

  auto* barSolid = new G4Box(
     "DIRC_Bar",
     barWidth / 2.0,
     barHeight / 2.0,
     barLength / 2.0
  );

  fBarLogical = new G4LogicalVolume(
     barSolid,
     quartz,
     "DIRC_Bar_Logical"
  );

  auto* barVis = new G4VisAttributes(
     G4Colour(0.0, 1.0, 1.0)
  );

  barVis->SetVisibility(true);
  barVis->SetForceSolid(true);

  fBarLogical->SetVisAttributes(barVis);

  // ========================================================
  // PLACE 48 BARS AND 48 BARREL PRISMS
  // ========================================================

  const G4double barEndZ = barLength / 2.0;

  const G4double prismZ =
     -(barEndZ + prismLength / 2.0);

  for (G4int i = 0; i < numberOfBars; ++i)
  {
    const G4double phi =
       CLHEP::twopi * i / numberOfBars;

    const G4double x =
       radius * std::cos(phi);

    const G4double y =
       radius * std::sin(phi);

    G4RotationMatrix barRotation;
    barRotation.rotateZ(phi - 90.0 * deg);

    G4RotationMatrix prismRotation;
    prismRotation.rotateX(180.0 * deg);
    prismRotation.rotateZ(phi + 90.0 * deg);

    new G4PVPlacement(
       G4Transform3D(
          barRotation,
          G4ThreeVector(x, y, 0.)
       ),
       fBarLogical,
       "DIRC_Bar",
       mother,
       false,
       i,
       false
    );

    new G4PVPlacement(
       G4Transform3D(
          prismRotation,
          G4ThreeVector(x, y, prismZ)
       ),
       fPrismLogical,
       "DIRC_Prism",
       mother,
       false,
       i,
       false
    );
  }

  G4cout << "QuartzCherenkovGeometry: geometry completed" << G4endl;
}

// ============================================================
// Sensitive detectors
// ============================================================

void QuartzCherenkovGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new QuartzCherenkovSD("QuartzCherenkovSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "QuartzCherenkovGeometry::ConstructSDandField",
         "DIRC_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  attach(fBarLogical, "Bar");
  attach(fPrismLogical, "Prism");
  attach(fDiskLogical, "Disk");
  attach(fPrismRingLogical, "PrismRing");

  G4cout << "QuartzCherenkov: sensitive detector registered, CSV output in "
     << QuartzCherenkovOutput::Instance().Directory() << G4endl;
}
