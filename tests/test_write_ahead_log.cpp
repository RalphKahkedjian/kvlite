#include <catch2/catch_test_macros.hpp>

#include <kvlite/write_ahead_log.hpp>
#include <kvlite/memory_store.hpp>

#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "test_helpers.hpp"

TEST_CASE("replay applies the logged changes")
{
  auto path = std::filesystem::temp_directory_path() / "kvlite_wal_test.wal";
  std::filesystem::remove(path);

  {
    kvlite::WriteAheadLog log(path);
    log.appendSet("name", "Ralph");
    log.appendSet("city", "Beirut");
    log.appendRemove("name");
  }

  {
    kvlite::WriteAheadLog log(path);
    kvlite::MemoryStore store;

    std::size_t count = log.replay(store);

    REQUIRE(count == 3);

    auto city = store.get("city");
    REQUIRE(city.has_value());
    REQUIRE(*city == "Beirut");

    REQUIRE_FALSE(store.get("name").has_value()); 
    REQUIRE(store.size() == 1);
  }

  std::filesystem::remove(path);
}

TEST_CASE("replay throws on a corrupt line")
{
  auto path = std::filesystem::temp_directory_path() / "kvlite_wal_corrupt.wal";
  std::filesystem::remove(path);

  {
    std::ofstream out(path);
    out << "HELLO\n";
  }

  {
    kvlite::WriteAheadLog log(path);
    kvlite::MemoryStore store;
    REQUIRE_THROWS_AS(log.replay(store), std::runtime_error);
  }

  std::filesystem::remove(path);
}


TEST_CASE("a cut-off last line is ignored")
{
  auto path = std::filesystem::temp_directory_path()/"kvlite_cut_test.wal";
  removeDatabaseFiles(path);

  {
    std::ofstream out(path);
    out << "SET\tname\tRalph\n"
      "SET\tcity\tBeirut";
  }

  kvlite::MemoryStore store;

  {
    kvlite::WriteAheadLog log(path);

    auto count = log.replay(store);
    REQUIRE(count == 1);
    
    auto name = store.get("name");
    auto city = store.get("city");

    REQUIRE(name.has_value());
    REQUIRE(*name == "Ralph");

    REQUIRE_FALSE(city.has_value());
  }

  removeDatabaseFiles(path);
}