cmake_minimum_required(VERSION 3.16)

# aex — Awesome Embedded Studio's lightweight, Qt-free C++ extension library.
# Header-only foundation utilities (expected, scope_guard, weak_ptr, singleton,
# factory, lockfree, hash, policy_chain, indexed_vector, span, macro, helpers).
#
# Usable three ways:
#   1. add_subdirectory()        — as a submodule / nested project (CFDesktop)
#   2. find_package(aex)         — after `cmake --install` (exports aex::aex)
#   3. copy include/aex/ headers — drop-in for resource-constrained targets
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(aex VERSION 0.1.0 LANGUAGES CXX C)
    set(AEX_MASTER_PROJECT ON)
else()
    set(AEX_MASTER_PROJECT OFF)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AEX_BUILD_TESTS    "Build aex unit tests"    ${AEX_MASTER_PROJECT})
option(AEX_BUILD_EXAMPLES "Build aex examples"      ${AEX_MASTER_PROJECT})
option(AEX_INSTALL        "Generate aex install/export rules" ${AEX_MASTER_PROJECT})

# ---- Header-only foundation library (zero Qt, zero compiled sources) ----
add_library(aex INTERFACE)
add_library(aex::aex ALIAS aex)

target_include_directories(aex INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(AEX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

if(AEX_BUILD_EXAMPLES)
    add_subdirectory(example)
endif()

# ---- Install / export so consumers may find_package(aex) ----
if(AEX_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    install(DIRECTORY include/aex DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    install(TARGETS aex
        EXPORT aexTargets
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
    install(EXPORT aexTargets
        FILE aexTargets.cmake
        NAMESPACE aex::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aex)

    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/aexConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfig.cmake"
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aex)
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion)
    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aex)
endif()
