include(FetchContent)

FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        12.2.1
  GIT_SHALLOW    TRUE
)

FetchContent_Declare(
  cxxopts
  GIT_REPOSITORY https://github.com/jarro2783/cxxopts
  GIT_TAG        v3.3.1
  GIT_SHALLOW    TRUE
)

if (KVLITE_BUILD_TESTS)
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2
    GIT_TAG        v3.16.1
    GIT_SHALLOW    TRUE 
  )
  FetchContent_MakeAvailable(
    Catch2
  )
endif()

FetchContent_MakeAvailable(
  fmt
  cxxopts
)