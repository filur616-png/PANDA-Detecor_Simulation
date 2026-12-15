// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef GEM_STATION_OUTPUT_H
#define GEM_STATION_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class GemStationOutput : public DetectorOutput
{
public:
  static GemStationOutput& Instance();
  static const std::vector<std::string>& StationNames();

private:
  GemStationOutput();
};

#endif
