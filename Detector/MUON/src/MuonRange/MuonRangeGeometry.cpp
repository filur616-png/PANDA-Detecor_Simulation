// ################################################################
// This code defines the detector’s various physical components, including 
// their materials, dimensions, placement, and colors. It also integrates a 
// Sensitive Detector so that particles passing through the selected volumes can be recorded.
// ################################################################

#include "MuonRange/MuonRangeGeometry.h"
#include "MuonRange/MuonRangeSD.h"
#include "MuonRange/MuonRangeOutput.h"

#include "G4Exception.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SDManager.hh"
#include "G4ios.hh"

#include "G4Exception.hh"
#include "G4ios.hh"
#include "G4SubtractionSolid.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"

#include "G4Tubs.hh"
#include "G4Orb.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"

#include "G4SDManager.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"
void MuonRangeGeometry::Construct(G4LogicalVolume* worldL)
{
  if (worldL == nullptr)
  {
    G4Exception("MuonRangeGeometry::Construct", "MUON001", FatalException,
       "World logical volume is null.");
    return;
  }
  G4int nextMuonSensorID = 0;
  G4cout << "Construct: bygger geometrin" << G4endl;


  G4NistManager* nist = G4NistManager::Instance();
  G4Material* iron = nist->FindOrBuildMaterial("G4_Fe");


  
  // #############################################################################
  //
  // #############################################################################
  //       Muon Barrel 1
  //
  // #############################################################################

  G4double MinMB1 = 1490.0 * mm;
  G4double maxMB1 = 1550.0 * mm;
  G4double zMB1 = 4875.0 * mm;
  G4double PhiMB1 = 0.0 * deg;
  G4double DPhiMB1 = 360.0 * deg;
  G4double radiusMB1 = 156.0 * mm;

  G4Tubs* Muon_B1 = new G4Tubs("muon_b1", MinMB1, maxMB1, zMB1/2, PhiMB1,
     DPhiMB1);

  G4LogicalVolume* Muon_B1L = new G4LogicalVolume( Muon_B1, iron ,"muon_b1");

  G4VPhysicalVolume* Muon_B1P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B1L,"muon_b1", worldL, false, 0, true);

  G4VisAttributes* mb1 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0));
  mb1->SetVisibility(true);
  mb1->SetForceSolid(true);
  Muon_B1L->SetVisAttributes(mb1);

  //###############################################################
  //##############    Muon Barrel 2       #################
  //###############################################################

  G4double MinMB2 = 1580.0 * mm;
  G4double maxMB2 = 1610.0 * mm;
  G4double zMB2 = 4875.0 * mm;
  G4double PhiMB2 = 0.0 * deg;
  G4double DPhiMB2 = 360.0 * deg;
  G4double radiusMB2 = 156.0 * mm;

  G4Tubs* Muon_B2 = new G4Tubs("muon_b2", MinMB2, maxMB2, zMB2 /2, PhiMB2,
     DPhiMB2);

  G4LogicalVolume* Muon_B2L = new G4LogicalVolume( Muon_B2, iron ,"muon_b2");

  G4VPhysicalVolume* Muon_B2P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B2L,"muon_b2", worldL, false, 0, true);

  G4VisAttributes* mb2 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb2->SetVisibility(true);
  mb2->SetForceSolid(true);
  Muon_B2L->SetVisAttributes(mb2);

  //###############################################################
  //##############   Muon Barrel 3         #################
  //###############################################################

  G4double MinMB3 = 1640.0 * mm;
  G4double maxMB3 = 1670.0 * mm;
  G4double zMB3 = 4875.0 * mm;
  G4double PhiMB3 = 0.0 * deg;
  G4double DPhiMB3 = 360.0 * deg;
  G4double radiusMB3 = 156.0 * mm;

  G4Tubs* Muon_B3 = new G4Tubs("muon_b3", MinMB3, maxMB3, zMB3 /2, PhiMB3,
     DPhiMB3);

  G4LogicalVolume* Muon_B3L = new G4LogicalVolume( Muon_B3, iron ,"muon_b3");

  G4VPhysicalVolume* Muon_B3P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B3L,"muon_b3", worldL, false, 0, true);

  G4VisAttributes* mb3 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb3->SetVisibility(true);
  mb3->SetForceSolid(true);
  Muon_B3L->SetVisAttributes(mb3);

  //###############################################################
  //##############   Muon Barrel 4         #################
  //###############################################################

  G4double MinMB4 = 1700.0 * mm;
  G4double maxMB4 = 1730.0 * mm;
  G4double zMB4 = 4875.0 * mm;
  G4double PhiMB4 = 0.0 * deg;
  G4double DPhiMB4 = 360.0 * deg;
  G4double radiusMB4 = 156.0 * mm;

  G4Tubs* Muon_B4 = new G4Tubs("muon_b4", MinMB4, maxMB4, zMB4 /2, PhiMB4,
     DPhiMB4);

  G4LogicalVolume* Muon_B4L = new G4LogicalVolume( Muon_B4, iron ,"muon_b4");

  G4VPhysicalVolume* Muon_B4P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B4L,"muon_b4", worldL, false, 0, true);

  G4VisAttributes* mb4 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb4->SetVisibility(true);
  mb4->SetForceSolid(true);
  Muon_B4L->SetVisAttributes(mb4);

  //###############################################################
  //############## Muon Barrel 5          #################
  //###############################################################

  G4double MinMB5 = 1760.0 * mm;
  G4double maxMB5 = 1790.0 * mm;
  G4double zMB5 = 4875.0 * mm;
  G4double PhiMB5 = 0.0 * deg;
  G4double DPhiMB5 = 360.0 * deg;
  G4double radiusMB5 = 156.0 * mm;

  G4Tubs* Muon_B5 = new G4Tubs("muon_b5", MinMB5, maxMB5, zMB5 /2, PhiMB5,
     DPhiMB5);

  G4LogicalVolume* Muon_B5L = new G4LogicalVolume( Muon_B5, iron ,"muon_b5");

  G4VPhysicalVolume* Muon_B5P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B5L,"muon_b5", worldL, false, 0, true);

  G4VisAttributes* mb5 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb5->SetVisibility(true);
  mb5->SetForceSolid(true);
  Muon_B5L->SetVisAttributes(mb5);

  //###############################################################
  //############## Muon Barrel 6          #################
  //###############################################################

  G4double MinMB6 = 1820.0 * mm;
  G4double maxMB6 = 1850.0 * mm;
  G4double zMB6 = 4875.0 * mm;
  G4double PhiMB6 = 0.0 * deg;
  G4double DPhiMB6 = 360.0 * deg;
  G4double radiusMB6 = 156.0 * mm;

  G4Tubs* Muon_B6 = new G4Tubs("muon_b6", MinMB6, maxMB6, zMB6 /2, PhiMB6,
     DPhiMB6);

  G4LogicalVolume* Muon_B6L = new G4LogicalVolume( Muon_B6, iron ,"muon_b6");

  G4VPhysicalVolume* Muon_B6P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B6L,"muon_b6", worldL, false, 0, true);

  G4VisAttributes* mb6 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb6->SetVisibility(true);
  mb6->SetForceSolid(true);
  Muon_B6L->SetVisAttributes(mb6);

  //###############################################################
  //############## Muon Barrel 7          #################
  //###############################################################

  G4double MinMB7 = 1880.0 * mm;
  G4double maxMB7 = 1910.0 * mm;
  G4double zMB7 = 4875.0 * mm;
  G4double PhiMB7 = 0.0 * deg;
  G4double DPhiMB7 = 360.0 * deg;
  G4double radiusMB7 = 156.0 * mm;

  G4Tubs* Muon_B7 = new G4Tubs("muon_b7", MinMB7, maxMB7, zMB7 /2, PhiMB7,
     DPhiMB7);

  G4LogicalVolume* Muon_B7L = new G4LogicalVolume( Muon_B7, iron ,"muon_b7");

  G4VPhysicalVolume* Muon_B7P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B7L,"muon_b7", worldL, false, 0, true);

  G4VisAttributes* mb7 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb7->SetVisibility(true);
  mb7->SetForceSolid(true);
  Muon_B7L->SetVisAttributes(mb7);

  //###############################################################
  //############## Muon Barrel 8          #################
  //###############################################################

  G4double MinMB8 = 1940.0 * mm;
  G4double maxMB8 = 1970.0 * mm;
  G4double zMB8 = 4875.0 * mm;
  G4double PhiMB8 = 0.0 * deg;
  G4double DPhiMB8 = 360.0 * deg;
  G4double radiusMB8 = 156.0 * mm;

  G4Tubs* Muon_B8 = new G4Tubs("muon_b8", MinMB8, maxMB8, zMB8 /2, PhiMB8,
     DPhiMB8);

  G4LogicalVolume* Muon_B8L = new G4LogicalVolume( Muon_B8, iron ,"muon_b8");

  G4VPhysicalVolume* Muon_B8P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B8L,"muon_b8", worldL, false, 0, true);

  G4VisAttributes* mb8 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb8->SetVisibility(true);
  mb8->SetForceSolid(true);
  Muon_B8L->SetVisAttributes(mb8);

  //###############################################################
  //############## Muon Barrel 9           #################
  //###############################################################

  G4double MinMB9 = 2000.0 * mm;
  G4double maxMB9 = 2030.0 * mm;
  G4double zMB9 = 4875.0 * mm;
  G4double PhiMB9 = 0.0 * deg;
  G4double DPhiMB9 = 360.0 * deg;
  G4double radiusMB9 = 156.0 * mm;

  G4Tubs* Muon_B9 = new G4Tubs("muon_b9", MinMB9, maxMB9, zMB9 /2, PhiMB9,
     DPhiMB9);

  G4LogicalVolume* Muon_B9L = new G4LogicalVolume( Muon_B9, iron ,"muon_b9");

  G4VPhysicalVolume* Muon_B9P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B9L,"muon_b9", worldL, false, 0, true);

  G4VisAttributes* mb9 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb9->SetVisibility(true);
  mb9->SetForceSolid(true);
  Muon_B9L->SetVisAttributes(mb9);

  //###############################################################
  //############## Muon Barrel 10           #################
  //###############################################################

  G4double MinMB10 = 2060.0 * mm;
  G4double maxMB10 = 2090.0 * mm;
  G4double zMB10 = 4875.0 * mm;
  G4double PhiMB10 = 0.0 * deg;
  G4double DPhiMB10 = 360.0 * deg;
  G4double radiusMB10 = 156.0 * mm;

  G4Tubs* Muon_B10 = new G4Tubs("muon_b10", MinMB10, maxMB10, zMB10 /2, PhiMB10,
     DPhiMB10);

  G4LogicalVolume* Muon_B10L = new G4LogicalVolume( Muon_B10, iron ,"muon_b10");

  G4VPhysicalVolume* Muon_B10P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B10L,"muon_b10", worldL, false, 0, true);

  G4VisAttributes* mb10 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb10->SetVisibility(true);
  mb10->SetForceSolid(true);
  Muon_B10L->SetVisAttributes(mb10);

  //###############################################################
  //############## Muon Barrel 11           #################
  //###############################################################

  G4double MinMB11 = 2120.0 * mm;
  G4double maxMB11 = 2150.0 * mm;
  G4double zMB11 = 4875.0 * mm;
  G4double PhiMB11 = 0.0 * deg;
  G4double DPhiMB11 = 360.0 * deg;
  G4double radiusMB11 = 156.0 * mm;

  G4Tubs* Muon_B11 = new G4Tubs("muon_b11", MinMB11, maxMB11, zMB11 /2, PhiMB11,
     DPhiMB11);

  G4LogicalVolume* Muon_B11L = new G4LogicalVolume( Muon_B11, iron ,"muon_b11");

  G4VPhysicalVolume* Muon_B11P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B11L,"muon_b11", worldL, false, 0, true);

  G4VisAttributes* mb11 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb11->SetVisibility(true);
  mb11->SetForceSolid(true);
  Muon_B11L->SetVisAttributes(mb11);

  //###############################################################
  //############## Muon Barrel 12           #################
  //###############################################################

  G4double MinMB12 = 2180.0 * mm;
  G4double maxMB12 = 2210.0 * mm;
  G4double zMB12 = 4875.0 * mm;
  G4double PhiMB12 = 0.0 * deg;
  G4double DPhiMB12 = 360.0 * deg;
  G4double radiusMB12 = 156.0 * mm;

  G4Tubs* Muon_B12 = new G4Tubs("muon_b12", MinMB12, maxMB12, zMB12 /2, PhiMB12,
     DPhiMB12);

  G4LogicalVolume* Muon_B12L = new G4LogicalVolume( Muon_B12, iron ,"muon_b12");

  G4VPhysicalVolume* Muon_B12P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B12L,"muon_b12", worldL, false, 0, true);

  G4VisAttributes* mb12 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb12->SetVisibility(true);
  mb12->SetForceSolid(true);
  Muon_B12L->SetVisAttributes(mb12);

  //###############################################################
  //############## Muon Barrel 13           #################
  //###############################################################

  G4double MinMB13 = 2240.0 * mm;
  G4double maxMB13 = 2300.0 * mm;
  G4double zMB13 = 4875.0 * mm;
  G4double PhiMB13 = 0.0 * deg;
  G4double DPhiMB13 = 360.0 * deg;
  G4double radiusMB13 = 156.0 * mm;

  G4Tubs* Muon_B13 = new G4Tubs("muon_b13", MinMB13, maxMB13, zMB13 /2, PhiMB13,
     DPhiMB13);

  G4LogicalVolume* Muon_B13L = new G4LogicalVolume( Muon_B13, iron ,"muon_b13");

  G4VPhysicalVolume* Muon_B13P = new G4PVPlacement(nullptr, G4ThreeVector(),
     Muon_B13L,"muon_b13", worldL, false, 0, true);

  G4VisAttributes* mb13 = new G4VisAttributes(G4Colour(1.0, 0.0, 1.0));
  mb13->SetVisibility(true);
  mb13->SetForceSolid(true);
  Muon_B13L->SetVisAttributes(mb13);

  //###############################################################
  //############## Muon Cap 1            #################
  //###############################################################

  G4double MC1x = 4840 * mm;
  G4double MC1y = 4815 * mm;
  G4double MC1z = 60 * mm;

  G4Box* Muon_Cap_wall1 = new G4Box("mc1", MC1x/2, MC1y/2, MC1z/2);

  G4double h1x = 1338.0 * mm;
  G4double h1y = 640.0 * mm;
  G4double h1z = 61 * mm;

  G4Box* HOLE1 = new G4Box("hole1", h1x /2, h1y /2, h1z /2);

  G4SubtractionSolid* WALL_with_hole1 = new G4SubtractionSolid("mc1", Muon_Cap_wall1,
     HOLE1);

  G4LogicalVolume* WALL_with_hole1L = new G4LogicalVolume( WALL_with_hole1, iron,
     "mc1");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 2485 * mm), WALL_with_hole1L, "mc1",
     worldL, false, 0, true);

  G4VisAttributes* mcw1 = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.5));
  mcw1->SetVisibility(true);
  mcw1->SetForceSolid(true);
  WALL_with_hole1L->SetVisAttributes(mcw1);

  //###############################################################
  //############## Muon Cap 2            #################
  //###############################################################

  G4double MC2x = 4840 * mm;
  G4double MC2y = 4815 * mm;
  G4double MC2z = 60 * mm;

  G4Box* Muon_Cap_wall2 = new G4Box("mc2", MC2x/2, MC2y/2, MC2z/2);

  G4double h2x = 1338.0 * mm;
  G4double h2y = 640.0 * mm;
  G4double h2z = 61 * mm;

  G4Box* HOLE2 = new G4Box("hole2", h2x /2, h2y /2, h2z /2);

  G4SubtractionSolid* WALL_with_hole2 = new G4SubtractionSolid("mc2", Muon_Cap_wall2,
     HOLE2);

  G4LogicalVolume* WALL_with_hole2L = new G4LogicalVolume( WALL_with_hole2, iron,
     "mc2");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 2575 * mm), WALL_with_hole2L, "mc2",
     worldL, false, 0, true);

  G4VisAttributes* mcw2 = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.5));
  mcw2->SetVisibility(true);
  mcw2->SetForceSolid(true);
  WALL_with_hole2L->SetVisAttributes(mcw2);

  //###############################################################
  //############## Muon Cap 3           #################
  //###############################################################

  G4double MC3x = 4840 * mm;
  G4double MC3y = 4815 * mm;
  G4double MC3z = 60 * mm;

  G4Box* Muon_Cap_wall3 = new G4Box("mc3", MC3x /2, MC3y /2, MC3z /2);

  G4double h3x = 1338.0 * mm;
  G4double h3y = 640.0 * mm;
  G4double h3z = 61 * mm;
 
  G4Box* HOLE3 = new G4Box("hole3", h3x /2, h3y /2, h3z /2);

  G4SubtractionSolid* WALL_with_hole3 = new G4SubtractionSolid("mc3", Muon_Cap_wall3,
     HOLE3);

  G4LogicalVolume* WALL_with_hole3L = new G4LogicalVolume( WALL_with_hole3, iron,
     "mc3");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 2665 * mm), WALL_with_hole3L, "mc3",
     worldL, false, 0, true);

  G4VisAttributes* mcw3 = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.5));
  mcw3->SetVisibility(true);
  mcw3->SetForceSolid(true);
  WALL_with_hole3L->SetVisAttributes(mcw3);

  //###############################################################
  //############## Muon Cap 4            #################
  //###############################################################

  G4double MC4x = 4840 * mm;
  G4double MC4y = 4815 * mm;
  G4double MC4z = 60 * mm;

  G4Box* Muon_Cap_wall4 = new G4Box("mc4", MC4x /2, MC4y /2, MC4z /2);

  G4double h4x = 1338.0 * mm;
  G4double h4y = 640.0 * mm;
  G4double h4z = 61 * mm;


  G4Box* HOLE4 = new G4Box("hole4", h4x /2, h4y /2, h4z /2);

  G4SubtractionSolid* WALL_with_hole4 = new G4SubtractionSolid("mc4", Muon_Cap_wall4,
     HOLE4);

  G4LogicalVolume* WALL_with_hole4L = new G4LogicalVolume( WALL_with_hole4, iron,
     "mc4");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 2755 * mm), WALL_with_hole4L, "mc4",
     worldL, false, 0, true);

  G4VisAttributes* mcw4 = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.5));
  mcw4->SetVisibility(true);
  mcw4->SetForceSolid(true);
  WALL_with_hole4L->SetVisAttributes(mcw4);

  //###############################################################
  //############## Muon Cap 5            #################
  //###############################################################

  G4double MC5x = 4840 * mm;
  G4double MC5y = 4815 * mm;
  G4double MC5z = 60 * mm;

  G4Box* Muon_Cap_wall5 = new G4Box("mc5", MC5x /2, MC5y /2, MC5z /2);

  G4double h5x = 1338.0 * mm;
  G4double h5y = 640.0 * mm;
  G4double h5z = 61 * mm;


  G4Box* HOLE5 = new G4Box("hole5", h5x /2, h5y /2, h5z /2);

  G4SubtractionSolid* WALL_with_hole5 = new G4SubtractionSolid("mc5", Muon_Cap_wall5,
     HOLE5);

  G4LogicalVolume* WALL_with_hole5L = new G4LogicalVolume( WALL_with_hole5, iron,
     "mc5");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 2845 * mm), WALL_with_hole5L, "mc5",
     worldL, false, 0, true);

  G4VisAttributes* mcw5 = new G4VisAttributes(G4Colour(0.5, 0.5, 0.5, 0.5));
  mcw5->SetVisibility(true);
  mcw5->SetForceSolid(true);
  WALL_with_hole5L->SetVisAttributes(mcw5);

  //###############################################################
  //############## Muon wall 1           #################
  //###############################################################

  G4double MW1x = 3800 * mm;
  G4double MW1y = 2565 * mm;
  G4double MW1z = 60 * mm;

  G4Box* MuonW1S = new G4Box("mw1", MW1x /2, MW1y /2, MW1z /2);

  G4LogicalVolume* MuonW1L = new G4LogicalVolume( MuonW1S, iron, "mw1");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8000 * mm), MuonW1L, "mw1", worldL,
     false, 0, true);

  G4VisAttributes* mww1 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww1->SetVisibility(true);
  mww1->SetForceSolid(true);
  MuonW1L->SetVisAttributes(mww1);

  //###############################################################
  //############## Muon wall 2          #############
  //###############################################################

  G4double MW2x = 3800 * mm;
  G4double MW2y = 2565 * mm;
  G4double MW2z = 60 * mm;

  G4Box* MuonW2S = new G4Box("mw2", MW2x /2, MW2y /2, MW2z /2);

  G4LogicalVolume* MuonW2L = new G4LogicalVolume( MuonW2S, iron, "mw2");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8065 * mm), MuonW2L, "mw2", worldL,
     false, 0, true);

  G4VisAttributes* mww2 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww2->SetVisibility(true);
  mww2->SetForceSolid(true);
  MuonW2L->SetVisAttributes(mww2);

  //###############################################################
  //############## Muon wall 3          #############
  //###############################################################

  G4double MW3x = 3800 * mm;
  G4double MW3y = 2565 * mm;
  G4double MW3z = 60 * mm;

  G4Box* MuonW3S = new G4Box("mw3", MW3x /2, MW3y /2, MW3z /2);

  G4LogicalVolume* MuonW3L = new G4LogicalVolume( MuonW3S, iron, "mw3");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8130 * mm), MuonW3L, "mw3", worldL,
     false, 0, true);

  G4VisAttributes* mww3 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww3->SetVisibility(true);
  mww3->SetForceSolid(true);
  MuonW3L->SetVisAttributes(mww3);

  //###############################################################
  //############## Muon wall 4          #################
  //###############################################################

  G4double MW4x = 3800 * mm;
  G4double MW4y = 2565 * mm;
  G4double MW4z = 60 * mm;

  G4Box* MuonW4S = new G4Box("mw4", MW4x /2, MW4y /2, MW4z /2);

  G4LogicalVolume* MuonW4L = new G4LogicalVolume( MuonW4S, iron, "mw4");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8195 * mm), MuonW4L, "mw4", worldL,
     false, 0, true);

  G4VisAttributes* mww4 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww4->SetVisibility(true);
  mww4->SetForceSolid(true);
  MuonW4L->SetVisAttributes(mww4);

  //###############################################################
  //############## Muon wall 5          #################
  //###############################################################

  G4double MW5x = 3800 * mm;
  G4double MW5y = 2565 * mm;
  G4double MW5z = 60 * mm;

  G4Box* MuonW5S = new G4Box("mw5", MW5x /2, MW5y /2, MW5z /2);

  G4LogicalVolume* MuonW5L = new G4LogicalVolume( MuonW5S, iron, "mw5");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8260 * mm), MuonW5L, "mw5", worldL,
     false, 0, true);

  G4VisAttributes* mww5 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww5->SetVisibility(true);
  mww5->SetForceSolid(true);
  MuonW5L->SetVisAttributes(mww5);

  //###############################################################
  //############## Muon wall 6          #################
  //###############################################################

  G4double MW6x = 3800 * mm;
  G4double MW6y = 2565 * mm;
  G4double MW6z = 60 * mm;

  G4Box* MuonW6S = new G4Box("mw6", MW6x /2, MW6y /2, MW6z /2);

  G4LogicalVolume* MuonW6L = new G4LogicalVolume( MuonW6S, iron, "mw6");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8325 * mm), MuonW6L, "mw6", worldL,
     false, 0, true);

  G4VisAttributes* mww6 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww6->SetVisibility(true);
  mww6->SetForceSolid(true);
  MuonW6L->SetVisAttributes(mww6);

  //###############################################################
  //############## Muon wall 7          #################
  //###############################################################

  G4double MW7x = 3800 * mm;
  G4double MW7y = 2565 * mm;
  G4double MW7z = 60 * mm;

  G4Box* MuonW7S = new G4Box("mw7", MW7x /2, MW7y /2, MW7z /2);

  G4LogicalVolume* MuonW7L = new G4LogicalVolume( MuonW7S, iron, "mw7");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8390 * mm), MuonW7L, "mw7", worldL,
     false, 0, true);

  G4VisAttributes* mww7 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww7->SetVisibility(true);
  mww7->SetForceSolid(true);
  MuonW7L->SetVisAttributes(mww7);

  //###############################################################
  //############## Muon wall 8          #################
  //###############################################################

  G4double MW8x = 3800 * mm;
  G4double MW8y = 2565 * mm;
  G4double MW8z = 60 * mm;

  G4Box* MuonW8S = new G4Box("mw8", MW8x /2, MW8y /2, MW8z /2);

  G4LogicalVolume* MuonW8L = new G4LogicalVolume( MuonW8S, iron, "mw8");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8455 * mm), MuonW8L, "mw8", worldL,
     false, 0, true);

  G4VisAttributes* mww8 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww8->SetVisibility(true);
  mww8->SetForceSolid(true);
  MuonW8L->SetVisAttributes(mww8);

  //###############################################################
  //############## Muon wall 9        #################
  //###############################################################

  G4double MW9x = 3800 * mm;
  G4double MW9y = 2565 * mm;
  G4double MW9z = 60 * mm;

  G4Box* MuonW9S = new G4Box("mw9", MW9x /2, MW9y /2, MW9z /2);

  G4LogicalVolume* MuonW9L = new G4LogicalVolume( MuonW9S, iron, "mw9");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8520 * mm), MuonW9L, "mw9", worldL,
     false, 0, true);

  G4VisAttributes* mww9 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww9->SetVisibility(true);
  mww9->SetForceSolid(true);
  MuonW9L->SetVisAttributes(mww9);

  //###############################################################
  //############## Muon wall 10        #################
  //###############################################################

  G4double MW10x = 3800 * mm;
  G4double MW10y = 2565 * mm;
  G4double MW10z = 60 * mm;

  G4Box* MuonW10S = new G4Box("mw10", MW10x /2, MW10y /2, MW10z /2);

  G4LogicalVolume* MuonW10L = new G4LogicalVolume( MuonW10S, iron, "mw10");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8585 * mm), MuonW10L, "mw10", worldL,
     false, 0, true);

  G4VisAttributes* mww10 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww10->SetVisibility(true);
  mww10->SetForceSolid(true);
  MuonW10L->SetVisAttributes(mww10);

  //###############################################################
  //############## Muon wall 11        #################
  //###############################################################

  G4double MW11x = 3800 * mm;
  G4double MW11y = 2565 * mm;
  G4double MW11z = 60 * mm;

  G4Box* MuonW11S = new G4Box("mw11", MW11x /2, MW11y /2, MW11z /2);

  G4LogicalVolume* MuonW11L = new G4LogicalVolume( MuonW11S, iron, "mw11");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8650 * mm), MuonW11L, "mw11", worldL,
     false, 0, true);

  G4VisAttributes* mww11 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww11->SetVisibility(true);
  mww11->SetForceSolid(true);
  MuonW11L->SetVisAttributes(mww11);

  //###############################################################
  //############## Muon wall 12        #################
  //###############################################################

  G4double MW12x = 3800 * mm;
  G4double MW12y = 2565 * mm;
  G4double MW12z = 60 * mm;

  G4Box* MuonW12S = new G4Box("mw12", MW12x /2, MW12y /2, MW12z /2);

  G4LogicalVolume* MuonW12L = new G4LogicalVolume( MuonW12S, iron, "mw12");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8715 * mm), MuonW12L, "mw12", worldL,
     false, 0, true);

  G4VisAttributes* mww12 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww12->SetVisibility(true);
  mww12->SetForceSolid(true);
  MuonW12L->SetVisAttributes(mww12);

  //###############################################################
  //############## Muon wall 13        #################
  //###############################################################

  G4double MW13x = 3800 * mm;
  G4double MW13y = 2565 * mm;
  G4double MW13z = 60 * mm;

  G4Box* MuonW13S = new G4Box("mw13", MW13x /2, MW13y /2, MW13z /2);

  G4LogicalVolume* MuonW13L = new G4LogicalVolume( MuonW13S, iron, "mw13");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8780 * mm), MuonW13L, "mw13", worldL,
     false, 0, true);

  G4VisAttributes* mww13 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww13->SetVisibility(true);
  mww13->SetForceSolid(true);
  MuonW13L->SetVisAttributes(mww13);

  //###############################################################
  //############## Muon wall 14        #################
  //###############################################################

  G4double MW14x = 3800 * mm;
  G4double MW14y = 2565 * mm;
  G4double MW14z = 60 * mm;

  G4Box* MuonW14S = new G4Box("mw14", MW14x /2, MW14y /2, MW14z /2);

  G4LogicalVolume* MuonW14L = new G4LogicalVolume( MuonW14S, iron, "mw14");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8845 * mm), MuonW14L, "mw14", worldL,
     false, 0, true);

  G4VisAttributes* mww14 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww14->SetVisibility(true);
  mww14->SetForceSolid(true);
  MuonW14L->SetVisAttributes(mww14);

  //###############################################################
  //############## Muon wall 15        #################
  //###############################################################

  G4double MW15x = 3800 * mm;
  G4double MW15y = 2565 * mm;
  G4double MW15z = 60 * mm;

  G4Box* MuonW15S = new G4Box("mw15", MW15x /2, MW15y /2, MW15z /2);

  G4LogicalVolume* MuonW15L = new G4LogicalVolume( MuonW15S, iron, "mw15");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8910 * mm), MuonW15L, "mw15", worldL,
     false, 0, true);

  G4VisAttributes* mww15 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww15->SetVisibility(true);
  mww15->SetForceSolid(true);
  MuonW15L->SetVisAttributes(mww15);

  //###############################################################
  //############## Muon wall 16        #################
  //###############################################################

  G4double MW16x = 3800 * mm;
  G4double MW16y = 2565 * mm;
  G4double MW16z = 60 * mm;

  G4Box* MuonW16S = new G4Box("mw16", MW16x /2, MW16y /2, MW16z /2);

  G4LogicalVolume* MuonW16L = new G4LogicalVolume( MuonW16S, iron, "mw16");

  new G4PVPlacement( nullptr, G4ThreeVector(0, 0, 8975 * mm), MuonW16L, "mw16", worldL,
     false, 0, true);

  G4VisAttributes* mww16 = new G4VisAttributes(G4Colour(0.0, 0.0, 1.0, 1.0));
  mww16->SetVisibility(true);
  mww16->SetForceSolid(true);
  MuonW16L->SetVisAttributes(mww16);

  
  // #############################################################################

  G4cout << "Construct: geometrin är färdig" << G4endl;
  return;
}

