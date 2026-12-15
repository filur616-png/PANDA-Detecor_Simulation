// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef QUARTZ_CHERENKOV_SD_H
#define QUARTZ_CHERENKOV_SD_H


#include "Common/PandaSD.h"

class QuartzCherenkovSD : public PandaSD
{
public:
  explicit QuartzCherenkovSD(const G4String& sdName);

protected:
  G4bool Accept(const G4Step* step) override;
  void BeginEvent() override;
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;

private:
  G4int fPhotonsProducedInBar = 0;
};

#endif
