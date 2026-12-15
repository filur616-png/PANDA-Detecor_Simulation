// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef MUON_RANGE_OUTPUT_H
#define MUON_RANGE_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class MuonRangeOutput : public DetectorOutput
{
public:
  static MuonRangeOutput& Instance();

private:
  MuonRangeOutput();
};

#endif
