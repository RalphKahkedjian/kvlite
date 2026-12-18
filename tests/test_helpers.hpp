#include <filesystem>
#include <string>

// inline because it will appear in 2 different file
// that will help the linker understand that they're all identical 
inline void removeDatabaseFiles(const std::filesystem::path& path)
{
  std::filesystem::remove(path);
  std::filesystem::remove(path.string() + ".wal");
}