// ============================================================
// ConstructSDandField
// ============================================================

void MuonRangeGeometry::ConstructSDandField()
{
  auto* sdManager = G4SDManager::GetSDMpointer();

  auto* sd = new MuonRangeSD("MuonRangeSD");
  sdManager->AddNewDetector(sd);

  auto attach = [sd](G4LogicalVolume* logical, const G4String& label)
  {
    if (logical == nullptr)
    {
      G4Exception(
         "MuonRangeGeometry::ConstructSDandField",
         "MUON_SD",
         FatalException,
         "A sensitive logical volume is null."
      );
      return;
    }

    sd->AddVolume(logical, label);
    logical->SetSensitiveDetector(sd);
  };

  for (auto* logicalVolume : *G4LogicalVolumeStore::GetInstance())
  {
    const G4String& name = logicalVolume->GetName();

    if (name.find("muon_b") == 0)
    {
      attach(logicalVolume, "barrel");
    }
    else if (name.find("mc") == 0)
    {
      attach(logicalVolume, "cap");
    }
    else if (name.find("mw") == 0)
    {
      attach(logicalVolume, "wall");
    }
  }

  G4cout << "MuonRange: sensitive detector registered, CSV output in "
     << MuonRangeOutput::Instance().Directory() << G4endl;
}
