// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "AerogelRing/AerogelRingGeometry.h"
#include "AerogelRing/AerogelRingSD.h"
#include "AerogelRing/AerogelRingOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4MaterialPropertiesTable.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"

#include "G4Element.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "G4RotationMatrix.hh"

#include "G4SDManager.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4Exception.hh"

#include <vector>

// ======================================================
// MATERIAL: AEROGEL
// ======================================================

static G4Material* CreateAerogel(
   const G4String& name,
   G4double refractiveIndex)
{
  auto* nist = G4NistManager::Instance();

  auto* Si = nist->FindOrBuildElement(14);
  auto* O = nist->FindOrBuildElement(8);

  if (!Si || !O) {
    G4Exception(
       "CreateAerogel",
       "ElementError",
       FatalException,
       "Could not create Silicon or Oxygen"
    );
  }

  auto* aerogel = new G4Material(
     name,
     0.20 * g/cm3,
     2
  );

  aerogel->AddElement(Si, 1);
  aerogel->AddElement(O, 2);

  std::vector<G4double> energy = {
    2.0 * eV,
       3.0 * eV,
       4.0 * eV
  };

  std::vector<G4double> rindex = {
    refractiveIndex,
       refractiveIndex,
       refractiveIndex
  };

  std::vector<G4double> absorption = {
    1000. * mm,
       1000. * mm,
       1000. * mm
  };

  std::vector<G4double> rayleigh = {
    40. * mm,
       50. * mm,
       65. * mm
  };

  auto* mpt = new G4MaterialPropertiesTable();

  mpt->AddProperty("RINDEX", energy, rindex);
  mpt->AddProperty("ABSLENGTH", energy, absorption);
  mpt->AddProperty("RAYLEIGH", energy, rayleigh);

  aerogel->SetMaterialPropertiesTable(mpt);

  return aerogel;
}

// ======================================================
// MATERIAL: OPTICAL GLASS
// ======================================================

static G4Material* CreateOpticalGlass()
{
  auto* nist = G4NistManager::Instance();

  auto* Si = nist->FindOrBuildElement(14);
  auto* O = nist->FindOrBuildElement(8);

  if (!Si || !O) {
    G4Exception(
       "CreateOpticalGlass",
       "ElementError",
       FatalException,
       "Could not create Silicon or Oxygen"
    );
  }

  auto* glass = new G4Material(
     "FRICH_OpticalGlass",
     2.20 * g/cm3,
     2
  );

  glass->AddElement(Si, 1);
  glass->AddElement(O, 2);

  std::vector<G4double> energy = {
    2.0 * eV,
       3.0 * eV,
       4.0 * eV
  };

  std::vector<G4double> rindex = {
    1.46,
       1.46,
       1.47
  };
  auto* mpt = new G4MaterialPropertiesTable();

  mpt->AddProperty("RINDEX", energy, rindex);

  glass->SetMaterialPropertiesTable(mpt);

  return glass;
}

// ======================================================
// MIRROR SURFACE
// ======================================================

static G4OpticalSurface* CreateMirrorSurface()
{
  auto* surface = new G4OpticalSurface("MirrorSurface");

  surface->SetType(dielectric_metal);
  surface->SetModel(unified);
  surface->SetFinish(polished);

  std::vector<G4double> energy = {
    2.0 * eV,
       3.0 * eV,
       4.0 * eV
  };

  std::vector<G4double> reflectivity = {
    0.90,
       0.90,
       0.90
  };

  auto* mpt = new G4MaterialPropertiesTable();

  mpt->AddProperty("REFLECTIVITY", energy, reflectivity);

  surface->SetMaterialPropertiesTable(mpt);

  return surface;
}

// ======================================================
// PHOTOCATHODE SURFACE
// ======================================================

static G4OpticalSurface* CreatePhotocathodeSurface()
{
  auto* surface = new G4OpticalSurface("Photocathode");

  surface->SetType(dielectric_metal);
  surface->SetModel(unified);
  surface->SetFinish(polished);

  std::vector<G4double> energy = {
    2.0 * eV,
       2.5 * eV,
       3.0 * eV,
       3.5 * eV,
       4.0 * eV
  };

  std::vector<G4double> efficiency = {
    0.05,
       0.15,
       0.25,
       0.25,
       0.15
  };

  std::vector<G4double> reflectivity = {
    0.0,
       0.0,
       0.0,
       0.0,
       0.0
  };

  auto* mpt = new G4MaterialPropertiesTable();

  mpt->AddProperty("EFFICIENCY", energy, efficiency);
  mpt->AddProperty("REFLECTIVITY", energy, reflectivity);

  surface->SetMaterialPropertiesTable(mpt);

  return surface;
}

// ======================================================
// FRICH GEOMETRY
// ======================================================

