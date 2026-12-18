#include <catch2/catch_test_macros.hpp>

#include <kvlite/storage_engine.hpp>
#include <kvlite/memory_store.hpp>
#include <kvlite/persistent_store.hpp>

#include "test_helpers.hpp"

#include <filesystem>

namespace
{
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
}

TEST_CASE("MemoryStore follows the StorageEngine contract")
{
  kvlite::MemoryStore memoryStore;
  checkStoreContract(memoryStore);
}

TEST_CASE("PersistentStore follows the StorageEngine contract")
{
  auto path = std::filesystem::temp_directory_path()/"kvlite_contract_test.db";
  removeDatabaseFiles(path);

  {
    kvlite::PersistentStore persistentStore(path);
    checkStoreContract(persistentStore);
  }
  
  removeDatabaseFiles(path);

}