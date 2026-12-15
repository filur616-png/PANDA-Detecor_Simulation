// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef BARREL_TOF_OUTPUT_H
#define BARREL_TOF_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class BarrelTofOutput : public DetectorOutput
{
public:
  static BarrelTofOutput& Instance();
  static const std::vector<std::string>& RingNames();

private:
  BarrelTofOutput();
};

#endif
