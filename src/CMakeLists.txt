add_library(kvlite_core STATIC
  memory_store.cpp
  persistent_store.cpp
)

kvlite_set_warnings(kvlite_core)

target_include_directories(kvlite_core PUBLIC
${PROJECT_SOURCE_DIR}/include
${CMAKE_BINARY_DIR}/configured/include
)

