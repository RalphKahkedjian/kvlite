#pragma once

#include <string>
#include <optional>
#include <cstddef>

#include <filesystem>

#include <kvlite/memory_store.hpp>
#include <kvlite/storage_engine.hpp>
#include <kvlite/write_ahead_log.hpp>

namespace kvlite
{

  class PersistentStore: public StorageEngine
  {
    private:
      std::filesystem::path filePath_;
      MemoryStore memoryStore_;
      WriteAheadLog wal_;
      void load();
      void save() const;

    public:
      explicit PersistentStore(std::filesystem::path filePath);
      
      void set(const std::string& key, const std::string& value) override;
      std::optional<std::string> get(const std::string& key) const override;
      bool remove(const std::string& key) override;
      std::size_t size() const override;
  };

} // namespace kvlite