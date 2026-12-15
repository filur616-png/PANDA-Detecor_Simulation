FSC (Forward Sampling Calorimeter)
This implementation, describes the FSC (Forward Sampling Calorimeter) in the PANDA detector. 
It is composed of alternating layers of lead (Pb) and plastic scintillator (BC408).

Below are the materials and geometric dimensions taken directly from your code.


Materials

Lead (Pb)

- Geant4 material: `G4_Pb`
- Density: approximately 11.34 g/cm³
- Function: Absorbs particles.

BC408 plastic scintillator

- Chemical composition: 90% carbon and 10% hydrogen.
- Density: 1.032 g/cm³.
- Function: Produces scintillation light when charged particles pass through.

Vacuum

- Geant4 material: `G4_Galactic`
- Used as the surrounding material for the modules.

Geometric Dimensions

FSC Modules

| Parameter            | Dimension |
| -------------------- | --------- |
| Number of modules in X | 27        |
| Number of modules in Y | 14        |
| Total possible number | 378       |
| Module size X        | 110 mm    |
| Module size Y        | 110 mm    |
| Beam hole X          | 284 mm    |
| Beam hole Y          | 284 mm    |
| Z-position           | 7500 mm   |

Modules that overlap with the beam hole are not placed.

Layer Structure

Each module contains 380 layers.

| Parameter                      | Dimension |
| ------------------------------ | --------- |
| Number of layers               | 380       |
| Lead thickness per layer       | 0.275 mm  |
| Scintillator thickness per layer | 1.5 mm    |
| Total layer thickness          | 1,775 mm |

Total detector depth:

D=380(0.275+1.5)

D=674.5 mm

Lead plates

| Parameter  | Dimensions |
| ---------- | ---------- |
| Width X    | 110 mm     |
| Height Y   | 110 mm     |
| Thickness Z| 0.275 mm   |
| Material   | Pb         |

Scintillator cells

Each layer contains four scintillator cells.

| Parameter              | Dimensions |
| ---------------------- | ---------- |
| Number of cells per layer | 4       |
| Width X                | 55 mm      |
| Height Y               | 55 mm      |
| Thickness Z            | 1.5 mm     |
| Material               | BC408      |

The cells are arranged in a 2 × 2 pattern:

- Cell 1: top left.
- Cell 2: top right.
- Cell 3: bottom left.
- Cell 4: bottom right.

FSC – technical specifications

674.5 mm

Total detector depth

380

Layers per module

4

Scintillator cells per layer

55 mm

Cell size X × Y

| Component    | Material | Thickness     |
| ------------ | -------- | ------------- |
| Absorber     | Lead (Pb)| 0.275 mm      |
| Scintillator | BC408    | 1.5 mm        |
| Module       | Vacuum   | 674.5 mm depth|