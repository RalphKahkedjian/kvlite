#include <kvlite/write_ahead_log.hpp>

#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace kvlite
{

  WriteAheadLog::WriteAheadLog(std::filesystem::path path)
    :path_(path), out_(path_, std::ios::app) {
      if (!out_) {
        throw std::runtime_error("Failed to open the file");
      }
    }

  void WriteAheadLog::appendSet(const std::string& key, const std::string& value)
  {
    out_ << "SET" << "\t" << key << "\t" << value << "\n";
    out_.flush();

    if (!out_) {
      throw std::runtime_error("Failed to write to the log.");
    }
  }

  void WriteAheadLog::appendRemove(const std::string& key)
  {
    out_ << "DEL" << "\t" << key << "\n";
    out_.flush();

    if (!out_) {
      throw std::runtime_error("Failed to write to the log.");
    }
  }

  std::size_t WriteAheadLog::replay(StorageEngine& store) const
  {
    std::ifstream in(path_);
    if (!in) {
      return 0;
    }

    std::size_t counter = 0;

    std::string line;
    while(std::getline(in, line)) {

      if (in.eof()) {
        break;
      }

      auto i = line.find("\t");
      if (i == std::string::npos) {
        throw std::runtime_error("Corrupt log line: missing tab");
      }
      auto type = line.substr(0, i);
      if (type == "SET")
      {
        auto j = line.find("\t", i+1);
        if (j == std::string::npos) {
          throw std::runtime_error("Corrupt log line: missing tab");
        }

        std::string key = line.substr(i+1, j-i-1);
        std::string value = line.substr(j+1);

        store.set(key, value);
      }
      else if (type == "DEL")
      {
        std::string key_to_delete = line.substr(i+1);
        store.remove(key_to_delete);
      }
      else
      {
        throw std::runtime_error("Corrupt log line");
      }

      counter++;
    }

    return counter;
  }

  void WriteAheadLog::clear()
  {
    out_.close();
    out_.open(path_, std::ios::trunc);

    if(!out_)
    {
      throw std::runtime_error("Failed to clear the log.");
    }
  }
  
} // namespace kvlite
