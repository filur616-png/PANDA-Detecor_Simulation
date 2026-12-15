// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "ShashlikCalo/ShashlikCaloOutput.h"


ShashlikCaloOutput& ShashlikCaloOutput::Instance()
{
  static ShashlikCaloOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"layer_no", "cell_no", "depth_cm"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "n_modules_hit", "n_cells_hit", "e_max_module_GeV", "max_module_id",
    "e_max_module_fraction", "shower_depth_cm",
    "centroid_x_cm", "centroid_y_cm", "shower_rms_xy_cm"
  };
  }
}

ShashlikCaloOutput::ShashlikCaloOutput()
  : DetectorOutput("ShashlikCalo", HitColumns(), EventColumns())
{
}
