// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "DipoleMagnet/DipoleMagnetOutput.h"


DipoleMagnetOutput& DipoleMagnetOutput::Instance()
{
  static DipoleMagnetOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"particle_class"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "edep_mag1_GeV", "edep_mag2_GeV", "edep_mag3_GeV", "edep_mag4_GeV",
    "n_gamma", "n_electron", "n_muon", "n_neutron",
    "n_charged_hadron", "n_other_neutral"
  };
  }
}

DipoleMagnetOutput::DipoleMagnetOutput()
  : DetectorOutput("DipoleMagnet", HitColumns(), EventColumns())
{
}
