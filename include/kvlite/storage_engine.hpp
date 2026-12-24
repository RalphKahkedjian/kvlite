#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace kvlite {

/// @brief Common interface implemented by every KVLite store.
///
/// Code written against StorageEngine works with any store:
/// - MemoryStore: keeps data in RAM only (fast, lost when the program ends)
/// - PersistentStore: saves every change to disk (slower, survives restarts and crashes)
class StorageEngine {
 public:
  virtual ~StorageEngine() = default;

  /// @brief Stores a value under a key.
  ///
  /// If the key already exists, its old value is replaced.
  ///
  /// @param key   the key to store the value under
  /// @param value the value to store
  virtual void set(const std::string& key, const std::string& value) = 0;

  /// @brief Looks up the value stored under a key.
  ///
  /// @param key the key to look up
  /// @return the value, or std::nullopt if the key does not exist
  virtual std::optional<std::string> get(const std::string& key) const = 0;

  /// @brief Removes a key and its value.
  ///
  /// @param key the key to remove
  /// @return true if the key existed and was removed, false if it did not exist
  virtual bool remove(const std::string& key) = 0;

  /// @brief Returns the number of keys in the store.
  virtual std::size_t size() const = 0;

  /**
   * @brief List all keys that start with a given prefix
   *
   * @param prefix the text the keys must start with, e.g. "bix:42:" (an empty prefix returns all
   keys)

   * @return std::vector<std::string> the matching keys, sorted in ascending order (empty if no key
   matches)
   */
  virtual std::vector<std::string> keysWithPrefix(const std::string& prefix) const = 0;
};

}  // namespace kvlite
