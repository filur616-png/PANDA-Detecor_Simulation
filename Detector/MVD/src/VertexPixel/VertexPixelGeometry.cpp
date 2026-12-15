// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "VertexPixel/VertexPixelGeometry.h"
#include "VertexPixel/VertexPixelSD.h"
#include "VertexPixel/VertexPixelOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "PANDA/PANDAMaterialManager.h"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4Material.hh"

#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "G4SDManager.hh"
#include "G4VSensitiveDetector.hh"

#include "G4Exception.hh"
#include "G4ios.hh"

#include <cmath>

// ============================================================
// Construct
// ============================================================
void VertexPixelGeometry::Construct(G4LogicalVolume* mother)
{
  G4cout << "MVD: starting geometry construction" << G4endl;

  if (mother == nullptr)
  {
    G4Exception(
       "VertexPixelGeometry::Construct()",
       "MVD001",
       FatalException,
       "Mother logical volume is null."
    );
    return;
  }

  fMotherLogical = mother;
  fSensitiveVolumes.clear();

  // --------------------------------------------------------
  // Material
  // --------------------------------------------------------

  G4Material* silicon =
     PANDAMaterialManager::GetMaterial("G4_Si");

  if (silicon == nullptr)
  {
    G4Exception(
       "VertexPixelGeometry::Construct()",
       "MVD002",
       FatalException,
       "Silicon material could not be found."
    );
    return;
  }

  // --------------------------------------------------------
  // Sensor copy number
  // --------------------------------------------------------

  G4int nextMVDSensorID = 0;


  const G4Colour barrelColour(0.0, 1.0, 0.0);
  const G4Colour pixelDiskColour(0.0, 0.6, 1.0);
  const G4Colour stripDiskColour(1.0, 0.5, 0.0);

  // ========================================================
  // Generic barrel ring builder
  // ========================================================

  auto BuildMVDBarrelRing =
     [&](const G4String& barName,
     G4double width,
     G4double height,
     G4double segmentLength,
     G4double radius,
     G4int numberOfBars,
     G4double zPosition,
     const G4Colour& colour)
  {
    auto* solid = new G4Box(
       barName + "_Solid",
       width / 2.0,
       height / 2.0,
       segmentLength / 2.0
    );

    auto* logical = new G4LogicalVolume(
       solid,
       silicon,
       barName + "_Logical"
    );

    auto* vis = new G4VisAttributes(colour);
    vis->SetVisibility(true);
    vis->SetForceSolid(true);
    logical->SetVisAttributes(vis);

    fSensitiveVolumes.push_back(logical);

    for (G4int i = 0; i < numberOfBars; ++i)
    {
      const G4double phi =
         twopi * static_cast<G4double>(i) / numberOfBars;

      const G4double x = radius * std::cos(phi);
      const G4double y = radius * std::sin(phi);

      G4RotationMatrix rotation;
      rotation.rotateZ(phi - 90.0 * deg);

      const G4Transform3D transform(
         rotation,
         G4ThreeVector(x, y, zPosition)
      );

      new G4PVPlacement(
         transform,
         logical,
         barName,
         fMotherLogical,
         false,
         nextMVDSensorID++,
         false
      );
    }
  };

  // ========================================================
  // MVD BARREL 1A
  // ========================================================

  const G4double b1aLength = 25.0 * mm;
  const G4double b1aSegment = b1aLength / 2.0;
  const G4double b1aWidth = 5.0 * mm;
  const G4double b1aHeight = 0.95 * mm;
  const G4double b1aRadius = 21.8 * mm;
  const G4int b1aBars = 7;

  BuildMVDBarrelRing(
     "MVD_b1a",
     b1aWidth, b1aHeight, b1aSegment,
     b1aRadius, b1aBars,
     -21.25 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b11a",
     b1aWidth, b1aHeight, b1aSegment,
     b1aRadius, b1aBars,
     -8.75 * mm, barrelColour
  );

  // ========================================================
  // MVD BARREL 1B
  // ========================================================

  const G4double b1bLength = 49.6 * mm;
  const G4double b1bSegment = b1bLength / 4.0;
  const G4double b1bWidth = 5.0 * mm;
  const G4double b1bHeight = 0.78 * mm;
  const G4double b1bRadius = 27.8 * mm;
  const G4int b1bBars = 7;

  BuildMVDBarrelRing(
     "MVD_b1b",
     b1bWidth, b1bHeight, b1bSegment,
     b1bRadius, b1bBars,
     -48.6 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b11b",
     b1bWidth, b1bHeight, b1bSegment,
     b1bRadius, b1bBars,
     -36.2 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b111b",
     b1bWidth, b1bHeight, b1bSegment,
     b1bRadius, b1bBars,
     -23.8 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b1111b",
     b1bWidth, b1bHeight, b1bSegment,
     b1bRadius, b1bBars,
     -11.4 * mm, barrelColour
  );

  // ========================================================
  // MVD BARREL 2A
  // ========================================================
  const G4double b2aLength = 137.6 * mm;
  const G4double b2aSegment = b2aLength / 4.0;
  const G4double b2aWidth = 5.0 * mm;
  const G4double b2aHeight = 0.55 * mm;
  const G4double b2aRadius = 45.3 * mm;
  const G4int b2aBars = 14;

  BuildMVDBarrelRing(
     "MVD_b2a",
     b2aWidth, b2aHeight, b2aSegment,
     b2aRadius, b2aBars,
     -75.5 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b22a",
     b2aWidth, b2aHeight, b2aSegment,
     b2aRadius, b2aBars,
     -39.1 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b222a",
     b2aWidth, b2aHeight, b2aSegment,
     b2aRadius, b2aBars,
     -4.7 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b2222a",
     b2aWidth, b2aHeight, b2aSegment,
     b2aRadius, b2aBars,
     30.5 * mm, barrelColour
  );

  // ========================================================
  // MVD BARREL 2B
  // ========================================================

  const G4double b2bLength = 137.6 * mm;
  const G4double b2bSegment = b2bLength / 4.0;
  const G4double b2bWidth = 5.0 * mm;
  const G4double b2bHeight = 0.52 * mm;
  const G4double b2bRadius = 55.8 * mm;
  const G4int b2bBars = 14;

  BuildMVDBarrelRing(
     "MVD_b2b",
     b2bWidth, b2bHeight, b2bSegment,
     b2bRadius, b2bBars,
     -75.5 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b22b",
     b2bWidth, b2bHeight, b2bSegment,
     b2bRadius, b2bBars,
     -40.1 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b222b",
     b2bWidth, b2bHeight, b2bSegment,
     b2bRadius, b2bBars,
     -4.9 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b2222b",
     b2bWidth, b2bHeight, b2bSegment,
     b2bRadius, b2bBars,
     29.5 * mm, G4Colour(0.0, 1.0, 1.0)
  );

  // ========================================================
  // MVD BARREL 3
  // ========================================================

  const G4double b3Length = 273.6 * mm;
  const G4double b3Segment = b3Length / 4.0;
  const G4double b3Width = 10.0 * mm;
  const G4double b3Height = 7.14 * mm;
  const G4double b3Radius = 89.72 * mm;
  const G4int b3Bars = 20;

  BuildMVDBarrelRing(
     "MVD_b3",
     b3Width, b3Height, b3Segment,
     b3Radius, b3Bars,
     -96.6 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b33",
     b3Width, b3Height, b3Segment,
     b3Radius, b3Bars,
     -28.2 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b333",
     b3Width, b3Height, b3Segment,
     b3Radius, b3Bars,
     40.2 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b3333",
     b3Width, b3Height, b3Segment,
     b3Radius, b3Bars,
     108.6 * mm, barrelColour
  );

  // ========================================================
  // MVD BARREL 4
  // ========================================================
  const G4double b4Length = 308.2 * mm;
  const G4double b4Segment = b4Length / 4.0;
  const G4double b4Width = 10.0 * mm;
  const G4double b4Height = 6.04 * mm;
  const G4double b4Radius = 123.2 * mm;
  const G4int b4Bars = 26;

  BuildMVDBarrelRing(
     "MVD_b4",
     b4Width, b4Height, b4Segment,
     b4Radius, b4Bars,
     -145.770 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b44",
     b4Width, b4Height, b4Segment,
     b4Radius, b4Bars,
     -68.720 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b444",
     b4Width, b4Height, b4Segment,
     b4Radius, b4Bars,
     8.330 * mm, barrelColour
  );

  BuildMVDBarrelRing(
     "MVD_b4444",
     b4Width, b4Height, b4Segment,
     b4Radius, b4Bars,
     85.380 * mm, barrelColour
  );

  // ========================================================
  // Generic MVD disk builder
  // ========================================================

  auto BuildMVDDisk =
     [&](const G4String& name,
     G4double rMin,
     G4double rMax,
     G4double zMin,
     G4double zMax,
     const G4Colour& colour)
  {
    const G4double thickness = zMax - zMin;
    const G4double zCenter = 0.5 * (zMin + zMax);

    auto* solid = new G4Tubs(
       name + "_Solid",
       rMin,
       rMax,
       thickness / 2.0,
       0.0,
       twopi
    );
    auto* logical = new G4LogicalVolume(
       solid,
       silicon,
       name + "_Logical"
    );

    auto* vis = new G4VisAttributes(colour);
    vis->SetVisibility(true);
    vis->SetForceSolid(true);
    logical->SetVisAttributes(vis);

    fSensitiveVolumes.push_back(logical);

    new G4PVPlacement(
       nullptr,
       G4ThreeVector(0.0, 0.0, zCenter),
       logical,
       name,
       fMotherLogical,
       false,
       nextMVDSensorID++,
       false
    );
  };

  // ========================================================
  // MVD PIXEL DISKS 1-4
  // ========================================================

  BuildMVDDisk(
     "MVDd1", 11.70 * mm, 36.56 * mm,
     19.7 * mm, 19.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd2", 11.70 * mm, 36.56 * mm,
     24.1 * mm, 24.3 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd3", 11.70 * mm, 36.56 * mm,
     39.7 * mm, 39.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd4", 11.70 * mm, 36.56 * mm,
     44.1 * mm, 44.3 * mm, pixelDiskColour
  );

  // ========================================================
  // MVD LARGER PIXEL DISKS 5-10
  // ========================================================

  BuildMVDDisk(
     "MVDd5", 11.70 * mm, 73.96 * mm,
     69.7 * mm, 69.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd6", 11.70 * mm, 73.96 * mm,
     74.1 * mm, 74.3 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd7", 11.70 * mm, 73.96 * mm,
     99.7 * mm, 99.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd8", 11.70 * mm, 73.96 * mm,
     104.1 * mm, 104.3 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd9", 11.70 * mm, 73.96 * mm,
     147.7 * mm, 147.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd10", 11.70 * mm, 73.96 * mm,
     152.1 * mm, 152.3 * mm, pixelDiskColour
  );

  // ========================================================
  // MVD STRIP DISKS 11-12
  // ========================================================

  BuildMVDDisk(
     "MVDd11", 74.33 * mm, 131.15 * mm,
     160.0 * mm, 160.3 * mm, stripDiskColour
  );

  BuildMVDDisk(
     "MVDd12", 74.33 * mm, 131.15 * mm,
     165.0 * mm, 165.3 * mm, stripDiskColour
  );

  // ========================================================
  // MVD PIXEL DISKS 13-14
  // ========================================================

  BuildMVDDisk(
     "MVDd13", 11.70 * mm, 73.96 * mm,
     217.7 * mm, 217.9 * mm, pixelDiskColour
  );

  BuildMVDDisk(
     "MVDd14", 11.70 * mm, 73.96 * mm,
     222.1 * mm, 222.3 * mm, pixelDiskColour
  );

  // ========================================================
  // MVD STRIP DISKS 15-16
  // ========================================================

  BuildMVDDisk(
     "MVDd15", 74.33 * mm, 131.15 * mm,
     204.7 * mm, 205.0 * mm, stripDiskColour
  );
  BuildMVDDisk(
     "MVDd16", 74.33 * mm, 131.15 * mm,
     209.7 * mm, 210.0 * mm, stripDiskColour
  );

  // ========================================================
  // Geometry summary
  // ========================================================

  G4cout << "MVD: geometry construction completed" << G4endl;
  G4cout << "MVD: total sensor placements = "
     << nextMVDSensorID << G4endl;

  G4cout << "MVD: sensitive logical volumes = "
     << fSensitiveVolumes.size() << G4endl;
}

// ============================================================
// ConstructSDandField
// ============================================================

void VertexPixelGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new VertexPixelSD("VertexPixelSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "VertexPixelGeometry::ConstructSDandField",
         "MVD_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  if (fSensitiveVolumes.empty())
  {
    G4Exception(
       "VertexPixelGeometry::ConstructSDandField()",
       "MVD003",
       FatalException,
       "No MVD sensitive volumes have been constructed."
    );
    return;
  }

  for (auto* logical : fSensitiveVolumes)
  {
    if (logical == nullptr) continue;

    const G4bool isDisk = (logical->GetName().find("MVDd") == 0);
    attach(logical, isDisk ? "disk" : "barrel");
  }

  G4cout << "VertexPixel: sensitive detector registered, CSV output in "
     << VertexPixelOutput::Instance().Directory() << G4endl;
}
