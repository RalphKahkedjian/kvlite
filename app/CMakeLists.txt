add_executable(kvlite main.cpp)

kvlite_set_warnings(kvlite)

target_link_libraries(kvlite PRIVATE kvlite_core fmt::fmt cxxopts::cxxopts)