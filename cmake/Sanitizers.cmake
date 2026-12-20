set(SANITIZER_FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer)

function(kvlite_enable_sanitizers TARGET)
  if(NOT KVLITE_ENABLE_SANITIZERS)
    return()
  endif()

  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${TARGET} PRIVATE ${SANITIZER_FLAGS})
    target_link_options(${TARGET} PRIVATE ${SANITIZER_FLAGS})
  endif()
  
  
endfunction()
