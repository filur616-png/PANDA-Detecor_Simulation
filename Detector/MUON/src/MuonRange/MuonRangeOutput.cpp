// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "MuonRange/MuonRangeOutput.h"


MuonRangeOutput& MuonRangeOutput::Instance()
{
  static MuonRangeOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"layer_no", "is_muon"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "n_hits_barrel", "n_hits_cap", "n_hits_wall",
    "edep_barrel_GeV", "edep_cap_GeV", "edep_wall_GeV",
    "n_layers_hit_barrel", "n_layers_hit_cap", "n_layers_hit_wall",
    "deepest_layer_barrel", "deepest_layer_cap", "deepest_layer_wall",
    "deepest_layer_primary_barrel", "deepest_layer_primary_cap",
    "deepest_layer_primary_wall",
    "n_muon_tracks"
  };
  }
}

MuonRangeOutput::MuonRangeOutput()
  : DetectorOutput("MuonRange", HitColumns(), EventColumns())
{
}
