// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef STRAW_TUBE_SD_H
#define STRAW_TUBE_SD_H


#include "Common/PandaSD.h"

class StrawTubeSD : public PandaSD
{
public:
  explicit StrawTubeSD(const G4String& sdName);

protected:
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;

private:
  static G4double DriftRadius(const HitSegment& s);
};

#endif
