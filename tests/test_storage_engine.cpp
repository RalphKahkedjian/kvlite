#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <kvlite/memory_store.hpp>
#include <kvlite/persistent_store.hpp>
#include <kvlite/storage_engine.hpp>
#include <string>
#include <vector>

#include "test_helpers.hpp"

namespace {
void checkStoreContract(kvlite::StorageEngine& store) {
  // size by default is 0
  REQUIRE(store.size() == 0);

  // get on a key that doesn't exist should return empty
  auto empty_result = store.get("city");
  REQUIRE_FALSE(empty_result.has_value());

  // set and get returns the right value
  store.set("name", "Ralph");
  auto result = store.get("name");
  REQUIRE(result.has_value());
  REQUIRE(*result == "Ralph");

  // overwrite existing key and size stays the same
  store.set("name", "Fredy");
  auto overwrite_result = store.get("name");
  REQUIRE(overwrite_result.has_value());
  REQUIRE(*overwrite_result == "Fredy");
  REQUIRE(store.size() == 1);

  // remove returns true and after it get is empty with size 0
  bool remove_result = store.remove("name");
  REQUIRE(remove_result);

  auto empty_key_after_remove = store.get("name");
  REQUIRE_FALSE(empty_key_after_remove.has_value());
  REQUIRE(store.size() == 0);

  // remove on the same key again
  REQUIRE_FALSE(store.remove("name"));
}
}  // namespace

TEST_CASE("MemoryStore follows the StorageEngine contract") {
  kvlite::MemoryStore memoryStore;
  checkStoreContract(memoryStore);
}

TEST_CASE("PersistentStore follows the StorageEngine contract") {
  auto path = std::filesystem::temp_directory_path() / "kvlite_contract_test.db";
  removeDatabaseFiles(path);

  {
    kvlite::PersistentStore persistentStore(path);
    checkStoreContract(persistentStore);
  }

  removeDatabaseFiles(path);
}

TEST_CASE("keysWithPrefix returns only matching keys, sorted - MemoryStore") {
  kvlite::MemoryStore memoryStore;
  memoryStore.set("biz:42:slot:17:00", "x");
  memoryStore.set("biz:42:slot:10:00", "y");
  memoryStore.set("biz:57:slot:09:00", "z");
  memoryStore.set("biz:4:slot:12:00", "q");

  REQUIRE(memoryStore.keysWithPrefix("biz:42:") ==
          std::vector<std::string>{"biz:42:slot:10:00", "biz:42:slot:17:00"});
  REQUIRE(memoryStore.keysWithPrefix("").size() == 4);
}

TEST_CASE("keysWithPrefix returns empty with no corresponding prefix") {
  kvlite::MemoryStore memoryStore;
  memoryStore.set("biz:42:slot:17:00", "x");
  memoryStore.set("biz:42:slot:10:00", "y");
  memoryStore.set("biz:57:slot:09:00", "z");
  memoryStore.set("biz:4:slot:12:00", "q");

  REQUIRE(memoryStore.keysWithPrefix("biz:99:").empty());
}

TEST_CASE("keysWithPrefix returns only matching keys, sorted - PersistentStore") {
  auto path = std::filesystem::temp_directory_path() / "kvlite_contract_test.db";
  removeDatabaseFiles(path);

  {
    kvlite::PersistentStore persistentStore(path);
    persistentStore.set("biz:42:slot:17:00", "x");
    persistentStore.set("biz:42:slot:10:00", "y");
    persistentStore.set("biz:57:slot:09:00", "z");
    persistentStore.set("biz:4:slot:12:00", "q");

    REQUIRE(persistentStore.keysWithPrefix("biz:42:") ==
            std::vector<std::string>{"biz:42:slot:10:00", "biz:42:slot:17:00"});
    REQUIRE(persistentStore.keysWithPrefix("bix:99:").empty());
    REQUIRE(persistentStore.keysWithPrefix("").size() == 4);
  }

  removeDatabaseFiles(path);
}
