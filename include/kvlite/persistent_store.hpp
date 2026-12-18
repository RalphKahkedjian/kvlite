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
      std::size_t walRecords_ = 0;
      static constexpr std::size_t kCompactThreshold = 1000; // walRecords_ has a limit of 1000, if reached, call compact()

    public:
      explicit PersistentStore(std::filesystem::path filePath);
      
      void set(const std::string& key, const std::string& value) override;
      std::optional<std::string> get(const std::string& key) const override;
      bool remove(const std::string& key) override;
      std::size_t size() const override;
      void compact();
  };

} // namespace kvlite