// ##############################################################
// This code functions as a CSV writer for the Geant4 simulation. Its purpose is to 
// receive data from the simulation and save it into CSV files, which can subsequently 
// be analyzed and plotted using, for example, Python.
// 
// It primarily performs four functions:
// 1. Formats numerical values ​​and text to be compatible with the CSV format.
// 2. Creates and manages output directories.
// 3. Writes simulation data to CSV files.
// 4. Automatically splits large CSV files into smaller files.
// ##############################################################


#include "Common/CsvWriter.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <sstream>
#include <iomanip>
#include <limits>

// ============================================================
//
// ============================================================

namespace PandaCsv
{
  std::string Num(double value)
  {
    if (!std::isfinite(value))
    {
      return "";
    }

    char buffer[48];
    std::snprintf(buffer, sizeof(buffer), "%.8g", value);
    return buffer;
  }

  std::string Int(long long value)
  {
    return std::to_string(value);
  }

  std::string Text(const std::string& value)
  {
    if (value.find_first_of(",\"\n\r") == std::string::npos)
    {
      return value;
    }

    std::string quoted = "\"";

    for (char c : value)
    {
      if (c == '"')
      {
        quoted += '"';
      }

      quoted += c;
    }

    quoted += '"';
    return quoted;
  }

  std::string OutputRoot()
  {
    const char* env = std::getenv("PANDA_OUTPUT_DIR");

    return (env != nullptr && env[0] != '\0')
      ? std::string(env)
      : std::string("PANDA_output");
  }

  std::string EnsureDirectory(const std::string& path)
  {
    std::error_code ec;
    std::filesystem::create_directories(path, ec);
    return path;
  }
}

// ============================================================
// 
// ============================================================

std::size_t CsvWriter::MaxRowsPerFile()
{
  constexpr std::size_t defaultRows = 250000;

  const char* env = std::getenv("PANDA_CSV_MAX_ROWS");

  if (env == nullptr || env[0] == '\0')
  {
    return defaultRows;
  }

  char* end = nullptr;
  const unsigned long long value = std::strtoull(env, &end, 10);

  if (end == env || *end != '\0' || value == 0 ||
      value > std::numeric_limits<std::size_t>::max())
  {
    return defaultRows;
  }

  return static_cast<std::size_t>(value);
}

std::string CsvWriter::MakePartPath(std::size_t part) const
{
  const std::filesystem::path base(fBasePath);

  std::ostringstream suffix;
  suffix << '_'
         << std::setw(3)
         << std::setfill('0')
         << part;

  const std::string filename =
    base.stem().string() +
    suffix.str() +
    base.extension().string();

  return (base.parent_path() / filename).string();
}

// ============================================================
//
// ============================================================

bool CsvWriter::OpenPart()
{
  if (fOut.is_open())
  {
    fOut.flush();
    fOut.close();
  }

  ++fPartNumber;
  fRowsInCurrentFile = 0;

  const std::string path = MakePartPath(fPartNumber);

  fOut.clear();
  fOut.open(path, std::ios::out | std::ios::trunc);

  if (!fOut.is_open())
  {
    return false;
  }

  std::string line;

  for (std::size_t i = 0; i < fHeader.size(); ++i)
  {
    if (i > 0)
    {
      line += ',';
    }

    line += PandaCsv::Text(fHeader[i]);
  }

  line += '\n';

  fOut.write(line.data(),
             static_cast<std::streamsize>(line.size()));

  fOut.flush();

  return fOut.good();
}

// ============================================================
//
// ============================================================

CsvWriter::~CsvWriter()
{
  std::lock_guard<std::mutex> lock(fMutex);

  if (fOut.is_open())
  {
    fOut.flush();
    fOut.close();
  }
}

bool CsvWriter::Open(
  const std::string& path,
  const std::vector<std::string>& header)
{
  std::lock_guard<std::mutex> lock(fMutex);

  if (fOut.is_open())
  {
    fOut.close();
  }

  fBasePath = path;
  fHeader = header;
  fNumColumns = header.size();

  fRowsInCurrentFile = 0;
  fPartNumber = 0;
  fMaxRows = MaxRowsPerFile();

  return OpenPart();
}

bool CsvWriter::WriteRow(
  const std::vector<std::string>& columns)
{
  std::lock_guard<std::mutex> lock(fMutex);

  if (!fOut.is_open() || columns.size() != fNumColumns)
  {
    return false;
  }

  if (fRowsInCurrentFile >= fMaxRows)
  {
    if (!OpenPart())
    {
      return false;
    }
  }

  std::string line;

  for (std::size_t i = 0; i < columns.size(); ++i)
  {
    if (i > 0)
    {
      line += ',';
    }

    line += columns[i];
  }

  line += '\n';

  fOut.write(
    line.data(),
    static_cast<std::streamsize>(line.size())
  );

  if (!fOut.good())
  {
    return false;
  }

  ++fRowsInCurrentFile;

  return true;
}

void CsvWriter::Flush()
{
  std::lock_guard<std::mutex> lock(fMutex);

  if (fOut.is_open())
  {
    fOut.flush();
  }
}
