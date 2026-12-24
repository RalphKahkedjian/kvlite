# KVLite

[![CI](https://github.com/RalphKahkedjian/kvlite/actions/workflows/ci.yml/badge.svg)](https://github.com/RalphKahkedjian/kvlite/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/CMake-3.22%2B-informational)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

A small, crash-safe key-value database written from scratch in modern C++17, with an embeddable library and a command-line tool.

```text
$ kvlite set city Beirut
OK
$ kvlite get city          # a new process: the data was saved to disk
Beirut
```

Every change goes to a **write-ahead log** before it touches memory, so a crash or power cut can never corrupt data that was already saved. The log is periodically **compacted** into a snapshot written with an atomic file swap.

> KVLite is a learning project focused on storage-engine internals and professional C++ tooling: CMake, tests, sanitizers, static analysis, coverage, CI and packaging. See [Limitations](#limitations) for what separates it from production databases.

## Features

**Storage engine**

- `StorageEngine` interface with two implementations: `MemoryStore` (RAM only) and `PersistentStore` (durable)
- Write-ahead log: each `set` / `remove` is appended and flushed to disk before memory is updated
- Crash recovery: on start-up, the snapshot is loaded and the log is replayed on top of it
- Torn-write handling: a last log line cut off by a crash is ignored instead of breaking the database
- Compaction: after 1,000 log records (or on demand), a fresh snapshot is written to a temp file, atomically renamed into place, and the log is cleared
- Prefix listing: `keysWithPrefix("user:")` returns every key that starts with a prefix, sorted
- Corrupt files and invalid input are rejected with clear errors
- `get` returns `std::optional`, so a missing key is never confused with a value

**Command-line tool**

- `set`, `get`, `remove` and `compact` commands, plus `--file`, `--help` and `--version` (cxxopts)
- Errors go to `stderr` with a non-zero exit code, so scripts can detect failures

**Engineering**

- Library (`kvlite::core`) and app built separately, one `CMakeLists.txt` per folder
- Installable with `cmake --install` and usable from other projects with `find_package(kvlite)`
- 14 unit tests with Catch2 and CTest, including a contract test that runs the same checks on every store
- ~90% line coverage of the library
- CI on Linux and Windows (GCC and MSVC), with warnings as errors and a sanitizer job
- AddressSanitizer and UndefinedBehaviorSanitizer, clang-tidy, clang-format and pre-commit hooks
- Optional link-time optimization and a speed benchmark
- API documentation generated with Doxygen

## How it works

```text
            set / remove                            start-up
                 │                                      │
                 ▼                                      ▼
   ┌───────────────────────────┐        ┌───────────────────────────────┐
   │ 1. append to kvlite.db.wal│        │ 1. load snapshot  (kvlite.db) │
   │    and flush to disk      │        │ 2. replay log     (.wal)      │
   │ 2. update the in-memory   │        │    (ignore a cut-off last     │
   │    hash map               │        │     line left by a crash)     │
   └─────────────┬─────────────┘        └───────────────────────────────┘
                 │ every 1,000 records
                 ▼
   ┌───────────────────────────────────────────────┐
   │ compaction                                    │
   │ 1. write all data to kvlite.db.tmp            │
   │ 2. rename kvlite.db.tmp → kvlite.db (atomic)  │
   │ 3. clear the log                              │
   └───────────────────────────────────────────────┘
```

- **Log first, memory second.** If the program dies right after writing the log, the change is replayed on the next start, so nothing acknowledged with `OK` is lost.
- **Snapshots are never edited in place.** A new snapshot is written to a temporary file and swapped in with a rename, so a crash leaves either the old snapshot or the new one, never a half-written file.
- **Replaying is safe to repeat.** If a crash happens between writing the snapshot and clearing the log, replaying the old log on top of the new snapshot gives the same result.
- **Reads never touch the disk.** `get`, `size` and `keysWithPrefix` are answered from the in-memory map.

Both files are plain text, one record per line, fields separated by a tab:

```text
kvlite.db            kvlite.db.wal
name   Ralph         SET   city   Beirut
city   Beirut        DEL   name
```

## Usage

```text
$ kvlite --help
get and set variables in kvlite simple database
Usage:
  kvlite [OPTION...] <command> [key] [value]

  -h, --help      Print help
  -v, --version   Print version
  -f, --file arg  Database file to use (default: kvlite.db)
```

| Command | Description |
| --- | --- |
| `set <key> <value>` | Store a value under a key (replaces an existing value) |
| `get <key>` | Print the value, or `(nil)` if the key does not exist |
| `remove <key>` | Delete a key. Prints `OK`, or `(nil)` if it did not exist |
| `compact` | Write a fresh snapshot and clear the log |
| `-f, --file <path>` | Database file to use (default: `kvlite.db`) |
| `-h, --help` | Show the help |
| `-v, --version` | Show the version |

Keys and values cannot contain tabs or newlines.

## Performance

100,000 `set` operations, Release build, GCC 16 on Windows (MSYS2):

| Store | Time | Throughput |
| --- | --- | --- |
| `MemoryStore` | 0.073 s | ~1,360,000 ops/s |
| `PersistentStore` | 2.096 s | ~48,000 ops/s |

`PersistentStore` is about 29× slower because every write is flushed to disk before it returns. That is the cost of durability. Run the benchmark yourself:

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DKVLITE_BUILD_BENCHMARKS=ON
cmake --build build-release
./build-release/bench/kvlite_bench
```

## Build

Requirements: CMake 3.22 or newer, a C++17 compiler (GCC, Clang or MSVC), Git, and optionally Ninja. The first configure downloads the dependencies, so it needs an internet connection.

```bash
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/app/kvlite --version
```

On Windows with MSYS2, run these commands in the **UCRT64** terminal. The program is `build/app/kvlite.exe`.

### Options

| Option | Default | Description |
| --- | --- | --- |
| `KVLITE_BUILD_APP` | `ON` | Build the `kvlite` command-line app |
| `KVLITE_BUILD_TESTS` | `ON` | Build the unit tests (downloads Catch2) |
| `KVLITE_BUILD_BENCHMARKS` | `OFF` | Build the speed benchmark |
| `KVLITE_WARNINGS_AS_ERRORS` | `OFF` | Treat compiler warnings as errors |
| `KVLITE_ENABLE_SANITIZERS` | `OFF` | Build with AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang) |
| `KVLITE_ENABLE_LTO` | `OFF` | Enable link-time optimization |
| `KVLITE_ENABLE_CLANG_TIDY` | `OFF` | Run clang-tidy while compiling |
| `KVLITE_ENABLE_COVERAGE` | `OFF` | Build with code coverage instrumentation (GCC/Clang) |

### Developer targets

```bash
cmake --build build --target format   # format all sources with clang-format
cmake --build build --target docs     # generate API docs in build/docs/html
```

Coverage report (Linux, requires `gcovr`):

```bash
cmake -S . -B build-coverage -G Ninja -DKVLITE_ENABLE_COVERAGE=ON
cmake --build build-coverage
ctest --test-dir build-coverage
gcovr --root . --filter src/ --filter include/ build-coverage
```

## Using the library

### Install it

```bash
cmake --install build --prefix /path/to/install
```

```text
/path/to/install/
├── bin/kvlite
├── include/kvlite/*.hpp
└── lib/
    ├── libkvlite_core.a
    └── cmake/kvlite/kvliteConfig.cmake ...
```

### Use it from another CMake project

```cmake
find_package(kvlite 1.1 REQUIRED)
target_link_libraries(my_app PRIVATE kvlite::core)
```

Configure your project with `-DCMAKE_PREFIX_PATH=/path/to/install` if KVLite is not installed in a standard location.

Or pull it in directly with FetchContent:

```cmake
include(FetchContent)
FetchContent_Declare(kvlite
  GIT_REPOSITORY https://github.com/RalphKahkedjian/kvlite
  GIT_TAG        v1.1.0)
set(KVLITE_BUILD_APP OFF)
set(KVLITE_BUILD_TESTS OFF)
FetchContent_MakeAvailable(kvlite)
target_link_libraries(my_app PRIVATE kvlite::core)
```

### Example

```cpp
#include <kvlite/persistent_store.hpp>

#include <iostream>

int main() {
  kvlite::PersistentStore store("my_data.db");  // loads the snapshot and replays the log
  store.set("name", "Ralph");                   // written to the log before it returns

  if (auto value = store.get("name")) {
    std::cout << *value << '\n';
  }
}
```

### Listing keys by prefix

Design keys with a prefix per group, then list a whole group in one call:

```cpp
store.set("user:2:name", "Maya");
store.set("user:1:name", "Ralph");
store.set("order:7", "pending");

for (const auto& key : store.keysWithPrefix("user:")) {
  std::cout << key << '\n';  // user:1:name, then user:2:name (sorted)
}
```

End the prefix with the separator (`"user:1:"`, not `"user:1"`), otherwise `user:1` would also match `user:10`, `user:12`, and so on.

### One interface, two stores

Both stores implement `kvlite::StorageEngine`, so a function can accept either one:

```cpp
void fill(kvlite::StorageEngine& store) {
  store.set("city", "Beirut");  // works with MemoryStore and PersistentStore
}
```

## Project structure

```text
kvlite/
├── CMakeLists.txt              # project settings and options
├── cmake/                      # Dependencies, Warnings, Sanitizers, LTO, Coverage,
│                               # Tools (format, clang-tidy), Docs, Install, package config
├── configured/config.hpp.in    # template for kvlite/config.hpp (name + version)
├── include/kvlite/             # public headers
│   ├── storage_engine.hpp      # abstract interface for every store
│   ├── memory_store.hpp
│   ├── persistent_store.hpp
│   └── write_ahead_log.hpp
├── src/                        # library implementation (kvlite::core)
├── app/                        # command-line tool (kvlite)
├── tests/                      # Catch2 unit tests (kvlite_tests)
├── bench/                      # speed benchmark (kvlite_bench)
└── .github/workflows/ci.yml    # CI on Linux and Windows + sanitizers
```

## Limitations

KVLite shows how a storage engine works, but it is not a replacement for SQLite, RocksDB or LMDB:

- **Single process:** there is no file locking, so two programs must not open the same database at once.
- **Not thread-safe:** calls from several threads need external synchronization.
- **All data lives in memory:** the whole database is loaded into a hash map, so it must fit in RAM.
- **`flush` is not `fsync`:** data reaches the operating system immediately, but a sudden power loss can still drop the very last writes.
- **Text format:** keys and values cannot contain tabs or newlines.
- **Prefix listing scans every key:** `keysWithPrefix` checks the whole hash map, so it takes longer as the database grows (an ordered index would make it faster).

## Dependencies

Downloaded automatically with FetchContent, pinned to fixed versions:

| Library | Version | Used for |
| --- | --- | --- |
| [fmt](https://github.com/fmtlib/fmt) | 12.2.1 | Formatting output (app, benchmark) |
| [cxxopts](https://github.com/jarro2783/cxxopts) | 3.3.1 | Parsing command-line arguments (app) |
| [Catch2](https://github.com/catchorg/Catch2) | 3.16.1 | Unit tests (only when `KVLITE_BUILD_TESTS` is `ON`) |

The library itself (`kvlite::core`) has no dependencies beyond the C++17 standard library.

## License

MIT
