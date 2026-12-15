// ##############################################################
// The purpose of this code is to specify which functions the detector needs to implement, 
// in addition to the common hit registration.
// ##############################################################

#ifndef SHASHLIK_CALO_SD_H
#define SHASHLIK_CALO_SD_H

#include "Common/PandaSD.h"

class ShashlikCaloSD : public PandaSD
{
public:
  explicit ShashlikCaloSD(const G4String& sdName);

protected:
  void FillHitExtras(const HitSegment& s,
                     std::vector<std::string>& cols) override;
  void FillEventExtras(const std::vector<HitSegment>& hits,
                       std::vector<std::string>& cols) override;

private:
  static constexpr G4int kCellsPerLayer = 4;
  static constexpr G4double kLeadThickness = 0.275 * mm;
  static constexpr G4double kScintThickness = 1.5 * mm;

  static G4int LayerOf(const HitSegment& s) { return s.copyNo / kCellsPerLayer; }
  static G4int CellOf(const HitSegment& s) { return s.copyNo % kCellsPerLayer; }
  static G4double DepthOf(const HitSegment& s);
};

#endif