void AerogelRingGeometry::Construct(
   G4LogicalVolume* worldLV)
{
  if (!worldLV) {
    G4Exception(
       "AerogelRingGeometry::Construct",
       "FRICH001",
       FatalException,
       "World logical volume is null."
    );
    return;
  }

  G4cout << "FRICH: bygger geometrin" << G4endl;

  // --------------------------------------------------
  // MATERIALS
  // --------------------------------------------------

  auto* nist = G4NistManager::Instance();

  auto* aluminium = nist->FindOrBuildMaterial("G4_Al");

  auto* aerogel1 = CreateAerogel("Aerogel1", 1.050);
  auto* aerogel2 = CreateAerogel("Aerogel2", 1.047);
  auto* aerogel3 = CreateAerogel("Aerogel3", 1.047);
  auto* mirrorGlass = CreateOpticalGlass();

  auto* mirrorSurface = CreateMirrorSurface();
  auto* photocathodeSurface = CreatePhotocathodeSurface();

  (void)mirrorSurface;
  (void)photocathodeSurface;

  // ==================================================
  // AEROGEL 1
  // ==================================================

  auto* gelWALL1 = new G4Box(
     "gelwall1",
     5600. * mm / 2,
     1400. * mm / 2,
     40. * mm / 2
  );

  auto* GelHole1 = new G4Box(
     "GelHole1",
     200. * mm / 2,
     200. * mm / 2,
     41. * mm / 2
  );

  auto* GelHole1S = new G4SubtractionSolid(
     "Gelwall1Solid",
     gelWALL1,
     GelHole1
  );

  auto* WGelHole1L = new G4LogicalVolume(
     GelHole1S,
     aerogel1,
     "Gelwall1"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0, 0, 5500. * mm),
     WGelHole1L,
     "Gelwall1",
     worldLV,
     false,
     0,
     true
  );

  auto* aero1 = new G4VisAttributes(
     G4Colour(0.0, 1.0, 0.5, 1.0)
  );

  aero1->SetVisibility(true);
  aero1->SetForceSolid(true);

  WGelHole1L->SetVisAttributes(aero1);
  // ==================================================
  // AEROGEL 2
  // ==================================================

  auto* gelWALL2 = new G4Box(
     "gelwall2",
     5600. * mm / 2,
     1400. * mm / 2,
     40. * mm / 2
  );

  auto* GelHole2 = new G4Box(
     "GelHole2",
     200. * mm / 2,
     200. * mm / 2,
     41. * mm / 2
  );

  auto* GelHole2S = new G4SubtractionSolid(
     "Gelwall2Solid",
     gelWALL2,
     GelHole2
  );

  auto* WGelHole2L = new G4LogicalVolume(
     GelHole2S,
     aerogel2,
     "Gelwall2"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0, 0, 5540. * mm),
     WGelHole2L,
     "Gelwall2",
     worldLV,
     false,
     0,
     true
  );

  auto* aero2 = new G4VisAttributes(
     G4Colour(0.0, 0.5, 1.0, 1.0)
  );

  aero2->SetVisibility(true);
  aero2->SetForceSolid(true);

  WGelHole2L->SetVisAttributes(aero2);

  // ==================================================
  // AEROGEL 3
  // ==================================================

  auto* gelWALL3 = new G4Box(
     "gelwall3",
     5600. * mm / 2,
     1400. * mm / 2,
     40. * mm / 2
  );
  auto* GelHole3 = new G4Box(
     "GelHole3",
     200. * mm / 2,
     200. * mm / 2,
     41. * mm / 2
  );

  auto* GelHole3S = new G4SubtractionSolid(
     "Gelwall3Solid",
     gelWALL3,
     GelHole3
  );

  auto* WGelHole3L = new G4LogicalVolume(
     GelHole3S,
     aerogel3,
     "Gelwall3"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0, 0, 5580. * mm),
     WGelHole3L,
     "Gelwall3",
     worldLV,
     false,
     0,
     true
  );

  auto* aero3 = new G4VisAttributes(
     G4Colour(0.0, 1.0, 0.8, 1.0)
  );

  aero3->SetVisibility(true);
  aero3->SetForceSolid(true);

  WGelHole3L->SetVisAttributes(aero3);

  // ==================================================
  // PHOTON DETECTOR 1
  // ==================================================

  auto* Photon1S = new G4Box(
     "photonDet1",
     5600. * mm / 2,
     800. * mm / 2,
     110. * mm / 2
  );

  fPhoton1L = new G4LogicalVolume(
     Photon1S,
     mirrorGlass,
     "photonDet1"
  );

  auto* PhotonRotation1 = new G4RotationMatrix();

  PhotonRotation1->rotateX(110. * deg);
  new G4PVPlacement(
     PhotonRotation1,
     G4ThreeVector(0, 880.0 * mm, 6000. * mm),
     fPhoton1L,
     "photonDet1",
     worldLV,
     false,
     0,
     true
  );

  auto* phot1 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.8, 1.0)
  );

  phot1->SetVisibility(true);
  phot1->SetForceSolid(true);

  fPhoton1L->SetVisAttributes(phot1);

  // ==================================================
  // PHOTON DETECTOR 2
  // ==================================================

  auto* Photon2S = new G4Box(
     "photonDet2",
     5600. * mm / 2,
     800. * mm / 2,
     110. * mm / 2
  );

  fPhoton2L = new G4LogicalVolume(
     Photon2S,
     mirrorGlass,
     "photonDet2"
  );

  auto* PhotonRotation2 = new G4RotationMatrix();

  PhotonRotation2->rotateX(70. * deg);

  new G4PVPlacement(
     PhotonRotation2,
     G4ThreeVector(0, -880.0 * mm, 6000. * mm),
     fPhoton2L,
     "photonDet2",
     worldLV,
     false,
     0,
     true
  );

  auto* phot2 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.8, 1.0)
  );

  phot2->SetVisibility(true);
  phot2->SetForceSolid(true);
  fPhoton2L->SetVisAttributes(phot2);

  // ==================================================
  // MIRROR 1
  // ==================================================

  auto* Glas1S = new G4Tubs(
     "mirror1",
     800. * mm,
     810. * mm,
     5600. * mm / 2,
     270. * deg,
     20. * deg
  );

  auto* Glas1L = new G4LogicalVolume(
     Glas1S,
     mirrorGlass,
     "mirror1"
  );

  auto* GlasRotation1 = new G4RotationMatrix();

  GlasRotation1->rotateY(90. * deg);

  new G4PVPlacement(
     GlasRotation1,
     G4ThreeVector(0, 820.0 * mm, 5750. * mm),
     Glas1L,
     "mirror1",
     worldLV,
     false,
     0,
     true
  );

  auto* gm1 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 1.0, 1.0)
  );

  gm1->SetVisibility(true);
  gm1->SetForceSolid(true);

  Glas1L->SetVisAttributes(gm1);

  // ==================================================
  // MIRROR 2
  // ==================================================

  auto* Glas2S = new G4Tubs(
     "mirror2",
     800. * mm,
     810. * mm,
     5600. * mm / 2,
     90. * deg,
     40. * deg
  );

  auto* Glas2L = new G4LogicalVolume(
     Glas2S,
     mirrorGlass,
     "mirror2"
  );

  auto* GlasRotation2 = new G4RotationMatrix();

  GlasRotation2->rotateY(-90. * deg);

  new G4PVPlacement(
     GlasRotation2,
     G4ThreeVector(0, -820.0 * mm, 5750. * mm),
     Glas2L,
     "mirror2",
     worldLV,
     false,
     0,
     true
  );

  auto* gm2 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 1.0, 1.0)
  );

  gm2->SetVisibility(true);
  gm2->SetForceSolid(true);

  Glas2L->SetVisAttributes(gm2);

  // ==================================================
  // ALUMINIUM FOIL 1
  // ==================================================

  auto* Folie1S = new G4Tubs(
     "folie1",
     808. * mm,
     809. * mm,
     5600. * mm / 2,
     270. * deg,
     19. * deg
  );

  auto* Folie1L = new G4LogicalVolume(
     Folie1S,
     aluminium,
     "folie1"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0, 0, 0),
     Folie1L,
     "folie1",
     Glas1L,
     false,
     0,
     true
  );

  auto* fo1 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0, 1.0)
  );

  fo1->SetVisibility(true);
  fo1->SetForceSolid(true);

  Folie1L->SetVisAttributes(fo1);

  // ==================================================
  // ALUMINIUM FOIL 2
  // ==================================================

  auto* Folie2S = new G4Tubs(
     "folie2",
     808. * mm,
     809. * mm,
     5600. * mm / 2,
     90. * deg,
     39. * deg
  );

  auto* Folie2L = new G4LogicalVolume(
     Folie2S,
     aluminium,
     "folie2"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0, 0, 0),
     Folie2L,
     "folie2",
     Glas2L,
     false,
     0,
     true
  );

  auto* fo2 = new G4VisAttributes(
     G4Colour(1.0, 1.0, 0.0, 1.0)
  );

  fo2->SetVisibility(true);
  fo2->SetForceSolid(true);

  Folie2L->SetVisAttributes(fo2);

  G4cout << "FRICH: geometrin är färdig" << G4endl;
}

// ======================================================
// SENSITIVE DETECTORS
// ======================================================

void AerogelRingGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new AerogelRingSD("AerogelRingSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "AerogelRingGeometry::ConstructSDandField",
         "FRICH_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fPhoton1L == nullptr || fPhoton2L == nullptr)
  {
    G4Exception(
       "AerogelRingGeometry::ConstructSDandField",
       "FRICH002",
       FatalException,
       "Photon logical volumes have not been constructed."
    );
    return;
  }

  attach(fPhoton1L, "photonDet1");
  attach(fPhoton2L, "photonDet2");

  G4cout << "AerogelRing: sensitive detector registered, CSV output in "
     << AerogelRingOutput::Instance().Directory() << G4endl;
}
