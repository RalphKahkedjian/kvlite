#include <algorithm>
#include <kvlite/memory_store.hpp>

namespace kvlite {

namespace {
bool startsWith(const std::string& text, const std::string& prefix) {
  return text.compare(0, prefix.size(), prefix) == 0;
}
}  // namespace

void MemoryStore::set(const std::string& key, const std::string& value) { keyValue_[key] = value; }

std::optional<std::string> MemoryStore::get(const std::string& key) const {
  auto it = keyValue_.find(key);

  if (it == keyValue_.end()) {
    return std::nullopt;
  }

  return it->second;
}

bool MemoryStore::remove(const std::string& key) {
  auto it = keyValue_.find(key);

  if (it == keyValue_.end()) {
    return false;
  }

  keyValue_.erase(it);
  return true;
}

std::size_t MemoryStore::size() const { return keyValue_.size(); }

const std::unordered_map<std::string, std::string>& MemoryStore::entries() const {
  return keyValue_;
}

std::vector<std::string> MemoryStore::keysWithPrefix(const std::string& prefix) const {
  std::vector<std::string> result;
  for (const auto& pair : keyValue_) {
    if (startsWith(pair.first, prefix)) {
      result.push_back(pair.first);
    }
  }

  std::sort(result.begin(), result.end());
  return result;
}

}  // namespace kvlite
