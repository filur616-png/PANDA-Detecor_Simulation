Forward Tracker

The FT geometry consists of eight detector stations (`ft1`, `ft2`, `ft3`, `ft3a`, `ft3b`, `ft4`, `ft5`, and `ft6`). All stations are composed of the same material, ArCO₂, but have different dimensions and positions along the Z-axis.

Material

| Material                | Usage                      |
| ----------------------- | -------------------------- |
| ArCO₂ (argon–carbon dioxide) | All eight FT stations      |

The material is retrieved from `PANDAMaterialManager` using the name `"ArCO2"`. The exact mixing ratio and density are not specified in this code and must be verified within the material management system.

Station Dimensions and Positioning

All dimensions provided below are full dimensions, not Geant4 half-lengths.

| Station | X (mm) | Y (mm) | Z-thickness (mm) | Z-position (mm) |
| ------- | ------ | ------ | --------------- | --------------- |
| FT1     | 1338   | 640    | 150             | 2550            |
| FT2     | 1338   | 640    | 150             | 2800            |
| FT3     | 1782   | 600    | 150             | 3400            |
| FT3a    | 1782   | 600    | 140             | 3700            |
| FT3b    | 1782   | 600    | 150             | 3900            |
| FT4     | 1782   | 600    | 150             | 4100            |
| FT5     | 3923   | 1200   | 150             | 4800            |
| FT6     | 3923   | 1200   | 150             | 5000            | Beam Pipe Hole

Each station features a central, square hole, created by subtracting a smaller `G4Box` from the larger station volume.

| Parameter      | Dimension |
| -------------- | --------- |
| Hole width X   | 131.5 mm  |
| Hole height Y  | 131.5 mm  |
| Hole length Z  | 150.5 mm  |

Thus, the hole measures 131.5 × 131.5 mm when viewed from the front.

Note that the Z-length of the hole is 150.5 mm, while the thickness of the stations is either 140 mm or 150 mm. This means the hole passes completely through the station.

Geometric Construction

Each station is constructed using:

- A `G4Box` for the station's outer shape.
- A `G4Box` for the beam pipe hole.
- A `G4SubtractionSolid` to create the station with the hole.
- A `G4LogicalVolume` with ArCO₂ as the material.
- A `G4PVPlacement` for positioning within the world volume.

All stations are centered at X = 0 and Y = 0. They differ only in size and Z-position.

Sensitive Detectors

Each station is assigned its own `G4MultiFunctionalDetector` configured to record energy deposition (`G4PSEnergyDeposit`).

| Station | Sensitive detector |
| ------- | ------------------ |
| FT1     | ft1d               |
| FT2     | ft2d               |
| FT3     | ft3d               |
| FT3a    | ft3ad              |
| FT3b    | ft3bd              |
| FT4     | ft4d               |
| FT5     | ft5d               |
| FT6     | ft6d               | This means that energy deposition is recorded separately for each station.