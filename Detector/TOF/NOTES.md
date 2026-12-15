TOF – Materials and Dimensions

In this implementation, the TOF (Time-of-Flight Detector) consists of four rings of scintillator bars, with each ring containing 16 bars. In total, there are 64 scintillator bars.

Materials

| Component                   | Material               | Geant4 Material              |
| --------------------------- | ---------------------- | ---------------------------- |
| All scintillator bars       | PVT (Polyvinyltoluene) | `G4_PLASTIC_SC_VINYLTOLUENE` |

PVT is a plastic scintillator used to detect charged particles via scintillation light.

No other materials are defined in this TOF geometry.

Dimensions of the Scintillator Bars

All 64 bars have the same dimensions.

| Parameter                       | Value  |
| ------------------------------- | ------ |
| Length                          | 450 mm |
| Width                           | 180 mm |
| Thickness (height)              | 5 mm   |
| Radial distance from center     | 850 mm |
| Number of bars per ring         | 16     |
| Number of rings                 | 4      |
| Total number of bars            | **64** |

The bars are created using `G4Box`. The dimensions passed to Geant4 are the half-dimensions (i.e., the full dimension divided by two).

Placement of the Rings

The four rings are located at different positions along the z-axis.

| Ring   | Detector Name | Number of Bars | z-position |
| ------ | ------------- | -------------- | ---------- |
| Ring 1 | tofS1D        | 16             | +225 mm    |
| Ring 2 | tofS11D       | 16             | +675 mm    |
| Ring 3 | tofS2D        | 16             | −675 mm    |
| Ring 4 | tofS22D       | 16           | −225 mm    |

Each ring has 16 bars distributed evenly around the z-axis:

\Delta\phi = \frac{360^\circ}{16}=22.5^\circ

All bars are at the same distance from the center: 850 mm.

Total extent of the detector

Since the bars are 450 mm long and positioned with their centers at the four z-coordinates, we obtain the following z-intervals:

| Ring   | z-interval        |
| ------ | ----------------- |
| Ring 1 | 0 to +450 mm      |
| Ring 2 | +450 to +900 mm   |
| Ring 3 | −900 to −450 mm   |
| Ring 4 | −450 to 0 mm      |

This means that the TOF geometry extends from:

z=−900 mm to z=+900 mm

Sensitive Detector

The code registers four separate `G4MultiFunctionalDetector` instances:

| Sensitive detector | Associated ring | Recorded quantity         |
| ------------------ | -------------- | ------------------------- |
| tofS1D             | Ring 1         | Energy deposition (`Edep`) |
| tofS11D            | Ring 2         | Energy deposition (`Edep`) |
| tofS2D             | Ring 3         | Energy deposition (`Edep`) |
| tofS22D            | Ring 4         | Energy deposition (`Edep`) |

Each ring has its own logical volume and its own sensitive detector.

