#include <catch2/catch_test_macros.hpp>
#include <kvlite/memory_store.hpp>

TEST_CASE("Store")
{
  kvlite::MemoryStore memoryStore;
  memoryStore.set("name", "Ralph");
  REQUIRE(memoryStore.size() == 1); 
}

TEST_CASE("set then get returns the value")
{
  kvlite::MemoryStore memoryStore;
  memoryStore.set("name", "Ralph");
  auto result = memoryStore.get("name");
  REQUIRE(result.has_value());
  REQUIRE(*result == "Ralph");
}

TEST_CASE("remove and check if it actually removes the key")
{
  kvlite::MemoryStore memoryStore;
  memoryStore.set("city", "Yerevan");
  REQUIRE(memoryStore.remove("city"));
  REQUIRE_FALSE(memoryStore.get("city").has_value());
  REQUIRE_FALSE(memoryStore.remove("city"));
}