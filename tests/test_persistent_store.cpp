#include <catch2/catch_test_macros.hpp>
#include <kvlite/persistent_store.hpp>

#include <filesystem>
#include <stdexcept>

#include "test_helpers.hpp"

TEST_CASE("data survives a new store")
{
  auto path = std::filesystem::temp_directory_path()/"kvlite_test.db";
  removeDatabaseFiles(path);

  {
    kvlite::PersistentStore oldPersistentStore(path);
    oldPersistentStore.set("animal", "Dog");
  }

  {
    kvlite::PersistentStore newPersistentStore(path);
    auto result = newPersistentStore.get("animal");
    REQUIRE(result.has_value());
    REQUIRE(*result == "Dog");
  }

  removeDatabaseFiles(path);
}

TEST_CASE("key with a tab throws")
{
  auto path = std::filesystem::temp_directory_path()/"kvlite_test.db";
  removeDatabaseFiles(path);

  kvlite::PersistentStore newPersistentStore(path);
  REQUIRE_THROWS_AS(newPersistentStore.set("\t", "ralph"), std::invalid_argument);
}