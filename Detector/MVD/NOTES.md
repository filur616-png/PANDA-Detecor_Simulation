MVD (Micro Vertex Detector)

Materials and dimensions

In this code, the MVD (Micro Vertex Detector) consists of two main components:

1. Barrel: silicon sensors arranged cylindrically around the beam pipe.
2. Disks: thin, circular silicon sensors positioned perpendicular to the z-axis.

Materials

| Component                   | Material | Geant4 Material |
| --------------------------- | -------- | --------------- |
| All barrel sensors          | Silicon  | `G4_Si`         |
| All pixel and strip disks   | Silicon  | `G4_Si`         |

Thus, all sensors use the same material. No other materials are defined in this geometry.

Barrel – cylindrical sensors

The sensors are rectangular `G4Box` volumes positioned around the center of the cylinder. They are rotated to follow the cylindrical shape.

Important: In this function, `width`, `height`, and `segmentLength` represent the full dimensions, even though Geant4 receives the half-dimensions for the `G4Box`.

| Barrel Component | Number of Rings | Sensors per Ring | Sensor Dimensions (W × H × L) | Radius | Segment z-positions |
| ---------------- | --------------- | ---------------- | ----------------------------- | ------ | ------------------- |
| Barrel 1A        | 2               | 7                | 5 × 0.95 × 12.5 mm            | 21.8 mm | −21.25; −8.75 mm    |
| Barrel 1B        | 4               | 7                | 5 × 0.78 × 12.4 mm            | 27.8 mm | −48.6; −36.2; −23.8; −11.4 mm |
| Barrel 2A        | 4               | 14               | 5 × 0.55 × 34.4 mm                  | 45.3 mm  | −75.5; −39.1; −4.7; 30.5 mm         |
| Barrel 2B  | 4            | 14                | 5 × 0.52 × 34.4 mm                  | 55.8 mm  | −75.5; −40.1; −4.9; 29.5 mm         |
| Barrel 3   | 4            | 20                | 10 × 7.14 × 68.4 mm                 | 89.72 mm | −96.6; −28.2; 40.2; 108.6 mm        |
| Barrel 4   | 4            | 26                | 10 × 6.04 × 77.05 mm                | 123.2 mm | −145.770; −68.720; 8.330; 85.380 mm |

Clarification: The segment length is calculated based on the code:

- Barrel 1A: (25/2 = 12.5) mm.
- Barrel 1B, 2A, 2B, 3, and 4: the respective total length divided by 4.

Total number of barrel sensors:

2(7)+4(7)+4(14)+4(14)+4(20)+4(26) = 398

Disks – pixel and strip sensors

The disks are created using `G4Tubs`, i.e., cylindrical ring-shaped disks. They have a full rotational angle of 360°.

The table shows the actual radial limits and the thickness along the z-axis.

| Disks      | Type  | Quantity | Inner radius | Outer radius | Thickness |
| ---------- | ----- | ----- | ---------- | ----------- | -------- |
| MVDd1–d4 | Pixel | 4 | 11.70 mm | 36.56mm | 0.2 mm |
| MVDd5–d10 | Pixel | 6 | 11.70 mm | 73.96mm | 0.2 mm |
| MVDd11–d12 | Strip | 2 | 74.33mm | 131.15 mm | 0.3 mm |
| MVDd13–d14 | Pixel | 2 | 11.70 mm | 73.96mm | 0.2 mm |
| MVDd15–d16 | Strip | 2 | 74.33mm | 131.15 mm | 0.3 mm |

The z-positions of the disks:

| Disk | z position (mm) |
| ------ | --------------- |
| MVDd1 | 19.7–19.9 |
| MVDd2 | 24.1–24.3 |
| MVDd3 | 39.7–39.9 |
| MVDd4 | 44.1–44.3 |
| MVDd5 | 69.7–69.9 |
| MVDd6 | 74.1–74.3 |
| MVDd7 | 99.7–99.9 |
| MVDd8 | 104.1–104.3 |
| MVDd9 | 147.7–147.9 |
| MVDd10 | 152.1–152.3 |
| MVDd11 | 160.0–160.3 |
| MVDd12 | 165.0–165.3 |
| MVDd13 | 217.7–217.9     |
| MVDd14 | 222.1–222.3     |
| MVDd15 | 204.7–205.0     |
| MVDd16 | 209.7–210.0     |

Here, the z-intervals are specified directly from `zMin` and `zMax` in the code.