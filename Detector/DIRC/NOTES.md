In the Geant4 code, DIRC detector consists of quartz (silica, SiO₂) and is composed of four geometric components:

1. DIRC disk
2. DIRC prism ring
3. Barrel prisms
4. Quartz bars

| Component     | Material      | Geometry                  |
| ------------- | ------------- | ------------------------- |
| DIRC Disk     | SiO₂ (quartz) | Cylinder                  |
| Prism Ring    | SiO₂ (quartz) | 32 trapezoidal prisms     |
| Barrel Prisms | SiO₂ (quartz) | 48 prisms                 |
| Quartz Bars   | SiO₂ (quartz) | 48 rectangular bars       |

Optical properties of quartz:

| Property                     | Value      |
| ---------------------------- | ---------- |
| Refractive index (RINDEX)    | 1.47       |
| Absorption length (ABSLENGTH)| 10 m       |
| Energy range                 | 1.9–4.1 eV |

Geometric dimensions

DIRC Disk

| Parameter   | Dimension |
| ----------- | --------- |
| Inner radius| 12 mm     |
| Outer radius| 1056 mm   |
| Thickness   | 20 mm     |
| Z-position  | 1940 mm   |
| Material    | Quartz    |

Note that Geant4 uses half the thickness in `G4Tubs`, i.e., 10 mm on each side.

DIRC Prism Ring

| Parameter       | Dimension |
| --------------- | --------- |
| Number of prisms| 32        |
| Length          | 140 mm    |
| Inner radius    | 1056 mm   |
| Outer radius    | 1156 mm   |
| Small height    | 10 mm     |
| Material        | Quartz    | Each prism covers an angle of:

\frac{360^\circ}{32}=11.25^\circ

Barrel Prisms

| Parameter             | Dimensions |
| --------------------- | ---------- |
| Number of prisms      | 48         |
| Length                | 300 mm     |
| Width                 | 53 mm      |
| Lower Y-position      | −8.5 mm    |
| Upper small Y-position| 8.5 mm     |
| Upper large Y-position| 241.5 mm   |
| Material              | Quartz     |

Quartz Bars

| Parameter           | Dimensions |
| ------------------- | ---------- |
| Number of bars      | 48         |
| Length              | 2400 mm    |
| Width               | 53 mm      |
| Height              | 17 mm      |
| Placement radius    | 950 mm     |
| Material            | Quartz     |

The bars are positioned around the center of the detector with an angular spacing of 7.5 degrees.