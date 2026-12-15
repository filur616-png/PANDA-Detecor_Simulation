EMC (Electromagnetic Calorimeter)

In the EMC (Electromagnetic Calorimeter) code, the detector consists of lead tungstate (PbWO₄). It is divided into three geometric sections: Barrel, Forward, and Backward.

Below are the dimensions and materials, taken directly from your Geant4 code.

Lead tungstate (PbWO₄)

A scintillation material used to detect electromagnetic particles—primarily electrons, positrons, and photons.

All three EMC sections use the same material:

| Component    | Material |
| ------------ | -------- |
| EMC Barrel   | PbWO₄    |
| EMC Forward  | PbWO₄    |
| EMC Backward | PbWO₄    |

EMC Barrel

| Parameter         | Dimension |
| ----------------- | --------- |
| Inner radius      | 460 mm    |
| Outer radius      | 750 mm    |
| Half-length (Z)   | 820 mm    |
| Total length      | 1640 mm   |
| Position X        | 0 mm      |
| Position Y        | 0 mm      |
| Position Z        | 0 mm      |
| Material          | PbWO₄     |

Radial thickness:

750 - 460 = 290 mm

EMC Forward

| Parameter            | Dimension |
| -------------------- | --------- |
| Inner radius         | 187 mm    |
| Outer radius         | 864 mm    |
| Half-thickness (Z)   | 100 mm    |
| Total thickness      | 200 mm    |
| Position X           | 0 mm      |
| Position Y           | 0 mm      |
| Position Z           | 2100 mm   |
| Material             | PbWO₄     | Radial extent:

864–187 = 677 mm

EMC Backward

| Parameter            | Dimension |
| -------------------- | --------- |
| Inner radius         | 310 mm    |
| Outer radius         | 750 mm    |
| Half-thickness (Z)   | 110.1 mm  |
| Total thickness      | 220.2 mm  |
| Position X           | 0 mm      |
| Position Y           | 0 mm      |
| Position Z           | −1000 mm  |
| Material             | PbWO₄     |

Radial extent

750–310 = 440 mm