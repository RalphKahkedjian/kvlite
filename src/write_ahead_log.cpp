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
  
  
} // namespace kvlite
