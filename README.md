# KVLite

A small, embeddable key-value store written in modern C++17, with a command-line tool on top.

> **Status:** work in progress. KVLite is being built step by step as a learning project for CMake, testing and C++ tooling.

```text
$ kvlite set name Ralph
OK
$ kvlite get name
Ralph
```

*(Data is kept in memory for now, so each run starts empty and `get` after a separate `set` prints `(nil)`. Saving to disk is the next milestone.)*

## Features

**Done**

- `MemoryStore`: an in-memory key-value store (`set`, `get`, `remove`, `size`)
- `get` returns `std::optional`, so a missing key is never confused with a value
- Split into a reusable library (`kvlite_core`) and a CLI app (`kvlite`)
- Command-line interface with `set`, `get`, `--help` and `--version` (cxxopts)
- Version generated from CMake with `configure_file`
- Dependencies (fmt, cxxopts) downloaded automatically with FetchContent, pinned to fixed versions
- Errors go to `stderr` with a non-zero exit code, so scripts can detect failures
- `KVLITE_BUILD_APP` option to build only the library
- Save and load data from disk
- remove command
- -f, --file option to choose the database file

**Planned**

- [ ] More commands (`export`)
- [ ] Write-ahead log, so no change is lost after a crash
- [ ] JSON export
- [ ] Unit tests with Catch2 and CTest
- [ ] Compiler warnings, sanitizers, LTO
- [ ] clang-format, clang-tidy and code coverage
- [ ] GitHub Actions CI on Windows, Linux and macOS
- [ ] `cmake --install` support and Doxygen docs

## Usage

```text
$ kvlite --help
get and set variables in kvlite simple database
Usage:
  kvlite [OPTION...] <command> [key] [value]

  -h, --help     Print help
  -v, --version  Print version

$ kvlite --version
Version: KVLite 0.2.0

$ kvlite set name Ralph
OK

$ kvlite get age
(nil)

$ kvlite fly
Unknown command: fly
```

| Command | Description |
| --- | --- |
| `set <key> <value>` | Store a value under a key |
| `get <key>` | Print the value, or `(nil)` if the key does not exist |
| `--help`, `-h` | Show the help |
| `--version`, `-v` | Show the version |

## Project structure

```text
kvlite/
├── CMakeLists.txt          # project settings, options, adds the subfolders
├── cmake/
│   └── Dependencies.cmake  # downloads fmt and cxxopts with FetchContent
├── configured/
│   ├── CMakeLists.txt
│   └── config.hpp.in       # template for kvlite/config.hpp (name + version)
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

Requirements: CMake 3.22 or newer, a C++17 compiler (GCC, Clang or MSVC), Git, and optionally Ninja. The first configure downloads fmt and cxxopts, so it needs an internet connection.

```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/app/kvlite --version
```

On Windows with MSYS2, run these commands in the **UCRT64** terminal. The program is `build/app/kvlite.exe`.

### Options

| Option | Default | Description |
| --- | --- | --- |
| `KVLITE_BUILD_APP` | `ON` | Build the `kvlite` command-line app. Turn off to build only the library. |

```bash
cmake -S . -B build -DKVLITE_BUILD_APP=OFF
```

## Using the library

```cpp
#include <kvlite/memory_store.hpp>

kvlite::MemoryStore store;
store.set("name", "Ralph");

if (auto value = store.get("name")) {
    // use *value
}
```

## Dependencies

| Library | Version | Used for |
| --- | --- | --- |
| [fmt](https://github.com/fmtlib/fmt) | 12.2.1 | Formatting output |
| [cxxopts](https://github.com/jarro2783/cxxopts) | 3.3.1 | Parsing command-line arguments |

## License

MIT
