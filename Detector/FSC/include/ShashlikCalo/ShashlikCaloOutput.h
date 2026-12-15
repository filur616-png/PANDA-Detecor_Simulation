// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef SHASHLIK_CALO_OUTPUT_H
#define SHASHLIK_CALO_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class ShashlikCaloOutput : public DetectorOutput
{
public:
  static ShashlikCaloOutput& Instance();

private:
  ShashlikCaloOutput();
};

#endif
