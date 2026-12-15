//##########################################################
// The purpose of this code is to write simulation data from 
// PANDA/Geant4 simulations to CSV files, so that the data can subsequently 
// be loaded into, for example, Python for analysis and visualization.
//
// In other words, it is a help function for saving results from the simulation.
//##########################################################

#ifndef PANDA_CSV_WRITER_H
#define PANDA_CSV_WRITER_H

#include <fstream>
#include <mutex>
#include <string>
#include <vector>
#include <cstddef>

namespace PandaCsv
{
  std::string Num(double value);
  std::string Int(long long value);
  std::string Text(const std::string& value);

  std::string OutputRoot();
  std::string EnsureDirectory(const std::string& path);
}

class CsvWriter
{
public:
  CsvWriter() = default;
  ~CsvWriter();

  CsvWriter(const CsvWriter&) = delete;
  CsvWriter& operator=(const CsvWriter&) = delete;

  bool Open(const std::string& path,
            const std::vector<std::string>& header);

  bool WriteRow(const std::vector<std::string>& columns);

  void Flush();

  bool IsOpen() const { return fOut.is_open(); }
  std::size_t NumColumns() const { return fNumColumns; }

private:
  bool OpenPart();
  std::string MakePartPath(std::size_t part) const;

  static std::size_t MaxRowsPerFile();

  std::ofstream fOut;
  std::mutex fMutex;

  std::string fBasePath;
  std::vector<std::string> fHeader;

  std::size_t fNumColumns = 0;
  std::size_t fRowsInCurrentFile = 0;
  std::size_t fPartNumber = 0;
  std::size_t fMaxRows = 250000;
};

#endif