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

TEST_CASE("compaction keeps the data and empties the log")
{
  auto path = std::filesystem::temp_directory_path()/"kvlite_test.db";
  removeDatabaseFiles(path);

  {
    kvlite::PersistentStore oldPersistentStore(path);
    oldPersistentStore.set("name", "Ralph");
    oldPersistentStore.set("age", "21");
    oldPersistentStore.set("city", "Beirut");
    oldPersistentStore.set("role", "swe");
    
    oldPersistentStore.remove("role");

    oldPersistentStore.compact();
  }

  REQUIRE(std::filesystem::file_size(path.string() + ".wal") == 0);
  REQUIRE(std::filesystem::exists(path));

  {
    kvlite::PersistentStore newPersistentStore(path);

    // still exists
    auto name = newPersistentStore.get("name");
    auto age = newPersistentStore.get("age");
    auto city = newPersistentStore.get("city");

    // does not exist
    auto role = newPersistentStore.get("role");

    REQUIRE(name.has_value());
    REQUIRE(age.has_value());
    REQUIRE(city.has_value());
    REQUIRE_FALSE(role.has_value());
  }

  removeDatabaseFiles(path);
}