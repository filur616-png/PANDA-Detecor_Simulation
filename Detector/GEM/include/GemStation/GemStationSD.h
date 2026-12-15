// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef GEM_STATION_SD_H
#define GEM_STATION_SD_H


#include "Common/PandaSD.h"

class GemStationSD : public PandaSD
{
public:
  explicit GemStationSD(const G4String& sdName);

protected:
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;
};

#endif
