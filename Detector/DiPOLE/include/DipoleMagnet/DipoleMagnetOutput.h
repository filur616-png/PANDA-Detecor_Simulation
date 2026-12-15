// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef DIPOLE_MAGNET_OUTPUT_H
#define DIPOLE_MAGNET_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class DipoleMagnetOutput : public DetectorOutput
{
public:
  static DipoleMagnetOutput& Instance();

private:
  DipoleMagnetOutput();
};

#endif
