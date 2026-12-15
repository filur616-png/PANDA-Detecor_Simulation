STT – materials and dimensions
In this implementation, the STT (Straw Tube Tracker) consists of 21 concentric layers of gas-filled tubes, positioned between an inner and an outer aluminum shell.

| Component             | Material                         | Geant4 material |
| --------------------- | -------------------------------- | --------------- |
| Inner shell (STT0)    | Aluminum                         | `G4_Al`         |
| Gas tubes (STT1–STT21) | Argon–carbon dioxide mixture (ArCO₂) | `ArCO2`         |
| Outer shell (STT22)   | Aluminum                         | `G4_Al`         |

Note that the material `ArCO2` is retrieved from the Geant4 material database. The mixing ratio of argon to CO₂ is not specified in this code.

Common dimensions

| Parameter                       | Value             |
| ------------------------------- | ----------------- |
| Total length along the z-axis   | 1232 mm           |
| Half-length (Geant4)            | 616 mm            |
| Center position along the z-axis | −15 mm            |
| Z-range                         | −631 to +601 mm   |
| Inner aluminum shell thickness  | 1 mm              |
| Outer aluminum shell thickness  | 1 mm              |

Inner and outer aluminum shells

Both shells are cylindrical tubes created using `G4Tubs`.

| Component          | Inner radius | Outer radius | Thickness | Length  |
| ------------------ | ------------ | ------------ | --------- | ------- |
| STT0 – inner shell | 150 mm       | 151 mm       | 1 mm      | 1232 mm |
| STT22 – outer shell | 419 mm       | 420 mm       | 1 mm      | 1232 mm |

Gas-filled tubes – STT1 to STT21

There are 21 concentric layers. Each layer is at a specific distance from the center and contains a specific number of gas tubes.

- Layers 1–20 have a tube radius of 5 mm.
- Layer 21 has a tube radius of 4 mm.
- All gas tubes have a length of 1232 mm.
- The tubes are evenly distributed around each respective layer.

| Layer | Radius (mm) | Number of tubes | Tube radius | Tube diameter |
| ----- | ---------- | ----------- | -------- | ----------- |
| STT1  | 156        | 98          | 5 mm     | 10 mm       |
| STT2  | 169        | 106         | 5 mm     | 10 mm       |
| STT3  | 182        | 114         | 5 mm     | 10 mm       |
| STT4  | 195        | 122         | 5 mm     | 10 mm       |
| STT5  | 208        | 130         | 5 mm     | 10 mm       |
| STT6  | 221        | 138         | 5 mm     | 10 mm       |
| STT7  | 234        | 147         | 5 mm     | 10 mm       |
| STT8  | 247        | 155         | 5 mm     | 10 mm       |
| STT9  | 260        | 163         | 5 mm     | 10 mm       |
| STT10 | 273        | 171         | 5 mm     | 10 mm       |
| STT11 | 286        | 179         | 5 mm     | 10 mm       |
| STT12 | 299        | 187         | 5 mm     | 10 mm       |
| STT13 | 312        | 196         | 5 mm     | 10 mm       |
| STT14 | 324 | 203 | 5 mm | 10 mm |
| STT15 | 337 | 211 | 5 mm | 10 mm |
| STT16 | 350 | 219 | 5 mm | 10 mm |
| STT17 | 363 | 228 | 5 mm | 10 mm |
| STT18 | 377 | 236 | 5 mm | 10 mm |
| STT19 | 390 | 245 | 5 mm | 10 mm |
| STT20 | 404 | 253 | 5 mm | 10 mm |
| STT21 | 414 | 260 | 4 mm | 8mm |

Total number of gas tubes:

98+106+...+253+260=3761