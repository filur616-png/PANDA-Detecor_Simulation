FRICH detector (Forward Ring Imaging Cherenkov detector)
This implementation, describes a FRICH detector (Forward Ring Imaging Cherenkov detector). It consists of three aerogel layers, two photon detectors, two mirrors, and two aluminum foils.

Here are the materials and dimensions taken directly from the Geant4 code.

Materials

| Component         | Material            | Density       |
| ----------------- | ------------------- | ------------- |
| Aerogel 1         | SiO₂                | 0.20 g/cm³    |
| Aerogel 2         | SiO₂                | 0.20 g/cm³    |
| Aerogel 3         | SiO₂                | 0.20 g/cm³    |
| Photon Detector 1 | Optical glass (SiO₂) | 2.20 g/cm³    |
| Photon Detector 2 | Optical glass (SiO₂) | 2.20 g/cm³    |
| Mirror 1          | Optical glass (SiO₂) | 2.20 g/cm³    |
| Mirror 2          | Optical glass (SiO₂) | 2.20 g/cm³    |
| Aluminum Foil 1   | Aluminum (Al)       | NIST material |
| Aluminum Foil 2   | Aluminum (Al)       | NIST material |

Note that the glass in the code is a simplified SiO₂ model, not a complete composition for optical glass.

Aerogel

There are three aerogel layers.

| Parameter      | Aerogel 1  | Aerogel 2  | Aerogel 3  |
| -------------- | ---------- | ---------- | ---------- |
| Length X       | 5600 mm    | 5600 mm    | 5600 mm    |
| Width Y        | 1400 mm    | 1400 mm    | 1400 mm    |
| Thickness Z    | 40 mm      | 40 mm      | 40 mm      |
| Position Z     | 5500 mm    | 5540 mm    | 5580 mm    |
| Refractive index | 1.050      | 1.047      | 1.047      |
| Density          | 0.20 g/cm³ | 0.20 g/cm³ | 0.20 g/cm³ |

Important: Each aerogel layer has a central hole:

- Hole width: 200 mm.
- Hole height: 200 mm.
- Hole thickness: 41 mm.

Total thickness for the three layers:

3 \times 40 = 120 mm

Photon Detectors

| Parameter   | Photon Detector 1 | Photon Detector 2 |
| ----------- | ----------------- | ----------------- |
| Length X    | 5600 mm           | 5600 mm           |
| Width Y     | 800 mm            | 800 mm            |
| Thickness Z | 110 mm            | 110 mm            |
| Position X  | 0 mm              | 0 mm              |
| Position Y  | +880 mm           | −880 mm           |
| Position Z  | 6000 mm           | 6000 mm           |
| Rotation X  | 110°              | 70°               |
| Material    | Optical glass     | Optical glass     |

Mirrors

Both mirrors are constructed using `G4Tubs`.

| Parameter          | Mirror 1     | Mirror 2     |
| ------------------ | ------------ | ------------ |
| Inner radius       | 800 mm       | 800 mm       |
| Outer radius       | 810 mm       | 810 mm       |
| Radial thickness   | 10 mm        | 10 mm        |
| Half-length        | 2800 mm      | 2800 mm      |
| Total length       | 5600 mm      | 5600 mm      |
| Start angle        | 270°         | 90°          |
| Angular extent     | 20°          | 40°          |
| Rotation Y         | +90°         | −90°         |
| Position Y         | +820 mm      | −820 mm      |
| Position Z         | 5750 mm      | 5750 mm      |
| Material           | Optical glass| Optical glass|

The reflectivity of the mirrors is defined as 90% in the energy range of 2–4 eV.

Aluminium Foils

| Parameter          | Foil 1    | Foil 2    |
| ------------------ | --------- | --------- |
| Inner radius       | 808 mm    | 808 mm    |
| Outer radius       | 809 mm    | 809 mm    |
| Thickness          | 1 mm      | 1 mm      |
| Half-length        | 2800 mm   | 2800 mm   |
| Total length       | 5600 mm   | 5600 mm   |
| Start angle        | 270°      | 90°       |
| Angular extent     | 19°       | 39°       |
| Material           | Aluminium | Aluminium |

The aluminium foils are positioned within the logical volume of their respective mirrors.

Optical properties

| Component    | Property         | Value     |
| ------------ | ---------------- | --------- |
| Aerogel 1    | Refractive index | 1.050     |
| Aerogel 2    | Refractive index | 1.047     |
| Aerogel 3    | Refractive index | 1.047     |
| Aerogel      | Absorption length| 1000 mm   |
| Aerogel      | Rayleigh length  | 40–65 mm  |
| Optical glass| Refractive index | 1.46–1.47 |
| Mirrors      | Reflectivity    | 90%      |

The efficiency of the photocathode surface is defined as being between 5% and 25%, depending on the photon energy.