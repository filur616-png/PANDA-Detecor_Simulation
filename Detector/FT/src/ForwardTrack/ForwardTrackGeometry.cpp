// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "ForwardTrack/ForwardTrackGeometry.h"
#include "ForwardTrack/ForwardTrackSD.h"
#include "ForwardTrack/ForwardTrackOutput.h"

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
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4PSEnergyDeposit.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4Exception.hh"
#include "G4ios.hh"

namespace
{
  G4LogicalVolume* CreateFTStation(
     const G4String& name,
     G4Material* material,
     G4double sizeX,
     G4double sizeY,
     G4double sizeZ,
     G4double holeX,
     G4double holeY,
     G4double holeZ,
     G4double zPosition,
     G4LogicalVolume* worldL,
     const G4Colour& colour)
  {
    auto* wall = new G4Box(
       name + "_wall",
       sizeX / 2.0,
       sizeY / 2.0,
       sizeZ / 2.0
    );

    auto* hole = new G4Box(
       name + "_hole",
       holeX / 2.0,
       holeY / 2.0,
       holeZ / 2.0
    );

    auto* wallWithHole = new G4SubtractionSolid(
       name + "_with_hole",
       wall,
       hole
    );

    auto* logical = new G4LogicalVolume(
       wallWithHole,
       material,
       name + "_with_hole"
    );

    new G4PVPlacement(
       nullptr,
       G4ThreeVector(0.0, 0.0, zPosition),
       logical,
       name + "_with_hole",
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
// 
// -----------------------------------------------------------------------------
void ForwardTrackGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception(
       "ForwardTrackGeometry::Construct",
       "FT001",
       FatalException,
       "worldL is nullptr."
    );
    return;
  }

  G4cout << "ForwardTrackGeometry: bygger FT-geometrin..." << G4endl;

  G4Material* ArCO2 =
     PANDAMaterialManager::GetMaterial("ArCO2");

  if (ArCO2 == nullptr)
  {
    G4Exception(
       "ForwardTrackGeometry::Construct",
       "FT002",
       FatalException,
       "Could not retrieve ArCO2 material."
    );
    return;
  }

  const G4double holeX = 131.5 * mm;
  const G4double holeY = 131.5 * mm;
  const G4double holeZ = 150.5 * mm;

  struct StationParameters
  {
    const char* name;
    G4double sizeX;
    G4double sizeY;
    G4double sizeZ;
    G4double zPosition;
    G4Colour colour;
  };

  const StationParameters stations[] =
  {
    {
      "ft1",
         1338.0 * mm,
         640.0 * mm,
         150.0 * mm,
         2550 * mm,
         G4Colour(1.0, 1.0, 1.0, 1.0)
    },
    {
      "ft2",
         1338.0 * mm,
         640.0 * mm,
         150.0 * mm,
         2800.0 * mm,
         G4Colour(1.0, 1.0, 1.0, 1.0)
    },
    {
      "ft3",
         1782.0 * mm,
         600.0 * mm,
         150.0 * mm,
         3400.0 * mm,
         G4Colour(1.0, 0.0, 0.0, 1.0)
    },
    {
      "ft3a",
         1782.0 * mm,
         600.0 * mm,
         140.0 * mm,
         3700.0 * mm,
         G4Colour(1.0, 0.0, 0.0, 1.0)
    },
    {
      "ft3b",
         1782.0 * mm,
         600.0 * mm,
         150.0 * mm,
         3900.0 * mm,
         G4Colour(1.0, 0.0, 0.0, 1.0)
    },
    {
      "ft4",
         1782.0 * mm,
         600.0 * mm,
         150.0 * mm,
         4100.0 * mm,
         G4Colour(1.0, 0.0, 0.0, 1.0)
    },
    {
      "ft5",
         3923.0 * mm,
         1200.0 * mm,
         150.0 * mm,
         4800.0 * mm,
         G4Colour(0.0, 1.0, 1.0, 1.0)
    },
    {
      "ft6",
         3923.0 * mm,
         1200.0 * mm,
         150.0 * mm,
         5000.0 * mm,
         G4Colour(0.0, 1.0, 1.0, 1.0)
    }
  };

  for (const auto& station : stations)
  {
    G4LogicalVolume* logical = CreateFTStation(
       station.name,
       ArCO2,
       station.sizeX,
       station.sizeY,
       station.sizeZ,
       holeX,
       holeY,
       holeZ,
       station.zPosition,
       worldL,
       station.colour
    );

    fSensitiveVolumes.push_back(
       {logical, nullptr}
    );
  }

  const char* detectorNames[] =
  {
    "ft1d",
       "ft2d",
       "ft3d",
       "ft3ad",
       "ft3bd",
       "ft4d",
       "ft5d",
       "ft6d"
  };

  for (std::size_t i = 0; i < fSensitiveVolumes.size(); ++i)
  {
    fSensitiveVolumes[i].detectorName = detectorNames[i];
  }

  G4cout << "ForwardTrackGeometry: åtta FT-stationer skapade." << G4endl;
}

// -----------------------------------------------------------------------------
// 
// -----------------------------------------------------------------------------

void ForwardTrackGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new ForwardTrackSD("ForwardTrackSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "ForwardTrackGeometry::ConstructSDandField",
         "FT_SD",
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
    G4cout << "ForwardTrack sensitive volume registered: "
       << volume.detectorName << G4endl;
  }

  G4cout << "ForwardTrack: sensitive detector registered, CSV output in "
     << ForwardTrackOutput::Instance().Directory() << G4endl;
}
