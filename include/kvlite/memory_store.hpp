#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include <cstddef>

namespace kvlite
{

  class MemoryStore
  {
    private:
      std::unordered_map<std::string, std::string> keyValue_;
    
    public:
      void set(const std::string& key, const std::string& value);
      std::optional<std::string> get(const std::string& key) const;
      bool remove(const std::string& key);
      std::size_t size() const;
      const std::unordered_map<std::string, std::string>& entries() const;
  };

} // namespace kvlite