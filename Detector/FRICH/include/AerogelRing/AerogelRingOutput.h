// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef AEROGEL_RING_OUTPUT_H
#define AEROGEL_RING_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class AerogelRingOutput : public DetectorOutput
{
public:
  static AerogelRingOutput& Instance();

private:
  AerogelRingOutput();
};

#endif
