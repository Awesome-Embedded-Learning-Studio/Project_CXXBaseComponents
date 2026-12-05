cmake_minimum_required(VERSION 3.28)

project(aex
    VERSION 0.2.0
    DESCRIPTION "AELS Abseil-style C++ base library"
    LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(AEX_MASTER_PROJECT ON)
else()
    set(AEX_MASTER_PROJECT OFF)
endif()

option(AEX_BUILD_TESTS "Build aex tests" ${AEX_MASTER_PROJECT})
option(AEX_BUILD_EXAMPLES "Build aex examples" OFF)
option(AEX_BUILD_HOST "Build host bindings" ON)
option(AEX_INSTALL "Generate install and package files" ${AEX_MASTER_PROJECT})

# Repo-local warning baseline. Consumers keep their own flags.
function(aex_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Werror -Wundef)
    endif()
endfunction()

# ---- core: platform-independent headers ------------------------------------
add_library(aex_core INTERFACE)
add_library(aex::core ALIAS aex_core)
set_target_properties(aex_core PROPERTIES EXPORT_NAME core)
target_compile_features(aex_core INTERFACE cxx_std_23)
target_include_directories(aex_core INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

# ---- patterns: frozen v0.1.0 headers (expected, scope_guard, span, ...) -----
# The v0.1.0 headers live under include/v0.1.0/ so that their own
# `#include <aex/...>` paths and those of existing consumers keep working.
# They do not depend on aex::core; the two sets are API-incompatible and
# coexist only until v0.1.0 consumers have migrated.
add_library(aex_patterns INTERFACE)
add_library(aex::patterns ALIAS aex_patterns)
set_target_properties(aex_patterns PROPERTIES EXPORT_NAME patterns)
target_compile_features(aex_patterns INTERFACE cxx_std_23)
target_include_directories(aex_patterns INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/v0.1.0>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/aex/v0.1.0>)

# ---- aex::aex: compatibility umbrella --------------------------------------
add_library(aex_compat INTERFACE)
add_library(aex::aex ALIAS aex_compat)
set_target_properties(aex_compat PROPERTIES EXPORT_NAME aex)
target_link_libraries(aex_compat INTERFACE aex::core aex::patterns)

# ---- host: declarations implemented by the consuming platform ---------------
if(AEX_BUILD_HOST)
    # This target supplies usage requirements, not default binding definitions.
    add_library(aex_host INTERFACE)
    target_link_libraries(aex_host INTERFACE aex::core)

    add_library(aex::host ALIAS aex_host)
    set_target_properties(aex_host PROPERTIES EXPORT_NAME host)
endif()

# ---- tests / examples -------------------------------------------------------
if(AEX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

if(AEX_BUILD_EXAMPLES)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/example/CMakeLists.txt")
        add_subdirectory(example)
    else()
        message(STATUS "aex: AEX_BUILD_EXAMPLES is ON but example/ is empty")
    endif()
endif()

# ---- install ----------------------------------------------------------------
if(AEX_INSTALL)
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/aex"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        COMPONENT core
        PATTERN "hosts" EXCLUDE
        PATTERN "host" EXCLUDE
        PATTERN "runtimes/check.hpp" EXCLUDE)

    if(AEX_BUILD_HOST)
        foreach(host_dir hosts host)
            if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/include/aex/${host_dir}")
                install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/aex/${host_dir}"
                    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/aex"
                    COMPONENT host)
            endif()
        endforeach()

        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/include/aex/runtimes/check.hpp")
            install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/include/aex/runtimes/check.hpp"
                DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/aex/runtimes"
                COMPONENT host)
        endif()
    endif()

    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/v0.1.0/aex"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/aex/v0.1.0"
        COMPONENT core)

    install(TARGETS aex_core aex_patterns aex_compat
        EXPORT aexCoreTargets
        COMPONENT core
        INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

    install(EXPORT aexCoreTargets
        FILE aexCoreTargets.cmake
        NAMESPACE aex::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/aex"
        COMPONENT core)

    if(TARGET aex_host)
        install(TARGETS aex_host
            EXPORT aexHostTargets
            COMPONENT host
            INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

        install(EXPORT aexHostTargets
            FILE aexHostTargets.cmake
            NAMESPACE aex::
            DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/aex"
            COMPONENT host)
    endif()

    configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/aexConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfig.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/aex")

    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfigVersion.cmake"
        VERSION "${PROJECT_VERSION}"
        COMPATIBILITY SameMajorVersion)

    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/aexConfigVersion.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/aex"
        COMPONENT core)

    if(AEX_BUILD_HOST)
        install(FILES
            "${CMAKE_CURRENT_BINARY_DIR}/aexConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/aexConfigVersion.cmake"
            DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/aex"
            COMPONENT host)
    endif()
endif()
