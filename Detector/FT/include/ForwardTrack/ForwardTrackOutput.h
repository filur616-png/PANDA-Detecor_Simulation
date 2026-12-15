// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef FORWARD_TRACK_OUTPUT_H
#define FORWARD_TRACK_OUTPUT_H

#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class ForwardTrackOutput : public DetectorOutput
{
public:
  static ForwardTrackOutput& Instance();
  static const std::vector<std::string>& StationNames();

private:
  ForwardTrackOutput();
};

#endif
