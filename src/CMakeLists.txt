add_library(kvlite_core STATIC
  memory_store.cpp
  persistent_store.cpp
  write_ahead_log.cpp
)

set_target_properties(kvlite_core PROPERTIES EXPORT_NAME core)
add_library(kvlite::core ALIAS kvlite_core)

kvlite_set_warnings(kvlite_core)
kvlite_enable_sanitizers(kvlite_core)
kvlite_enable_lto(kvlite_core)
kvlite_enable_clang_tidy(kvlite_core)
kvlite_enable_coverage(kvlite_core)

target_include_directories(kvlite_core PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/configured/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(kvlite_core PUBLIC cxx_std_17)
