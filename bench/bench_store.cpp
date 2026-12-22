#include <chrono>
#include <string>
#include <filesystem>
#include <fmt/core.h>
#include <kvlite/memory_store.hpp>
#include <kvlite/persistent_store.hpp>

constexpr int kOperations = 100000;

int main()
{
  kvlite::MemoryStore memoryStore;

  auto path = std::filesystem::temp_directory_path()/"kvlite_bench.db";

  std::filesystem::remove(path);
  std::filesystem::remove(path.string() + ".wal");

  {
    kvlite::PersistentStore persistentStore(path);
    auto start_p = std::chrono::steady_clock::now();

    for (int i = 0; i < kOperations; i++)
    {
      persistentStore.set("key" + std::to_string(i), "value");
    }

    auto end_p = std::chrono::steady_clock::now();

    double seconds_p = std::chrono::duration<double>(end_p-start_p).count();

    fmt::print("PersistentStore {:.3f} ({:.2f}ops/s)\n", seconds_p, kOperations / seconds_p);
  }

  std::filesystem::remove(path);
  std::filesystem::remove(path.string() + ".wal");

  auto start = std::chrono::steady_clock::now();

  for (int i = 0; i < kOperations; i++)
  {
    memoryStore.set("key" + std::to_string(i), "value");
  }

  auto end = std::chrono::steady_clock::now();

  double seconds = std::chrono::duration<double>(end-start).count();

  fmt::print("MemoryStore {:.3f} ({:.2f}ops/s)\n", seconds, kOperations / seconds);
}