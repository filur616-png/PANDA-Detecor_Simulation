// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "ForwardTrack/ForwardTrackOutput.h"


ForwardTrackOutput& ForwardTrackOutput::Instance()
{
  static ForwardTrackOutput instance;
  return instance;
}

const std::vector<std::string>& ForwardTrackOutput::StationNames()
{
  static const std::vector<std::string> names = {
    "ft1d", "ft2d", "ft3d", "ft3ad", "ft3bd", "ft4d", "ft5d", "ft6d"
  };
  return names;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"station_no", "dedx_keV_per_cm"};
  }

  std::vector<std::string> EventColumns()
  {

  std::vector<std::string> cols;
  for (const auto& name : ForwardTrackOutput::StationNames())
  {
    cols.push_back("n_hits_" + name);
  }
  cols.push_back("n_stations_hit");
  return cols;
  }
}

ForwardTrackOutput::ForwardTrackOutput()
  : DetectorOutput("ForwardTrack", HitColumns(), EventColumns())
{
}
