#include <fmt/core.h>

#include <cxxopts.hpp>
#include <exception>
#include <iostream>
#include <kvlite/config.hpp>
#include <kvlite/persistent_store.hpp>
#include <optional>
#include <string>
#include <string_view>

int main(int argc, char* argv[]) {
  // Setup options for cxxopts
  cxxopts::Options options("kvlite", "get and set variables in kvlite simple database");
  options.positional_help("<command> [key] [value]");

  cxxopts::ParseResult result;

  // Try to parse the arguments safely in a try / catch block
  try {
    options.add_options()("h,help", "Print help")("v,version", "Print version")(
      "f,file", "Database file to use", cxxopts::value<std::string>()->default_value("kvlite.db"))(
      "command", "The command entered by the user", cxxopts::value<std::string>())(
      "key", "The key entered by the user to get value", cxxopts::value<std::string>())(
      "value", "The value set for that key entered by the user", cxxopts::value<std::string>());

    options.parse_positional({"command", "key", "value"});
    result = options.parse(argc, argv);
  }

  catch (const cxxopts::exceptions::exception& e) {
    fmt::print(stderr, "An exception occurred: {}\n", e.what());
    return 1;
  }

  catch (const std::exception& e) {
    fmt::print(stderr, "An exception occurred: {}\n", e.what());
    return 1;
  }
  // if argument is help then print help
  if (result.contains("help")) {
    fmt::print("{}\n", options.help());
    return 0;
  }

  // if argument is version then print version
  if (result.contains("version")) {
    fmt::print("Version: {} {}\n", kvlite::project_name, kvlite::project_version);
    return 0;
  }

  // if no command
  if (!result.contains("command")) {
    fmt::print("{}\n", options.help());
    return 1;
  }

  try {
    kvlite::PersistentStore persistentStore(result["file"].as<std::string>());

    // store the command prompt into a string & check if key and value are not empty
    std::string cmnd = result["command"].as<std::string>();
    // command == set
    if (cmnd == "set") {
      if (!result.contains("key") || !result.contains("value")) {
        fmt::print(stderr, "Key or value missing\n");
        return 1;
      }

      persistentStore.set(result["key"].as<std::string>(), result["value"].as<std::string>());
      fmt::print("OK\n");
    }

    // command == get
    else if (cmnd == "get") {
      if (!result.contains("key")) {
        fmt::print(stderr, "Key is missing\n");
        return 1;
      }

      std::optional<std::string> key_value = persistentStore.get(result["key"].as<std::string>());
      if (key_value.has_value()) {
        fmt::print("{}\n", key_value.value());
      } else {
        fmt::print("(nil)\n");
      }
    }

    else if (cmnd == "remove") {
      if (!result.contains("key")) {
        fmt::print(stderr, "Key is missing\n");
        return 1;
      }

      bool res = persistentStore.remove(result["key"].as<std::string>());
      if (res) {
        fmt::print("OK\n");
      } else {
        fmt::print("(nil)\n");
      }
    }

    else if (cmnd == "compact") {
      persistentStore.compact();
      fmt::print("OK\n");
    }

    // command == unknown
    else {
      fmt::print(stderr, "Unknown command: {}\n", cmnd);
      return 1;
    }
  } catch (const std::exception& e) {
    fmt::print(stderr, "Error: {}\n", e.what());
    return 1;
  }

  return 0;
}