// #############################################################
// This code defines the `DetectorOutput` class, which is responsible for collecting 
// and organizing output from the PANDA detectors and writing the information to CSV files.
// 
// It acts as an intermediary layer between the Geant4 detector simulation and 
// the data analysis in Python.
// 
// It not only saves hits, but also organizes information regarding energy, 
// position, time, and optical signals separately.
// #############################################################

#ifndef PANDA_DETECTOR_OUTPUT_H
#define PANDA_DETECTOR_OUTPUT_H

#include <string>
#include <vector>

#include "Common/CsvWriter.h"
#include "Common/HitSegment.h"

struct EventSummary
{
  G4int nHits = 0;
  G4int nTracks = 0;
  G4int nPrimaryTracks = 0;
  G4double edepTotal = 0.0;
  G4double tFirst = 0.0;   // NaN if no hits
  G4double tLast = 0.0;
};

class DetectorOutput
{
public:
  DetectorOutput(const std::string& detectorName,
                 const std::vector<std::string>& hitExtraColumns,
                 const std::vector<std::string>& eventExtraColumns);

  virtual ~DetectorOutput() = default;

  void WriteHit(G4int runID,
                G4int eventID,
                const HitSegment& segment,
                const std::vector<std::string>& extras);

  void WriteEvent(G4int runID,
                  G4int eventID,
                  const EventSummary& summary,
                  const std::vector<std::string>& extras);

  void Flush();

  const std::string& Name() const { return fName; }
  const std::string& Directory() const { return fDirectory; }

  static std::vector<std::string> CommonHitColumns();
  static std::vector<std::string> CommonEventColumns();

private:
  std::string fName;
  std::string fDirectory;

  std::size_t fNumHitExtras = 0;
  std::size_t fNumEventExtras = 0;

  CsvWriter fPosition;
  CsvWriter fEnergy;
  CsvWriter fTime;
  CsvWriter fOptical;

  CsvWriter fEvents;
};

#endif
