// ###########################################################################
// This code declares the class DipoleMagnetOutput, which is responsible for configuring how 
// hit data and event data from the dipole magnet are saved to CSV files.
// ###########################################################################

#ifndef VERTEX_PIXEL_OUTPUT_H
#define VERTEX_PIXEL_OUTPUT_H


#include <string>
#include <vector>

#include "Common/DetectorOutput.h"

class VertexPixelOutput : public DetectorOutput
{
public:
  static VertexPixelOutput& Instance();

private:
  VertexPixelOutput();
};

#endif
