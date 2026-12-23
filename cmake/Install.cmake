include(GNUInstallDirs)

install(TARGETS kvlite_core EXPORT kvliteTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/kvlite DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT kvliteTargets
    NAMESPACE kvlite::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/kvlite)

install(FILES ${CMAKE_BINARY_DIR}/configured/include/kvlite/config.hpp DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/kvlite)

if(KVLITE_BUILD_APP)
  install(TARGETS kvlite RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()


include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${PROJECT_SOURCE_DIR}/cmake/kvliteConfig.cmake.in
    ${CMAKE_BINARY_DIR}/kvliteConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/kvlite)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/kvliteConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

install(FILES
    ${CMAKE_BINARY_DIR}/kvliteConfig.cmake
    ${CMAKE_BINARY_DIR}/kvliteConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/kvlite)
