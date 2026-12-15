// #######################################################################
// The PandaSD code serves as a common base for the sensitive detectors 
// of all detector components.
// 
// It tracks the path of each particle through a sensitive volume—recording the entry 
// and exit points as well as the accumulated energy deposition—and writes this data to a 
// file named <Name>_hits.csv.   
// At the end of each event, a summary is written to <Name>_events.csv.
// #######################################################################

#ifndef PANDA_SD_H
#define PANDA_SD_H

#include <cmath>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include "G4AffineTransform.hh"
#include "G4SystemOfUnits.hh"
#include "G4VSensitiveDetector.hh"

#include "Common/DetectorOutput.h"
#include "Common/HitSegment.h"

class G4LogicalVolume;
class G4Step;
class G4TouchableHistory;
class G4HCofThisEvent;
class G4VPhysicalVolume;

struct RunningStat
{
  double n = 0.0;
  double sum = 0.0;
  double sum2 = 0.0;

  void Add(double x) { n += 1.0; sum += x; sum2 += x * x; }
  bool Empty() const { return n <= 0.0; }

  double Mean() const
  {
    return Empty() ? std::numeric_limits<double>::quiet_NaN() : sum / n;
  }

  double Rms() const
  {
    if (Empty()) return std::numeric_limits<double>::quiet_NaN();
    const double var = sum2 / n - (sum / n) * (sum / n);
    return var > 0.0 ? std::sqrt(var) : 0.0;
  }
};

class PandaSD : public G4VSensitiveDetector
{
public:
  PandaSD(const G4String& sdName, DetectorOutput& output);
  ~PandaSD() override = default;


  void AddVolume(const G4LogicalVolume* logical,
                 const std::string& subDetector);

  void Initialize(G4HCofThisEvent* hce) override;
  G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
  void EndOfEvent(G4HCofThisEvent* hce) override;

  static std::vector<std::string> OpticalColumnNames();
  static void FillOpticalColumns(const HitSegment& s,
                                 std::vector<std::string>& cols);

  static std::string ParticleClass(const HitSegment& s);

  static G4int DigitsIn(const std::string& name);

  static G4double DedxKeVPerCm(const HitSegment& s);

  static G4double WavelengthNm(const HitSegment& s);

  static G4double BetaTof(const HitSegment& s);

protected:
  virtual G4bool Accept(const G4Step* step) { (void)step; return true; }

  virtual void BeginEvent() {}

  virtual void FillHitExtras(const HitSegment& s,
                             std::vector<std::string>& cols)
  {
    (void)s; (void)cols;
  }

  virtual void FillEventExtras(const std::vector<HitSegment>& hits,
                               std::vector<std::string>& cols)
  {
    (void)hits; (void)cols;
  }

  const std::string& LabelOf(const G4LogicalVolume* logical) const;
  G4int RunID() const { return fRunID; }
  G4int EventID() const { return fEventID; }

private:
  void OpenSegment(const G4Step* step);
  void UpdateSegment(const G4Step* step);
  void CloseSegment();

  DetectorOutput& fOutput;
  std::map<const G4LogicalVolume*, std::string> fLabels;
  std::string fEmptyLabel;

  std::vector<HitSegment> fHits;
  HitSegment fCurrent;
  G4bool fOpen = false;
  const G4VPhysicalVolume* fOpenVolume = nullptr;
  G4AffineTransform fOpenTransform;

  G4int fRunID = 0;
  G4int fEventID = -1;
};

#endif
