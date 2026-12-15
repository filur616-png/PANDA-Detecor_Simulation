FToF – Forward Time-of-Flight Detector

The FToF geometry consists of a large scintillator wall positioned in front of the forward-facing components of the detector. Unlike the FT, which comprises eight separate stations, the FToF is defined here as a single, continuous volume with a central hole for the beam pipe.


| Material | Usage            |
| -------- | ---------------- |
| BC-408   | Entire FToF wall |

The material is retrieved from PANDA’s shared material management system under the name `"BC408"`.

BC-408 is an organic plastic scintillator. The precise material definition, density, and scintillation properties are not specified in this code but must be verified in the `PANDAMaterialManager`.

Wall Dimensions and Positioning

| Parameter  | Value   |
| ---------- | ------- |
| Width X    | 5600 mm |
| Height Y   | 1400 mm |
| Thickness Z| 25 mm   |
| Z-position | 7000 mm |

The wall is thus 5.6 m wide, 1.4 m high, and 2.5 cm thick.

It is positioned centered around X = 0 and Y = 0, at Z = 7000 mm.

Beam Pipe Hole

A square hole is created by subtracting a smaller `G4Box` from the scintillator wall.

| Parameter | Value  |
| --------- | ------ |
| Width X   | 200 mm |
| Height Y  | 200 mm |
| Length Z  | 26 mm  |

The hole measures 200 × 200 mm when viewed from the front and passes through the entire wall. Its Z-length is 1 mm greater than the thickness of the wall to ensure that the subtraction extends through the entire volume.

Geometric Construction

The geometry is constructed using the following Geant4 classes:

- `G4Box` – creates the rectangular wall.
- `G4Box` – defines the square hole for the beam pipe.
- `G4SubtractionSolid` – creates the wall by subtracting the hole.
- `G4LogicalVolume` – assigns BC-408 as the material.
- `G4PVPlacement` – positions the wall at Z = 7000 mm.

Sensitive Detector and Registration

FToF uses a custom sensitive detector:

| Parameter          | Value                   |
| ------------------ | ----------------------- |
| Sensitive detector | `FToFSD`                |
| Detector class     | `FToFSensitiveDetector` |
| Associated volume  | `fFToFLogical`          |

Unlike the FT, neither `G4MultiFunctionalDetector` nor `G4PSEnergyDeposit` is used directly in the geometry code here. Instead, a custom class, `FToFSensitiveDetector`, is used.

The specific quantities that are actually recorded—such as hit position, time, or energy deposition—depend on the implementation within `FToFSensitiveDetector.cc` and its corresponding header file.