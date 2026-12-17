#pragma once

#include <string>
#include <optional>
#include <cstddef>

namespace kvlite
{

  class StorageEngine
  {
    public:
      virtual ~StorageEngine() = default;
      virtual void set(const std::string& key, const std::string& value) = 0;
      virtual std::optional<std::string> get(const std::string& key) const = 0;
      virtual bool remove(const std::string& key) = 0;
      virtual std::size_t size() const = 0;
  };

} // namespace kvlite