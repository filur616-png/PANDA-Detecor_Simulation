// ###########################################################################
// This code handles what information is saved to the CSV files for the detector. 
// It functions as a detector-specific configuration layered on top of the common 
// class DetectorOutput.
// 
// It determines which additional columns are included in the output files.
// ###########################################################################

#include "VertexPixel/VertexPixelOutput.h"


VertexPixelOutput& VertexPixelOutput::Instance()
{
  static VertexPixelOutput instance;
  return instance;
}

namespace
{
  std::vector<std::string> HitColumns()
  {
    return {"layer_name"};
  }

  std::vector<std::string> EventColumns()
  {
  return {
    "n_hits_barrel", "n_hits_disk", "edep_barrel_GeV", "edep_disk_GeV",
    "n_sensors_hit", "n_layers_hit"
  };
  }
}

VertexPixelOutput::VertexPixelOutput()
  : DetectorOutput("VertexPixel", HitColumns(), EventColumns())
{
}
