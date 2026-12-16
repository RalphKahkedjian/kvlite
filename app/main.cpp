#include <kvlite/memory_store.hpp>
#include <kvlite/config.hpp>
#include <iostream>
#include <string>
#include <string_view>
#include <optional>

int main(int argc, char* argv[]) {

  if (argc > 1) {
    std::string_view arg_value = argv[1];
    if (arg_value == "--version") {
      std::cout << "\nVersion: " << kvlite::project_name << " " << kvlite::project_version << "\n";
      return 0;
    }
  }

  std::cout << "kvlite starting...\n";
  kvlite::MemoryStore memoryStore;

  memoryStore.set("name", "Ralph");
  std::optional<std::string> value_true = memoryStore.get("name");
  std::cout << "name ";
  if (value_true.has_value()) {
    std::cout << value_true.value() << "\n";
  }
  else {
    std::cout << "not found\n";
  }

  std::optional<std::string> value_false = memoryStore.get("age");
  std::cout << "age: ";
  if (value_false.has_value()) {
    std::cout << value_false.value() << "\n";
  }
  else {
    std::cout << "not found\n";
  }
  std::cout << "size: " << memoryStore.size() << "\n";

  return 0;
}