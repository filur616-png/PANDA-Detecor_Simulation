// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "GemStation/GemStationOutput.h"


GemStationOutput& GemStationOutput::Instance()
{
  static GemStationOutput instance;
  return instance;
}

const std::vector<std::string>& GemStationOutput::StationNames()
{
  static const std::vector<std::string> names = {
    "ggem1", "ggem2", "ggem3", "ggem4"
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
  for (const auto& name : GemStationOutput::StationNames())
  {
    cols.push_back("n_hits_" + name);
  }
  for (const auto& name : GemStationOutput::StationNames())
  {
    cols.push_back("edep_" + name + "_GeV");
  }
  cols.push_back("n_stations_hit");
  return cols;
  }
}

GemStationOutput::GemStationOutput()
  : DetectorOutput("GemStation", HitColumns(), EventColumns())
{
}
