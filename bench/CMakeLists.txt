add_executable(kvlite_bench bench_store.cpp)

target_link_libraries(kvlite_bench PRIVATE kvlite_core fmt::fmt)

kvlite_set_warnings(kvlite_bench)
kvlite_enable_lto(kvlite_bench)