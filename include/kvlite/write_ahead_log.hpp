#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <kvlite/storage_engine.hpp>
#include <string>

namespace kvlite {
class WriteAheadLog {
 private:
  std::filesystem::path path_;
  std::ofstream out_;

 public:
  explicit WriteAheadLog(std::filesystem::path path);
  void appendSet(const std::string& key, const std::string& value);
  void appendRemove(const std::string& key);
  std::size_t replay(StorageEngine& store) const;
  void clear();
};
}  // namespace kvlite
