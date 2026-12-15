// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "CrystalCalo/CrystalCaloOutput.h"


CrystalCaloOutput& CrystalCaloOutput::Instance()
{
  static CrystalCaloOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"edep_em_GeV"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "edep_gemc_GeV", "edep_dEMCfw_GeV", "edep_dEMCbw_GeV", "edep_em_GeV",
    "n_hits_gemc", "n_hits_dEMCfw", "n_hits_dEMCbw",
    "centroid_x_cm", "centroid_y_cm", "centroid_z_cm",
    "centroid_theta_deg", "centroid_phi_deg", "t_edep_weighted_ns"
  };
  }
}

CrystalCaloOutput::CrystalCaloOutput()
  : DetectorOutput("CrystalCalo", HitColumns(), EventColumns())
{
}
