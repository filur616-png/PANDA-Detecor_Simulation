// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "AerogelRing/AerogelRingOutput.h"
#include "Common/PandaSD.h"

AerogelRingOutput& AerogelRingOutput::Instance()
{
  static AerogelRingOutput instance;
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
    "n_photons_det1", "n_photons_det2", "n_charged_hits",
    "photon_wavelength_mean_nm", "photon_t_mean_ns", "photon_t_rms_ns",
    "det1_x_mean_cm", "det1_y_mean_cm", "det1_r_mean_cm", "det1_r_rms_cm",
    "det2_x_mean_cm", "det2_y_mean_cm", "det2_r_mean_cm", "det2_r_rms_cm"
  };
  }
}

AerogelRingOutput::AerogelRingOutput()
  : DetectorOutput("AerogelRing", HitColumns(), EventColumns())
{
}
