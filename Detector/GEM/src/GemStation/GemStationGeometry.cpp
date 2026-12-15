// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "GemStation/GemStationGeometry.h"
#include "GemStation/GemStationSD.h"
#include "GemStation/GemStationOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "PANDA/PANDAMaterialManager.h"

#include "G4Material.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"

#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4Exception.hh"
#include "G4ios.hh"

namespace
{
  G4LogicalVolume* CreateGEMLayer(
     const G4String& name,
     G4Material* material,
     G4double innerRadius,
     G4double outerRadius,
     G4double halfThickness,
     G4double zPosition,
     G4LogicalVolume* worldL,
     const G4Colour& colour)
  {
    auto* solid = new G4Tubs(
       name,
       innerRadius,
       outerRadius,
       halfThickness,
       0.0,
       twopi
    );

    auto* logical = new G4LogicalVolume(
       solid,
       material,
       name
    );

    new G4PVPlacement(
       nullptr,
       G4ThreeVector(0.0, 0.0, zPosition),
       logical,
       name,
       worldL,
       false,
       0,
       false
    );

    auto* vis = new G4VisAttributes(colour);
    vis->SetVisibility(true);
    vis->SetForceSolid(true);

    logical->SetVisAttributes(vis);

    return logical;
  }
}

// -----------------------------------------------------------------------------
// Constructor
// -----------------------------------------------------------------------------

void GemStationGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception(
       "GemStationGeometry::Construct",
       "GEM001",
       FatalException,
       "worldL is nullptr."
    );
    return;
  }

  G4cout << "GemStationGeometry: bygger GEM-geometrin..." << G4endl;

  G4Material* ArCO2 =
     PANDAMaterialManager::GetMaterial("ArCO2");

  G4Material* copper =
     PANDAMaterialManager::GetMaterial("G4_Cu");

  G4Material* kapton =
     PANDAMaterialManager::GetMaterial("G4_KAPTON");
  if (ArCO2 == nullptr || copper == nullptr || kapton == nullptr)
  {
    G4Exception(
       "GemStationGeometry::Construct",
       "GEM002",
       FatalException,
       "Could not retrieve all GEM materials."
    );
    return;
  }

  const G4Colour copperColour(0.0, 0.0, 1.0, 0.5);
  const G4Colour kaptonColour(1.0, 0.0, 0.0, 0.5);
  const G4Colour gasColour(1.0, 0.0, 1.0, 0.15);


  struct StationParameters
  {
    G4double outerRadius;
    G4double zCu1;
    G4double zKapton1;
    G4double zCu2;
    G4double zGas;
    G4double zCu3;
    G4double zKapton2;
    G4double zCu4;
    G4int stationNumber;
  };

  const StationParameters stations[] =
  {
    {
      450.0 * mm,
         808.1 * mm,
         808.5 * mm,
         809.0 * mm,
         810.0 * mm,
         811.0 * mm,
         811.5 * mm,
         811.9 * mm,
         1
    },
    {
      450.0 * mm,
         1168.1 * mm,
         1168.5 * mm,
         1169.0 * mm,
         1170.0 * mm,
         1171.0 * mm,
         1171.5 * mm,
         1171.9 * mm,
         2
    },
    {
      560.0 * mm,
         1528.1 * mm,
         1528.5 * mm,
         1529.0 * mm,
         1530.0 * mm,
         1531.0 * mm,
         1531.5 * mm,
         1531.9 * mm,
         3
    },
    {
      740.0 * mm,
         1887.1 * mm,
         1887.5 * mm,
         1888.0 * mm,
         1890.0 * mm,
         1891.0 * mm,
         1891.5 * mm,
         1891.9 * mm,
         4
    }
  };

  const G4double innerRadius = 10.26 * mm;

  const G4double copperHalfThickness = 0.002 * mm;
  const G4double kaptonHalfThickness = 0.05 * mm;
  const G4double gasHalfThickness = 0.998 * mm;

  // -------------------------------------------------------------------------
  //
  // -------------------------------------------------------------------------

  for (const auto& station : stations)
  {
    const G4int n = station.stationNumber;

    const G4String suffix = std::to_string(n);

    CreateGEMLayer(
       "gem" + suffix + "Cu1",
       copper,
       innerRadius,
       station.outerRadius,
       copperHalfThickness,
       station.zCu1,
       worldL,
       copperColour
    );

    CreateGEMLayer(
       "gem" + suffix + "Ka1",
       kapton,
       innerRadius,
       station.outerRadius,
       kaptonHalfThickness,
       station.zKapton1,
       worldL,
       kaptonColour
    );

    CreateGEMLayer(
       "gem" + suffix + "Cu2",
       copper,
       innerRadius,
       station.outerRadius,
       copperHalfThickness,
       station.zCu2,
       worldL,
       copperColour
    );

    G4LogicalVolume* gasLogical = CreateGEMLayer(
       "gem" + suffix,
       ArCO2,
       innerRadius,
       station.outerRadius,
       gasHalfThickness,
       station.zGas,
       worldL,
       gasColour
    );

    const G4String detectorName = "ggem" + suffix;


    if (n == 1)
    {
      fSensitiveVolumes.push_back({gasLogical, "ggem1"});
    }
    else if (n == 2)
    {
      fSensitiveVolumes.push_back({gasLogical, "ggem2"});
    }
    else if (n == 3)
    {
      fSensitiveVolumes.push_back({gasLogical, "ggem3"});
    }
    else if (n == 4)
    {
      fSensitiveVolumes.push_back({gasLogical, "ggem4"});
    }

    CreateGEMLayer(
       "gem" + suffix + "Cu3",
       copper,
       innerRadius,
       station.outerRadius,
       copperHalfThickness,
       station.zCu3,
       worldL,
       copperColour
    );

    CreateGEMLayer(
       "gem" + suffix + "Ka2",
       kapton,
       innerRadius,
       station.outerRadius,
       kaptonHalfThickness,
       station.zKapton2,
       worldL,
       kaptonColour
    );

    CreateGEMLayer(
       "gem" + suffix + "Cu4",
       copper,
       innerRadius,
       station.outerRadius,
       copperHalfThickness,
       station.zCu4,
       worldL,
       copperColour
    );
  }

  G4cout << "GemStationGeometry: fyra GEM-stationer skapade." << G4endl;
}

// -----------------------------------------------------------------------------
// 
// -----------------------------------------------------------------------------

void GemStationGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();


  auto* sd = new GemStationSD("GemStationSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "GemStationGeometry::ConstructSDandField",
         "GEM_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  for (const auto& volume : fSensitiveVolumes)
  {
    if (volume.detectorName == nullptr) continue;
    attach(volume.logicalVolume, volume.detectorName);
    G4cout << "GemStation sensitive volume registered: "
       << volume.detectorName << G4endl;
  }

  G4cout << "GemStation: sensitive detector registered, CSV output in "
     << GemStationOutput::Instance().Directory() << G4endl;
}
