// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef FORWARD_WALL_OUTPUT_H
#define FORWARD_WALL_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class ForwardWallOutput : public DetectorOutput
{
public:
  static ForwardWallOutput& Instance();

private:
  ForwardWallOutput();
};

#endif
