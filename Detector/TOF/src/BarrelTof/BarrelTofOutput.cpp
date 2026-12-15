// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "BarrelTof/BarrelTofOutput.h"


BarrelTofOutput& BarrelTofOutput::Instance()
{
  static BarrelTofOutput instance;
  return instance;
}

const std::vector<std::string>& BarrelTofOutput::RingNames()
{
  static const std::vector<std::string> names = {
    "tofS1D", "tofS11D", "tofS2D", "tofS22D"
  };
  return names;
}

namespace
{
  // Detektorspecifika kolumner i träff-filen (efter de gemensamma)
  std::vector<std::string> HitColumns()
  {
    return {"ring_no", "beta_tof"};
  }

  // Detektorspecifika kolumner i event-filen (efter de gemensamma)
  std::vector<std::string> EventColumns()
  {
  return {
    "n_bars_hit", "n_rings_hit", "first_bar_no", "first_ring_no",
    "first_x_cm", "first_y_cm", "first_z_cm", "first_pdg"
  };
  }
}

BarrelTofOutput::BarrelTofOutput()
  : DetectorOutput("BarrelTof", HitColumns(), EventColumns())
{
}
