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

FetchContent_MakeAvailable(
  fmt
  cxxopts
)