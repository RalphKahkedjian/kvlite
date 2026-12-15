#include <kvlite/memory_store.hpp>
#include <iostream>
#include <string>
#include <optional>

int main() {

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