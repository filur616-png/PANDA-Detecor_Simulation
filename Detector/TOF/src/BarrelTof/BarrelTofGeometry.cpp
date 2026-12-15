// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "BarrelTof/BarrelTofGeometry.h"
#include "BarrelTof/BarrelTofSD.h"
#include "BarrelTof/BarrelTofOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "PANDA/PANDAMaterialManager.h"

#include "G4Material.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4Exception.hh"
#include "G4ios.hh"

#include <cmath>

// -----------------------------------------------------------------------------
// 
// -----------------------------------------------------------------------------

void BarrelTofGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception(
       "BarrelTofGeometry::Construct",
       "TOF001",
       FatalException,
       "worldL is nullptr."
    );
    return;
  }

  G4cout << "BarrelTofGeometry: bygger TOF-detektorn..." << G4endl;

  G4Material* PVT =
     PANDAMaterialManager::GetMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

  if (PVT == nullptr)
  {
    G4Exception(
       "BarrelTofGeometry::Construct",
       "TOF002",
       FatalException,
       "Could not retrieve PVT material."
    );
    return;
  }

  // -------------------------------------------------------------------------
  // TOF dimensions
  // -------------------------------------------------------------------------

  const G4int numberOfBars = 16;

  const G4double tofLength = 450.0 * mm;
  const G4double tofWidth = 180.0 * mm;
  const G4double tofHeight = 5.0 * mm;
  const G4double tofRadius = 850.0 * mm;

  G4int nextCopyNumber = 0;

  // -------------------------------------------------------------------------
  // Function to build one TOF ring
  // -------------------------------------------------------------------------

  auto BuildTOFRing =
     [&](const G4String& detectorName,
     const G4String& barName,
     G4double zPosition,
     const G4Colour& colour)
  {
    auto* barSolid = new G4Box(
       barName + "_Solid",
       tofWidth / 2.0,
       tofHeight / 2.0,
       tofLength / 2.0
    );

    auto* barLogical = new G4LogicalVolume(
       barSolid,
       PVT,
       barName + "_Logical"
    );

    auto* vis = new G4VisAttributes(colour);
    vis->SetVisibility(true);
    vis->SetForceSolid(true);

    barLogical->SetVisAttributes(vis);

    fSensitiveVolumes.push_back(
       {barLogical, detectorName}
    );
    // ---------------------------------------------------------------------
    // Placera 16 stavar runt ringen.
    // ---------------------------------------------------------------------

    for (G4int i = 0; i < numberOfBars; ++i)
    {
      const G4double phi =
         CLHEP::twopi * i / numberOfBars;

      const G4double x =
         tofRadius * std::cos(phi);

      const G4double y =
         tofRadius * std::sin(phi);

      G4RotationMatrix rotation;
      rotation.rotateZ(phi - 90.0 * deg);

      const G4int copyNumber = nextCopyNumber++;

      new G4PVPlacement(
         G4Transform3D(
            rotation,
            G4ThreeVector(x, y, zPosition)
         ),
         barLogical,
         barName,
         worldL,
         false,
         copyNumber,
         false
      );
    }

    G4cout << "TOF ring skapad: "
       << detectorName
       << ", z = " << zPosition / mm << " mm"
       << G4endl;
  };

  // -------------------------------------------------------------------------
  // Ring 1: TOF0 - TOF15
  // z = +225 mm
  // -------------------------------------------------------------------------

  BuildTOFRing(
     "tofS1D",
     "tof_Bar1",
     225.0 * mm,
     G4Colour(0.0, 0.0, 1.0)
  );

  // -------------------------------------------------------------------------
  // Ring 2: TOF16 - TOF31
  // z = +675 mm
  // -------------------------------------------------------------------------
  BuildTOFRing(
     "tofS11D",
     "tof_Bar11",
     675.0 * mm,
     G4Colour(0.0, 1.0, 1.0)
  );

  // -------------------------------------------------------------------------
  // Ring 3: TOF32 - TOF47
  // z = -675 mm
  // -------------------------------------------------------------------------

  BuildTOFRing(
     "tofS2D",
     "tof_Bar2",
     -675.0 * mm,
     G4Colour(0.0, 0.0, 1.0)
  );

  // -------------------------------------------------------------------------
  // Ring 4: TOF48 - TOF63
  // z = -225 mm
  // -------------------------------------------------------------------------

  BuildTOFRing(
     "tofS22D",
     "tof_Bar22",
     -225.0 * mm,
     G4Colour(1.0, 1.0, 1.0)
  );

  G4cout << "BarrelTofGeometry: totalt "
     << nextCopyNumber
     << " scintillatorstavar skapade."
     << G4endl;
}

// -----------------------------------------------------------------------------
// Construct sensitive detectors
// -----------------------------------------------------------------------------

void BarrelTofGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new BarrelTofSD("BarrelTofSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "BarrelTofGeometry::ConstructSDandField",
         "TOF_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  for (const auto& entry : fSensitiveVolumes)
  {
    if (entry.detectorName.empty()) continue;
    attach(entry.logicalVolume, entry.detectorName);
  }

  G4cout << "BarrelTof: four sensitive rings registered." << G4endl;

  G4cout << "BarrelTof: sensitive detector registered, CSV output in "
     << BarrelTofOutput::Instance().Directory() << G4endl;
}
