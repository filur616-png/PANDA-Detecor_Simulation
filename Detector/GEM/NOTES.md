GEM – Gas Electron Multiplier

The GEM geometry consists of four cylindrical GEM stations. Each station contains four thin copper layers, two Kapton layers, and a gas volume of ArCO₂.

The stations are positioned along the Z-axis and have varying outer radii, depending on their location.


| Material        | Chemical formula | Usage            |
| --------------- | ---------------- | ---------------- |
| Copper          | Cu               | Electrode layers |
| Kapton          | Polyimide        | Insulating layers|
| Argon–carbon dioxide | ArCO₂       | Gas volume       |

The materials are sourced from the PANDA material management system:

- `G4_Cu` – copper.
- `G4_KAPTON` – Kapton.
- `ArCO2` – argon–carbon dioxide.

The exact mixing ratio and density for the ArCO₂ are not specified in this code.

Station dimensions and positioning

All stations are cylindrical and share the same inner radius, but have different outer radii.

| Station | Inner radius (mm) | Outer radius (mm) | Outer diameter (mm) | Gas center Z (mm) |
| ------- | ----------------- | ----------------- | ------------------- | ----------------- |
| GEM1    | 10.26             | 450               | 900                 | 810               |
| GEM2    | 10.26             | 450               | 900                 | 1170              |
| GEM3    | 10.26             | 560               | 1120                | 1530              |
| GEM4    | 10.26             | 740               | 1480                | 1890              |

The cylindrical geometry is created using `G4Tubs`, where all layers within a given station share the same inner and outer radii. Layer structure and thicknesses

Each station consists of the following seven layers along the Z-axis:

1. Copper (Cu1)
2. Kapton (Ka1)
3. Copper (Cu2)
4. ArCO₂ (gas volume)
5. Copper (Cu3)
6. Kapton (Ka2)
7. Copper (Cu4)

Geant4 uses the half-thickness (`halfThickness`) in the construction. The actual thicknesses are therefore:

| Layer      | Material | Half-thickness (mm) | Full thickness (mm) |
| ---------- | -------- | ------------------- | ------------------- |
| Cu1        | Copper   | 0.002               | 0.004               |
| Ka1        | Kapton   | 0.05                | 0.10                |
| Cu2        | Copper   | 0.002               | 0.004               |
| Gas        | ArCO₂    | 0.998               | 1.996               |
| Cu3        | Copper   | 0.002               | 0.004               |
| Ka2        | Kapton   | 0.05                | 0.10                |
| Cu4        | Copper   | 0.002               | 0.004               |
| Total      | | | 2.212               |

Total thickness per station: 2.212 mm

Layer positions along the Z-axis

The table shows the center positions for each layer.

| Layer | GEM1 (mm) | GEM2 (mm) | GEM3 (mm) | GEM4 (mm) |
| ----- | --------- | --------- | --------- | --------- |
| Cu1   | 808.1     | 1168.1    | 1528.1    | 1887.1    |
| Ka1   | 808.5     | 1168.5    | 1528.5    | 1887.5    |
| Cu2   | 809.0     | 1169.0    | 1529.0    | 1888.0    |
| Gas   | 810.0     | 1170.0    | 1530.0    | 1890.0    |
| Cu3   | 811.0     | 1171.0    | 1531.0    | 1891.0    |
| Ka2   | 811.5     | 1171.5    | 1531.5    | 1891.5    |
| Cu4   | 811.9     | 1171.9    | 1531.9    | 1891.9    |

Sensitive detectors

Only the ArCO₂ gas volumes are associated with sensitive detectors.

| Station | Sensitive detector | Recorded quantity |
| ------- | ------------------ | ------------------- |
| GEM1    | ggem1              | Energy deposition   |
| GEM2    | ggem2              | Energy deposition   |
| GEM3    | ggem3              | Energy deposition   |
| GEM4    | ggem4              | Energy deposition   |

Recording is performed using `G4MultiFunctionalDetector` and `G4PSEnergyDeposit`.

This means that energy deposition is recorded separately within the gas volume for each GEM station. The copper and Kapton layers are not associated with these sensitive detectors.