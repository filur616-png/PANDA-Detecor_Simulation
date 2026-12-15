// ############################################################
// The primary task of this code is to collect information from the 
// Geant4 simulation and save it into separate CSV files for each detector.
// 
// Unlike CsvWriter, which is a general-purpose CSV writer, 
// DetectorOutput is specifically designed to handle simulation data from the detectors.
// ############################################################

#include "Common/DetectorOutput.h"

#include "G4Exception.hh"
#include "G4SystemOfUnits.hh"

namespace
{
  std::vector<std::string> AddKeys(
    const std::vector<std::string>& columns)
  {
    std::vector<std::string> result = {
      "run_id", "event_id", "hit_id"
    };

    result.insert(result.end(), columns.begin(), columns.end());
    return result;
  }
}

// ============================================================
// 
// ============================================================

std::vector<std::string> DetectorOutput::CommonHitColumns()
{
  return {
    "run_id", "event_id", "hit_id",
    "track_id", "parent_id", "pdg", "charge",
    "sub_detector", "volume", "copy_no", "copy_parent",
    "x_in_cm", "y_in_cm", "z_in_cm",
    "x_out_cm", "y_out_cm", "z_out_cm",
    "px_GeV", "py_GeV", "pz_GeV", "ekin_GeV", "beta",
    "time_in_ns", "time_out_ns", "track_len_cm", "seg_len_cm",
    "edep_GeV"
  };
}

std::vector<std::string> DetectorOutput::CommonEventColumns()
{
  return {
    "run_id", "event_id", "n_hits", "n_tracks", "n_primary_tracks",
    "edep_total_GeV", "t_first_ns", "t_last_ns"
  };
}

// ============================================================
// 
// ============================================================

DetectorOutput::DetectorOutput(
  const std::string& detectorName,
  const std::vector<std::string>& hitExtraColumns,
  const std::vector<std::string>& eventExtraColumns)
  : fName(detectorName),
    fNumHitExtras(hitExtraColumns.size()),
    fNumEventExtras(eventExtraColumns.size())
{
  fDirectory = PandaCsv::EnsureDirectory(
    PandaCsv::OutputRoot() + "/" + detectorName);

  const std::string base = fDirectory + "/" + detectorName + "_";

  const std::vector<std::string> positionColumns = {
    "sub_detector", "volume", "copy_no", "copy_parent",
    "x_in_cm", "y_in_cm", "z_in_cm",
    "x_out_cm", "y_out_cm", "z_out_cm"
  };

  const std::vector<std::string> energyColumns = {
    "track_id", "parent_id", "pdg", "charge",
    "px_GeV", "py_GeV", "pz_GeV",
    "ekin_GeV", "beta", "track_len_cm",
    "seg_len_cm", "edep_GeV"
  };

  const std::vector<std::string> timeColumns = {
    "time_in_ns", "time_out_ns", "local_time_in_ns"
  };

  // Optiska extrakolumner kommer från respektive
  // detektors FillHitExtras().
  const std::vector<std::string> opticalColumns = {
    "track_id"
  };

  const std::vector<std::string> eventColumns = [&]()
  {
    std::vector<std::string> h = CommonEventColumns();
    h.insert(h.end(), eventExtraColumns.begin(),
             eventExtraColumns.end());
    return h;
  }();

  if (!fPosition.Open(
        base + "position.csv", AddKeys(positionColumns)) ||
      !fEnergy.Open(
        base + "energy.csv", AddKeys(energyColumns)) ||
      !fTime.Open(
        base + "time.csv", AddKeys(timeColumns)) ||
      !fOptical.Open(
        base + "optical.csv",
        [&]()
        {
          std::vector<std::string> h = AddKeys(opticalColumns);
          h.insert(h.end(), hitExtraColumns.begin(),
                   hitExtraColumns.end());
          return h;
        }()) ||
      !fEvents.Open(base + "events.csv", eventColumns))
  {
    G4Exception(
      "DetectorOutput::DetectorOutput",
      "OUT001",
      FatalException,
      ("Could not open CSV files in " + fDirectory).c_str());
  }
}

