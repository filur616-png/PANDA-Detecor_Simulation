// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "StrawTube/StrawTubeGeometry.h"
#include "StrawTube/StrawTubeSD.h"
#include "StrawTube/StrawTubeOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4Tubs.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "G4Transform3D.hh"
#include "G4RotationMatrix.hh"
#include "G4ThreeVector.hh"
#include "G4SDManager.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4Exception.hh"
#include "G4ios.hh"

#include <array>
#include <cmath>
#include <string>

void StrawTubeGeometry::Construct(G4LogicalVolume* worldL)
{
  G4cout << "STT: bygger geometrin" << G4endl;

  if (!worldL) {
    G4Exception(
       "StrawTubeGeometry::Construct",
       "STT001",
       FatalException,
       "World logical volume is null."
    );
    return;
  }



  G4Material* aluminium =
     G4Material::GetMaterial("G4_Al", false);

  G4Material* ArCO2 =
     G4Material::GetMaterial("ArCO2", false);

  if (!aluminium || !ArCO2) {
    G4Exception(
       "StrawTubeGeometry::Construct",
       "STT003",
       FatalException,
       "Required STT materials G4_Al or ArCO2 are missing. "
       "Check PANDAMaterialManager."
    );
    return;
  }

  fSensitiveVolumes.clear();

  constexpr G4double zPosition = -15.0 * mm;
  constexpr G4double zLength = 1232.0 * mm;
  constexpr G4double halfZ = zLength / 2.0;


  auto* stt0Solid = new G4Tubs(
     "stt0",
     150.0 * mm,
     151.0 * mm,
     halfZ,
     0.0 * deg,
     360.0 * deg
  );

  auto* stt0Logical = new G4LogicalVolume(
     stt0Solid,
     aluminium,
     "stt0"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0.0, 0.0, zPosition),
     stt0Logical,
     "stt0",
     worldL,
     false,
     0,
     false
  );

  auto* stt0Vis =
     new G4VisAttributes(G4Colour(1.0, 1.0, 1.0));

  stt0Vis->SetVisibility(true);
  stt0Vis->SetForceSolid(true);
  stt0Logical->SetVisAttributes(stt0Vis);

  // ---------------------------------------------------------
  // STT1-STT21:
  // ---------------------------------------------------------

  constexpr std::array<G4double, 21> radii = {
    156.0, 169.0, 182.0, 195.0, 208.0,
       221.0, 234.0, 247.0, 260.0, 273.0,
       286.0, 299.0, 312.0, 324.0, 337.0,
       350.0, 363.0, 377.0, 390.0, 404.0,
       414.0
  };

  constexpr std::array<G4int, 21> tubeCounts = {
    98, 106, 114, 122, 130,
       138, 147, 155, 163, 171,
       179, 187, 196, 203, 211,
       219, 228, 236, 245, 253,
       260
  };

  G4int nextSTTSensorID = 0;

  for (std::size_t layer = 0; layer < radii.size(); ++layer) {

    const G4int layerNumber =
       static_cast<G4int>(layer) + 1;

    const G4String volumeName =
       "stt" + std::to_string(layerNumber);

    const G4double tubeRadius =
       (layerNumber == 21) ? 4.0 * mm : 5.0 * mm;

    auto* tubeSolid = new G4Tubs(
       volumeName,
       0.0 * mm,
       tubeRadius,
       halfZ,
       0.0 * deg,
       360.0 * deg
    );

    auto* tubeLogical = new G4LogicalVolume(
       tubeSolid,
       ArCO2,
       volumeName
    );

    fSensitiveVolumes.push_back(tubeLogical);

    // -----------------------------------------------------
    // 
    // -----------------------------------------------------

    G4VisAttributes* tubeVis = nullptr;

    if (layerNumber <= 9) {
      tubeVis =
         new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
    }
    else if (
       layerNumber == 10 ||
       layerNumber == 12 ||
       layerNumber == 14 ||
       layerNumber == 16 ||
       layerNumber == 18 ||
       layerNumber == 20
    ){
      tubeVis =
         new G4VisAttributes(G4Colour(1.0, 1.0, 0.0));
    }
    else {
      tubeVis =
         new G4VisAttributes(G4Colour(0.0, 1.0, 1.0));
    }

    tubeVis->SetVisibility(true);
    tubeVis->SetForceSolid(true);
    tubeLogical->SetVisAttributes(tubeVis);

    // -----------------------------------------------------
    // 
    // -----------------------------------------------------

    for (G4int i = 0; i < tubeCounts[layer]; ++i) {

      const G4double phi =
         CLHEP::twopi *
      static_cast<G4double>(i) /
      static_cast<G4double>(tubeCounts[layer]);

      const G4double x =
         radii[layer] * mm * std::cos(phi);

      const G4double y =
         radii[layer] * mm * std::sin(phi);

      G4RotationMatrix rotation;
      rotation.rotateZ(phi - 90.0 * deg);

      const G4int tubeID = nextSTTSensorID++;

      new G4PVPlacement(
         G4Transform3D(
            rotation,
            G4ThreeVector(x, y, zPosition)
         ),
         tubeLogical,
         volumeName,
         worldL,
         false,
         tubeID,
         false
      );
    }
  }

  // ---------------------------------------------------------
  // STT22:
  // ---------------------------------------------------------

  auto* stt22Solid = new G4Tubs(
     "stt22",
     419.0 * mm,
     420.0 * mm,
     halfZ,
     0.0 * deg,
     360.0 * deg
  );
  auto* stt22Logical = new G4LogicalVolume(
     stt22Solid,
     aluminium,
     "stt22"
  );

  new G4PVPlacement(
     nullptr,
     G4ThreeVector(0.0, 0.0, zPosition),
     stt22Logical,
     "stt22",
     worldL,
     false,
     0,
     false
  );

  auto* stt22Vis =
     new G4VisAttributes(G4Colour(0.0, 0.0, 0.0));

  stt22Vis->SetVisibility(true);
  stt22Vis->SetForceSolid(true);
  stt22Logical->SetVisAttributes(stt22Vis);

  // ---------------------------------------------------------
  // 
  // ---------------------------------------------------------

  if (nextSTTSensorID != 3761) {
    G4Exception(
       "StrawTubeGeometry::Construct",
       "STT004",
       FatalException,
       "Unexpected number of STT tubes. Expected 3761."
    );
  }

  G4cout << "STT: geometrin är färdig. "
     << nextSTTSensorID
     << " gastuber skapade."
     << G4endl;
}

// =============================================================
// 
// =============================================================

void StrawTubeGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new StrawTubeSD("StrawTubeSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "StrawTubeGeometry::ConstructSDandField",
         "STT_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  for (auto* logicalVolume : fSensitiveVolumes)
  {
    attach(logicalVolume, logicalVolume->GetName());
  }

  G4cout << "StrawTube: sensitive detector attached to "
     << fSensitiveVolumes.size() << " gas volumes."
     << G4endl;

  G4cout << "StrawTube: sensitive detector registered, CSV output in "
     << StrawTubeOutput::Instance().Directory() << G4endl;
}
