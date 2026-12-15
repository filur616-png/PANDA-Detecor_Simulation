// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "QuartzCherenkov/QuartzCherenkovOutput.h"
#include "Common/PandaSD.h"

QuartzCherenkovOutput& QuartzCherenkovOutput::Instance()
{
  static QuartzCherenkovOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return PandaSD::OpticalColumnNames();
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "n_photons_produced_bar", "n_charged_hits_bar", "n_bars_hit",
    "n_photons_prism", "n_photons_prism_ring", "n_photons_disk",
    "n_photons_readout_total",
    "photon_t_mean_ns", "photon_t_rms_ns", "photon_wavelength_mean_nm"
  };
  }
}

QuartzCherenkovOutput::QuartzCherenkovOutput()
  : DetectorOutput("QuartzCherenkov", HitColumns(), EventColumns())
{
}
