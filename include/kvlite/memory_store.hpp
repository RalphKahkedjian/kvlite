#pragma once

#include <cstddef>
#include <kvlite/storage_engine.hpp>
#include <optional>
#include <string>
#include <unordered_map>

namespace kvlite {

class MemoryStore : public StorageEngine {
 private:
  std::unordered_map<std::string, std::string> keyValue_;

 public:
  void set(const std::string& key, const std::string& value) override;
  std::optional<std::string> get(const std::string& key) const override;
  bool remove(const std::string& key) override;
  std::size_t size() const override;
  virtual std::vector<std::string> keysWithPrefix(const std::string& prefix) const override;

  const std::unordered_map<std::string, std::string>& entries() const;
};

}  // namespace kvlite
