// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef QUARTZ_CHERENKOV_OUTPUT_H
#define QUARTZ_CHERENKOV_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class QuartzCherenkovOutput : public DetectorOutput
{
public:
  static QuartzCherenkovOutput& Instance();

private:
  QuartzCherenkovOutput();
};

#endif
