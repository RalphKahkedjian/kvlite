#pragma once

#include <string>
#include <optional>
#include <cstddef>

#include <filesystem>

#include <kvlite/memory_store.hpp>

namespace kvlite
{

  class PersistentStore
  {
    private:
      std::filesystem::path filePath_;
      MemoryStore memoryStore_;
      void load();
      void save() const;

    public:
      explicit PersistentStore(std::filesystem::path filePath);
      
      void set(const std::string& key, const std::string& value);
      std::optional<std::string> get(const std::string& key) const;
      bool remove(const std::string& key);
      std::size_t size() const;
  };

} // namespace kvlite