// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "StrawTube/StrawTubeOutput.h"


StrawTubeOutput& StrawTubeOutput::Instance()
{
  static StrawTubeOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"layer_no", "drift_radius_mm", "dedx_keV_per_cm"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "n_tubes_hit", "n_layers_hit", "drift_radius_mean_mm",
    "dedx_trunc_mean_keV_per_cm"
  };
  }
}

StrawTubeOutput::StrawTubeOutput()
  : DetectorOutput("StrawTube", HitColumns(), EventColumns())
{
}
