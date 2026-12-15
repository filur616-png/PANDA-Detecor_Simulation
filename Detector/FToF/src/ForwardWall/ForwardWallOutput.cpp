// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "ForwardWall/ForwardWallOutput.h"


ForwardWallOutput& ForwardWallOutput::Instance()
{
  static ForwardWallOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"beta_tof"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "first_x_cm", "first_y_cm", "first_z_cm", "first_pdg"
  };
  }
}

ForwardWallOutput::ForwardWallOutput()
  : DetectorOutput("ForwardWall", HitColumns(), EventColumns())
{
}
