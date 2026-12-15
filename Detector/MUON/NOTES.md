The Muon Detector
In this code, the Muon detector consists of three main components:

1. Muon Barrel – 13 cylindrical layers.
2. Muon Caps – 5 large end-walls with central rectangular openings.
3. Muon Walls – 16 flat walls located behind the end caps.

All these volumes use iron (Fe) as their material.


| Component        | Material | Geant4 Material |
| ---------------- | -------- | --------------- |
| Muon Barrel 1–13 | Iron     | `G4_Fe`         |
| Muon Cap 1–5     | Iron     | `G4_Fe`         |
| Muon Wall 1–16   | Iron     | `G4_Fe`         |

The material is retrieved from the Geant4 NIST material database:

```
G4Material* iron = nist->FindOrBuildMaterial("G4_Fe");
```

This means that all volumes in this code are modeled as iron. The comments regarding PbWO4, aluminum, silicon, and ArCO2 refer to other components of the PANDA experiment and are not used in this Muon geometry.

Muon Barrel – 13 cylindrical layers

The barrel consists of 13 concentric cylinders that cover the full 360° around the z-axis.

- Material: iron.
- Length along the z-axis: 4875 mm.
- Position: centered at (0, 0, 0).
- Angular coverage: 360°.

| Layer     | Inner radius (mm) | Outer radius (mm) | Thickness (mm) |
| --------- | --------------- | ---------------- | ------------- |
| Barrel 1  | 1490            | 1550             | 60            | | Barrel 2  | 1580            | 1610             | 30            |
| Barrel 3  | 1640            | 1670             | 30            |
| Barrel 4  | 1700            | 1730             | 30            |
| Barrel 5  | 1760            | 1790             | 30            |
| Barrel 6  | 1820            | 1850             | 30            |
| Barrel 7  | 1880            | 1910             | 30            |
| Barrel 8  | 1940            | 1970             | 30            |
| Barrel 9  | 2000            | 2030             | 30            |
| Barrel 10 | 2060            | 2090             | 30            |
| Barrel 11 | 2120            | 2150             | 30            |
| Barrel 12 | 2180            | 2210             | 30            |
| Barrel 13 | 2240            | 2300             | 60            |


Muon Caps – 5 end walls

Muon Caps consist of five rectangular iron walls, each with a rectangular hole in the center.

Wall dimensions

| Parameter  | Dimension |
| ---------- | --------- |
| Width X    | 4840 mm   |
| Height Y   | 4815 mm   |
| Thickness Z| 60 mm     |
| Material   | Iron      |

Opening dimensions

| Parameter  | Dimension |
| ---------- | --------- |
| Width X    | 1338 mm   |
| Height Y   | 640 mm    |
| Thickness Z| 61 mm     |

The opening extends through the entire wall. It is therefore 1338 × 640 mm, not 200 × 200 mm. 

Positioning along the z-axis:

| Wall  | Center position Z (mm) |
| ----- | ---------------------- |
| Cap 1 | 2485                   |
| Cap 2 | 2575                   |
| Cap 3 | 2665                   |
| Cap 4 | 2755                   |
| Cap 5 | 2845                   |

The distance between the centers of the walls is 90 mm.

Muon Walls – 16 walls

The Muon Walls consist of 16 rectangular iron plates.

Dimensions:

| Parameter  | Dimension |
| ---------- | --------- |
| Width X    | 3800 mm   |
| Height Y   | 2565 mm   |
| Thickness Z| 60 mm     |
| Material   | Iron      |

Positioning along the z-axis:

| Wall    | Center position Z (mm) |
| ------- | ---------------------- |
| Wall 1  | 8000                   |
| Wall 2  | 8065                   |
| Wall 3  | 8130                   |
| Wall 4  | 8195                   |
| Wall 5  | 8260                   |
| Wall 6  | 8325                   |
| Wall 7  | 8390                   |
| Wall 8  | 8455                   |
| Wall 9  | 8520                   |
| Wall 10 | 8585                   |
| Wall 11 | 8650                   |
| Wall 12 | 8715                   |
| Wall 13 | 8780                   |
| Wall 14 | 8845                   |
| Wall 15 | 8910                   |
| Wall 16 | 8975                   | The distance between the centers of the walls is 65 mm.