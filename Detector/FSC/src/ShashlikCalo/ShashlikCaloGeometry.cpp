// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "ShashlikCalo/ShashlikCaloGeometry.h"
#include "ShashlikCalo/ShashlikCaloSD.h"
#include "ShashlikCalo/ShashlikCaloOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4Box.hh"
#include "G4Colour.hh"
#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SDManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4ios.hh"

void ShashlikCaloGeometry::Construct(
   G4LogicalVolume* worldLogical)
{
  if (worldLogical == nullptr)
  {
    G4Exception(
       "ShashlikCaloGeometry::Construct",
       "FSC001",
       FatalException,
       "PANDA world logical volume is null."
    );
    return;
  }

  G4cout << "FSC: starting geometry construction" << G4endl;
  auto* nist = G4NistManager::Instance();

  auto* vacuum =
     nist->FindOrBuildMaterial("G4_Galactic");

  auto* lead =
     nist->FindOrBuildMaterial("G4_Pb");

  auto* carbon =
     nist->FindOrBuildElement("C");

  auto* hydrogen =
     nist->FindOrBuildElement("H");

  auto* BC408 = G4Material::GetMaterial("BC408", false);

  if (BC408 == nullptr)
  {
    BC408 = new G4Material(
       "BC408",
       1.032 * g/cm3,
       2
    );

    BC408->AddElement(carbon, 90. * perCent);
    BC408->AddElement(hydrogen, 10. * perCent);
  }

  constexpr G4int nModulesX = 27;
  constexpr G4int nModulesY = 14;
  constexpr G4int nLayers = 380;
  constexpr G4int nCells = 4;

  constexpr G4double cellSize = 55.0 * mm;
  constexpr G4double moduleSize = 110.0 * mm;

  constexpr G4double leadThickness = 0.275 * mm;
  constexpr G4double scintThickness = 1.5 * mm;

  constexpr G4double layerThickness =
     leadThickness + scintThickness;

  constexpr G4double detectorDepth =
     nLayers * layerThickness;

  constexpr G4double beamHoleX = 284.0 * mm;
  constexpr G4double beamHoleY = 284.0 * mm;

  constexpr G4double fscZPosition = 7500.0 * mm;

  auto* moduleSolid = new G4Box(
     "FSCModuleSolid",
     moduleSize / 2.0,
     moduleSize / 2.0,
     detectorDepth / 2.0
  );
  auto* moduleLogical = new G4LogicalVolume(
     moduleSolid,
     vacuum,
     "FSCModuleLogical"
  );

  auto* leadSolid = new G4Box(
     "FSCLeadSolid",
     moduleSize / 2.0,
     moduleSize / 2.0,
     leadThickness / 2.0
  );

  auto* leadLogical = new G4LogicalVolume(
     leadSolid,
     lead,
     "FSCLeadLogical"
  );

  auto* scintSolid = new G4Box(
     "FSCScintillatorSolid",
     cellSize / 2.0,
     cellSize / 2.0,
     scintThickness / 2.0
  );

  fScintillatorLogical = new G4LogicalVolume(
     scintSolid,
     BC408,
     "FSCScintillatorLogical"
  );

  const G4double cellX[nCells] = {
    -cellSize / 2.0,
       cellSize / 2.0,
       -cellSize / 2.0,
       cellSize / 2.0
  };

  const G4double cellY[nCells] = {
    -cellSize / 2.0,
       -cellSize / 2.0,
       cellSize / 2.0,
       cellSize / 2.0
  };

  for (G4int layer = 0; layer < nLayers; ++layer)
  {
    const G4double z =
       -detectorDepth / 2.0
    + layer * layerThickness;

    const G4double leadZ =
       z + leadThickness / 2.0;
    new G4PVPlacement(
       nullptr,
       G4ThreeVector(0., 0., leadZ),
       leadLogical,
       "FSCLead",
       moduleLogical,
       false,
       layer,
       false
    );

    const G4double scintZ =
       z + leadThickness + scintThickness / 2.0;

    for (G4int cell = 0; cell < nCells; ++cell)
    {
      const G4int cellCopyNo =
         layer * nCells + cell;

      new G4PVPlacement(
         nullptr,
         G4ThreeVector(
            cellX[cell],
            cellY[cell],
            scintZ
         ),
         fScintillatorLogical,
         "FSCScintillator",
         moduleLogical,
         false,
         cellCopyNo,
         false
      );
    }
  }

  G4int moduleID = 0;
  G4int skippedModules = 0;

  for (G4int row = 0; row < nModulesY; ++row)
  {
    for (G4int col = 0; col < nModulesX; ++col)
    {
      const G4double x =
         (col - (nModulesX - 1) / 2.0) * moduleSize;

      const G4double y =
         (row - (nModulesY - 1) / 2.0) * moduleSize;

      const G4double moduleMinX =
         x - moduleSize / 2.0;

      const G4double moduleMaxX =
         x + moduleSize / 2.0;

      const G4double moduleMinY =
         y - moduleSize / 2.0;

      const G4double moduleMaxY =
         y + moduleSize / 2.0;

      const G4bool overlapsBeamHole =
         (moduleMinX < beamHoleX / 2.0 &&
         moduleMaxX > -beamHoleX / 2.0 &&
         moduleMinY < beamHoleY / 2.0 &&
         moduleMaxY > -beamHoleY / 2.0);

      if (overlapsBeamHole)
      {
        ++skippedModules;
        continue;
      }

      new G4PVPlacement(
         nullptr,
         G4ThreeVector(x, y, fscZPosition),
         moduleLogical,
         "FSCModule",
         worldLogical,
         false,
         moduleID,
         false
      );

      ++moduleID;
    }
  }

  auto* leadVis = new G4VisAttributes(
     G4Colour(0.5, 0.5, 0.5)
  );

  leadVis->SetVisibility(true);
  leadVis->SetForceSolid(true);
  leadLogical->SetVisAttributes(leadVis);

  auto* scintVis = new G4VisAttributes(
     G4Colour(0.0, 1.0, 1.0)
  );

  scintVis->SetVisibility(true);
  scintVis->SetForceSolid(true);
  fScintillatorLogical->SetVisAttributes(scintVis);

  G4cout << "====================================" << G4endl;
  G4cout << "PANDA FSC constructed" << G4endl;
  G4cout << "Placed modules: " << moduleID << G4endl;
  G4cout << "Skipped modules: " << skippedModules << G4endl;
  G4cout << "Cells per module: " << nCells << G4endl;
  G4cout << "Layers: " << nLayers << G4endl;
  G4cout << "Channels: "
     << moduleID * nLayers * nCells << G4endl;
  G4cout << "Detector depth: "
     << detectorDepth / mm << " mm" << G4endl;
  G4cout << "FSC Z position: "
     << fscZPosition / mm << " mm" << G4endl;
  G4cout << "====================================" << G4endl;
}
void ShashlikCaloGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new ShashlikCaloSD("ShashlikCaloSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "ShashlikCaloGeometry::ConstructSDandField",
         "FSC_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fScintillatorLogical == nullptr)
  {
    G4Exception(
       "ShashlikCaloGeometry::ConstructSDandField",
       "FSC002",
       FatalException,
       "FSC scintillator logical volume is null."
    );
    return;
  }

  attach(fScintillatorLogical, "scint");

  G4cout << "ShashlikCalo: sensitive detector registered, CSV output in "
     << ShashlikCaloOutput::Instance().Directory() << G4endl;
}
