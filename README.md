# KVLite

A small, embeddable key-value database written in modern C++17, with a command-line tool on top.

> **Status:** work in progress. KVLite is being built step by step as a learning project for CMake, testing and C++ tooling.

```text
$ kvlite set name Ralph
OK
$ kvlite get name
Ralph
```

Data is saved to a file (`kvlite.db` by default), so it survives between runs.

## Features

**Done**

- `MemoryStore`: an in-memory key-value store (`set`, `get`, `remove`, `size`)
- `PersistentStore`: wraps a `MemoryStore` and saves every change to a file, then loads it again on start
- `get` returns `std::optional`, so a missing key is never confused with a value
- Invalid input (keys or values with tabs or newlines) and damaged files are rejected with clear errors
- Split into a reusable library (`kvlite_core`) and a CLI app (`kvlite`)
- Command-line interface with `set`, `get`, `remove`, `--file`, `--help` and `--version` (cxxopts)
- Version generated from CMake with `configure_file`
- Dependencies downloaded automatically with FetchContent, pinned to fixed versions
- Errors go to `stderr` with a non-zero exit code, so scripts can detect failures
- `StorageEngine` interface implemented by both stores, so code can work with any store through one type
- Unit tests with Catch2, run through CTest, including a shared contract test that runs the same checks on every store
- Compiler warnings (`-Wall -Wextra -Wpedantic -Wshadow`, `/W4` on MSVC) with an optional warnings-as-errors mode
- The library requires C++17 through `target_compile_features`, so projects that use it get the right standard automatically
- `KVLITE_BUILD_APP`, `KVLITE_BUILD_TESTS` and `KVLITE_WARNINGS_AS_ERRORS` options

**Planned**

- [ ] Write-ahead log, so no change is lost after a crash
- [ ] Sanitizers and LTO
- [ ] More commands (`export`) and JSON export
- [ ] clang-format, clang-tidy and code coverage
- [ ] GitHub Actions CI on Windows, Linux and macOS
- [ ] `cmake --install` support and Doxygen docs

## Usage

```text
$ kvlite --help
get and set variables in kvlite simple database
Usage:
  kvlite [OPTION...] <command> [key] [value]

  -h, --help      Print help
  -v, --version   Print version
  -f, --file arg  Database file to use (default: kvlite.db)

$ kvlite --version
Version: KVLite 0.3.0

$ kvlite set city Beirut
OK

$ kvlite get city
Beirut

$ kvlite remove city
OK

$ kvlite get city
(nil)

$ kvlite -f work.db get city
(nil)

$ kvlite fly
Unknown command: fly
```

| Command | Description |
| --- | --- |
| `set <key> <value>` | Store a value under a key |
| `get <key>` | Print the value, or `(nil)` if the key does not exist |
| `remove <key>` | Delete a key. Prints `OK`, or `(nil)` if it did not exist |
| `-f, --file <path>` | Database file to use (default: `kvlite.db`) |
| `-h, --help` | Show the help |
| `-v, --version` | Show the version |

### File format

The database is a plain text file with one entry per line, the key and value separated by a tab:

```text
name	Ralph
city	Beirut
```

## Project structure

```text
kvlite/
├── CMakeLists.txt              # project settings, options, adds the subfolders
├── cmake/
│   ├── Dependencies.cmake      # downloads fmt, cxxopts and Catch2 with FetchContent
│   └── Warnings.cmake          # kvlite_set_warnings(): compiler warnings per target
├── configured/
│   ├── CMakeLists.txt
│   └── config.hpp.in           # template for kvlite/config.hpp (name + version)
├── include/kvlite/             # public headers of the library
│   ├── storage_engine.hpp      # abstract interface for every store
│   ├── memory_store.hpp
│   └── persistent_store.hpp
├── src/                        # library implementation (kvlite_core)
│   ├── CMakeLists.txt
│   ├── memory_store.cpp
│   └── persistent_store.cpp
├── app/                        # command-line program (kvlite)
│   ├── CMakeLists.txt
│   └── main.cpp
└── tests/                      # unit tests (kvlite_tests)
    ├── CMakeLists.txt
    ├── test_memory_store.cpp
    ├── test_persistent_store.cpp
    └── test_storage_engine.cpp # contract test run on every store
```

## Build

Requirements: CMake 3.22 or newer, a C++17 compiler (GCC, Clang or MSVC), Git, and optionally Ninja. The first configure downloads the dependencies, so it needs an internet connection.

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/app/kvlite --version
```

On Windows with MSYS2, run these commands in the **UCRT64** terminal. The program is `build/app/kvlite.exe`.

### Tests

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

### Options

| Option | Default | Description |
| --- | --- | --- |
| `KVLITE_BUILD_APP` | `ON` | Build the `kvlite` command-line app |
| `KVLITE_BUILD_TESTS` | `ON` | Build the unit tests (downloads Catch2) |
| `KVLITE_WARNINGS_AS_ERRORS` | `OFF` | Treat compiler warnings as errors, so any warning stops the build |

```bash
cmake -S . -B build -DKVLITE_BUILD_APP=OFF -DKVLITE_BUILD_TESTS=OFF   # library only
```

## Using the library

```cpp
#include <kvlite/persistent_store.hpp>

kvlite::PersistentStore store("my_data.db");   // loads the file if it exists
store.set("name", "Ralph");                    // saved to disk right away

if (auto value = store.get("name")) {
    // use *value
}
```

Both stores implement `kvlite::StorageEngine`, so a function can accept either one:

```cpp
#include <kvlite/storage_engine.hpp>

void fill(kvlite::StorageEngine& store) {
    store.set("city", "Beirut");   // works with MemoryStore and PersistentStore
}
```

## Dependencies

| Library | Version | Used for |
| --- | --- | --- |
| [fmt](https://github.com/fmtlib/fmt) | 12.2.1 | Formatting output |
| [cxxopts](https://github.com/jarro2783/cxxopts) | 3.3.1 | Parsing command-line arguments |
| [Catch2](https://github.com/catchorg/Catch2) | 3.16.1 | Unit tests (only when `KVLITE_BUILD_TESTS` is `ON`) |

## License

MIT
