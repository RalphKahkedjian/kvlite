find_program(CLANG_FORMAT clang-format)

if(CLANG_FORMAT)
  file(GLOB_RECURSE KVLITE_FORMAT_FILES
    ${PROJECT_SOURCE_DIR}/include/*.hpp
    ${PROJECT_SOURCE_DIR}/src/*.cpp
    ${PROJECT_SOURCE_DIR}/app/*.cpp
    ${PROJECT_SOURCE_DIR}/tests/*.cpp
    ${PROJECT_SOURCE_DIR}/tests/*.hpp
    ${PROJECT_SOURCE_DIR}/bench/*.cpp
  )
  add_custom_target(format
    COMMAND ${CLANG_FORMAT} -i ${KVLITE_FORMAT_FILES}
    COMMENT "Formatting source files with clang-format")
endif()



