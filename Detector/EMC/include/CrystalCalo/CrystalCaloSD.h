// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef CRYSTAL_CALO_SD_H
#define CRYSTAL_CALO_SD_H


#include "Common/PandaSD.h"

class CrystalCaloSD : public PandaSD
{
public:
  explicit CrystalCaloSD(const G4String& sdName);

protected:
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;

private:
  static G4bool IsElectromagnetic(const HitSegment& s);
};

#endif
