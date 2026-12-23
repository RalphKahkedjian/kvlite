add_executable(kvlite main.cpp)

kvlite_set_warnings(kvlite)
kvlite_enable_sanitizers(kvlite)
kvlite_enable_lto(kvlite)
kvlite_enable_clang_tidy(kvlite)
kvlite_enable_coverage(kvlite)

target_link_libraries(kvlite PRIVATE kvlite_core fmt::fmt cxxopts::cxxopts)