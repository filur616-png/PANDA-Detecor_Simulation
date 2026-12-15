// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef CRYSTAL_CALO_OUTPUT_H
#define CRYSTAL_CALO_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class CrystalCaloOutput : public DetectorOutput
{
public:
  static CrystalCaloOutput& Instance();

private:
  CrystalCaloOutput();
};

#endif
