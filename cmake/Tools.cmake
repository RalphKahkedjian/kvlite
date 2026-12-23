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

function(kvlite_enable_clang_tidy TARGET)
  if(NOT KVLITE_ENABLE_CLANG_TIDY)
    return()
  endif()

  find_program(CLANG_TIDY clang-tidy)
  if(CLANG_TIDY)
    set_target_properties(${TARGET} PROPERTIES CXX_CLANG_TIDY ${CLANG_TIDY})
  else()
    message(WARNING "clang-tidy was requested but not found")
  endif()
endfunction()