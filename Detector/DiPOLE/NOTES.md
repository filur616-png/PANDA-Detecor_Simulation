Magnet – The PANDA Magnet

The magnet geometry consists of two magnet coils, two cylindrical steel components, and four large steel yokes. The structure is positioned around Z = 3800 mm and is modeled using copper, stainless steel, and a specially defined steel material, XC06.

| Material          | Chemical Designation | Usage                                    | Density                            |
| ----------------- | -------------------- | ---------------------------------------- | ---------------------------------- |
| Copper            | Cu                   | Magnet coils                             | Approximately 8.96 g/cm³           |
| Stainless steel   | Alloy                | Solidhole 1 and 2                        | Per Geant4 material definition     |
| XC06              | Steel alloy          | Yokes 1–4                                | 7.85 g/cm³                         |
| Galactic vacuum   | G4_Galactic          | Included but not used in this geometry   | –                                  |

XC06 is defined manually using the following elements:

| Element       | Proportion |
| ------------- | ---------- |
| Iron (Fe)     | 99.249%    |
| Carbon (C)    | 0.040%     |
| Manganese (Mn)| 0.330%     |
| Silicon (Si)  | 0.180%     |
| Nickel (Ni)   | 0.050%     |
| Chromium (Cr) | 0.080%     |
| Molybdenum (Mo)| 0.020%    |
| Copper (Cu)   | 0.040%     |
| Sulfur (S)    | 0.005%     |
| Phosphorus (P)| 0.006%     |

The proportions are mass fractions, as per the arguments for `AddElement()`.

There are two magnet coils: an upper coil and a lower coil. Both are modeled as torus-shaped volumes using `G4Torus`.

Upper magnet coil, Lower magnet coil

| Parameter          | Upper coil | Lower coil |
| ------------------ | ---------- | ---------- |
| Material           | Copper     | Copper     |
| Inner torus radius | 0 mm       | 0 mm       |
| Tube cross-section radius | 60 mm      | 60 mm      |
| Major torus radius | 820 mm     | 820 mm     |
| Center X           | 0 mm       | 0 mm       |
| Center Y           | +500 mm    | −500 mm    |
| Center Z           | 3800 mm    | 3800 mm    |
| Rotation about X   | 100°       | 80°        |

The torus geometry of the coils has a maximum radius of 880 mm from the torus's centerline.

Cylindrical steel parts – Solidhole 1 and 2

| Parameter        | Solidhole 1    | Solidhole 2    |
| ---------------- | -------------- | -------------- |
| Material         | Stainless steel| Stainless steel|
| Inner radius     | 0 mm           | 0 mm           |
| Outer radius     | 740 mm         | 740 mm         |
| Diameter         | 1480 mm        | 1480 mm        |
| Half-length      | 190 mm         | 190 mm         |
| Full length      | 380 mm         | 380 mm         |
| Center X         | 0 mm           | 0 mm           |
| Center Y         | +570 mm        | −570 mm        |
| Center Z         | 3800 mm        | 3800 mm        |
| Rotation about X | 90°            | 90°            | It is important to note that these parts are solid cylinders, not hollow tubes, as the inner radius is 0 mm.

Steel Yokes – Yoke 1–4

The four yokes are constructed from XC06 steel and are modeled as rectangular blocks.

| Yoke   | X-dimension (mm) | Y-dimension (mm) | Z-dimension (mm) | Center X (mm) | Center Y (mm) |
| ------ | ---------------- | ---------------- | ---------------- | ------------- | ------------- |
| Yoke 1 | 5300             | 1440             | 1480             | 0             | −1500         |
| Yoke 2 | 1700             | 1550             | 1480             | +1800         | 0             |
| Yoke 3 | 1700             | 1550             | 1480             | −1800         | 0             |
| Yoke 4 | 5300             | 1440             | 1480             | 0             | +1500         |

All yoke blocks share the same Z-position:

Z = 3800 mm

Four volumes are assigned sensitive detectors.

| Volume             | Sensitive detector | Recorded quantity |
| ------------------ | ------------------ | ----------------- |
| Upper magnet coil  | mag1               | Energy deposition |
| Lower magnet coil  | mag2               | Energy deposition |
| Solidhole 1        | mag3               | Energy deposition |
| Solidhole 2        | mag4               | Energy deposition |

Yokes 1–4 do not have any sensitive detectors assigned.