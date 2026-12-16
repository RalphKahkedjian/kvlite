#include <kvlite/memory_store.hpp>

namespace kvlite
{

  void MemoryStore::set(const std::string& key, const std::string& value)
  {
    keyValue_[key] = value;
  }

  std::optional<std::string> MemoryStore::get(const std::string& key) const
  {
    auto it = keyValue_.find(key);
    
    if (it == keyValue_.end()) {
      return std::nullopt;
    }

    return it->second;
  }

  bool MemoryStore::remove(const std::string& key)
  {
    auto it = keyValue_.find(key);

    if (it == keyValue_.end()) {
      return false;
    }

    keyValue_.erase(it);
    return true;
  }

  std::size_t MemoryStore::size() const
  {
    return keyValue_.size();
  }

  const std::unordered_map<std::string, std::string>& MemoryStore::entries() const
  {
    return keyValue_;
  }

} // namespace kvlite