// ============================================================
// 
// ============================================================

void DetectorOutput::WriteHit(
  G4int runID,
  G4int eventID,
  const HitSegment& s,
  const std::vector<std::string>& extras)
{
  using namespace PandaCsv;

  if (extras.size() != fNumHitExtras)
  {
    G4Exception(
      "DetectorOutput::WriteHit",
      "OUT002",
      FatalException,
      (fName + ": number of extra hit columns does not match header.")
        .c_str());
    return;
  }

  const std::vector<std::string> keys = {
    Int(runID), Int(eventID), Int(s.hitID)
  };

  // ----------------------------------------------------------
  //
  // ----------------------------------------------------------

  std::vector<std::string> positionRow = keys;

  const std::vector<std::string> positionData = {
    Text(s.subDetector), Text(s.volume),
    Int(s.copyNo), Int(s.copyParent),
    Num(s.posIn.x() / cm),
    Num(s.posIn.y() / cm),
    Num(s.posIn.z() / cm),
    Num(s.posOut.x() / cm),
    Num(s.posOut.y() / cm),
    Num(s.posOut.z() / cm)
  };

  positionRow.insert(
    positionRow.end(), positionData.begin(), positionData.end());

  fPosition.WriteRow(positionRow);

  // ----------------------------------------------------------
  // 
  // ----------------------------------------------------------

  std::vector<std::string> energyRow = keys;

  const std::vector<std::string> energyData = {
    Int(s.trackID), Int(s.parentID), Int(s.pdg), Num(s.charge),
    Num(s.momIn.x() / GeV),
    Num(s.momIn.y() / GeV),
    Num(s.momIn.z() / GeV),
    Num(s.ekinIn / GeV),
    Num(s.beta),
    Num(s.trackLenIn / cm),
    Num(s.stepLength / cm),
    Num(s.edep / GeV)
  };

  energyRow.insert(
    energyRow.end(), energyData.begin(), energyData.end());

  fEnergy.WriteRow(energyRow);

  // ----------------------------------------------------------
  // 
  // ----------------------------------------------------------

  std::vector<std::string> timeRow = keys;

  const std::vector<std::string> timeData = {
    Num(s.timeIn / ns),
    Num(s.timeOut / ns),
    Num(s.localTimeIn / ns)
  };

  timeRow.insert(
    timeRow.end(), timeData.begin(), timeData.end());

  fTime.WriteRow(timeRow);

  // ----------------------------------------------------------
  // 
  // ----------------------------------------------------------

  if (s.isOptical)
  {
    std::vector<std::string> opticalRow = keys;

    opticalRow.push_back(Int(s.trackID));

    opticalRow.insert(
      opticalRow.end(), extras.begin(), extras.end());

    fOptical.WriteRow(opticalRow);
  }
}

// ============================================================
// 
// ============================================================

void DetectorOutput::WriteEvent(
  G4int runID,
  G4int eventID,
  const EventSummary& e,
  const std::vector<std::string>& extras)
{
  using namespace PandaCsv;

  if (extras.size() != fNumEventExtras)
  {
    G4Exception(
      "DetectorOutput::WriteEvent",
      "OUT003",
      FatalException,
      (fName + ": number of extra event columns does not match header.")
        .c_str());
    return;
  }

  std::vector<std::string> row = {
    Int(runID), Int(eventID), Int(e.nHits), Int(e.nTracks),
    Int(e.nPrimaryTracks), Num(e.edepTotal / GeV),
    Num(e.tFirst / ns), Num(e.tLast / ns)
  };

  row.insert(row.end(), extras.begin(), extras.end());

  fEvents.WriteRow(row);
}

// ============================================================
// 
// ============================================================

void DetectorOutput::Flush()
{
  fPosition.Flush();
  fEnergy.Flush();
  fTime.Flush();
  fOptical.Flush();
  fEvents.Flush();
}
