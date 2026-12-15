// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef AEROGEL_RING_SD_H
#define AEROGEL_RING_SD_H


#include "Common/PandaSD.h"

class AerogelRingSD : public PandaSD
{
public:
  explicit AerogelRingSD(const G4String& sdName);

protected:
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;
};

#endif
