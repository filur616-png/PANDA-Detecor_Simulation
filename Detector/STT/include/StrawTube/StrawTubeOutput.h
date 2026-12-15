// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef STRAW_TUBE_OUTPUT_H
#define STRAW_TUBE_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class StrawTubeOutput : public DetectorOutput
{
public:
  static StrawTubeOutput& Instance();

private:
  StrawTubeOutput();
};

#endif
