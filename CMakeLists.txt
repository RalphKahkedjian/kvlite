cmake_minimum_required(VERSION 3.22)

project(KVLite VERSION 0.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

option(KVLITE_BUILD_APP "Build the kvlite command-line app" ON)
option(KVLITE_BUILD_TESTS "Enable a Unit Testing build" ON)
option(KVLITE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(KVLITE_ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(KVLITE_ENABLE_LTO "Enable link-time optimization (LTO/IPO) for faster binaries" OFF)
option(KVLITE_BUILD_BENCHMARKS "Build the speed benchmark" OFF)
option(KVLITE_ENABLE_CLANG_TIDY "Run clang-tidy on the code while compiling" OFF)
option(KVLITE_ENABLE_COVERAGE "Build with one code coverage instrumentation" OFF)

include(Dependencies)
include(Warnings)
include(Sanitizers)
include(LTO)
include(Tools)
include(Coverage)

add_subdirectory(configured)
add_subdirectory(src)

if(KVLITE_BUILD_TESTS)
  include (CTest)
  add_subdirectory(tests)
endif()

if(KVLITE_BUILD_APP)
  add_subdirectory(app)
endif()

if(KVLITE_BUILD_BENCHMARKS)
  add_subdirectory(bench)
endif()


