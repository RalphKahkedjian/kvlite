list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(kvlite_tests 
  test_memory_store.cpp 
  test_persistent_store.cpp
  test_storage_engine.cpp
  test_write_ahead_log.cpp
)

kvlite_set_warnings(kvlite_tests)
kvlite_enable_sanitizers(kvlite_tests)
kvlite_enable_coverage(kvlite_tests)

target_link_libraries(kvlite_tests PRIVATE kvlite_core Catch2::Catch2WithMain)

catch_discover_tests(kvlite_tests)