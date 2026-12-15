# KVLite

A small, embeddable key-value store written in modern C++17, with a command-line tool on top.

> **Status:** work in progress. KVLite is being built step by step as a learning project for CMake, testing and C++ tooling.

```text
$ kvlite set name Ralph
$ kvlite get name
Ralph
```

*(The command-line interface above is the target. Today the app runs a fixed demo of the store.)*

## Features

**Done**

- `MemoryStore`: an in-memory key-value store (`set`, `get`, `remove`, `size`)
- `get` returns `std::optional`, so a missing key is never confused with a value
- Split into a reusable library (`kvlite_core`) and a CLI app (`kvlite`)
- CMake build with one `CMakeLists.txt` per folder

**Planned**

- [ ] `kvlite --version` generated from CMake (`configure_file`)
- [ ] Command-line interface (`set`, `get`, `remove`, `export`)
- [ ] Save and load data from disk
- [ ] Write-ahead log, so no change is lost after a crash
- [ ] JSON export
- [ ] Unit tests with Catch2 and CTest
- [ ] Compiler warnings, sanitizers, LTO
- [ ] clang-format, clang-tidy and code coverage
- [ ] GitHub Actions CI on Windows, Linux and macOS
- [ ] `cmake --install` support and Doxygen docs

## Project structure

```text
kvlite/
├── CMakeLists.txt          # project settings, adds src/ and app/
├── include/kvlite/         # public headers of the library
│   └── memory_store.hpp
├── src/                    # library implementation (kvlite_core)
│   ├── CMakeLists.txt
│   └── memory_store.cpp
└── app/                    # command-line program (kvlite)
    ├── CMakeLists.txt
    └── main.cpp
```

## Build

Requirements: CMake 3.22 or newer, a C++17 compiler (GCC, Clang or MSVC), and optionally Ninja.

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/app/kvlite
```

On Windows with MSYS2, run these commands in the **UCRT64** terminal. The program is `build/app/kvlite.exe`.

## Using the library

```cpp
#include <kvlite/memory_store.hpp>

kvlite::MemoryStore store;
store.set("name", "Ralph");

if (auto value = store.get("name")) {
    // use *value
}
```

## License

MIT
