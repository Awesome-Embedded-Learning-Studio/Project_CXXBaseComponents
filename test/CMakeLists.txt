find_package(GTest CONFIG QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)

    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE)

    FetchContent_MakeAvailable(googletest)
endif()

set(AEX_TEST_SOURCES
    runtimes/runtimes_test.cpp
    debug/source_location_test.cpp)

set(AEX_TEST_LIBRARIES aex::core)

if(TARGET aex::host)
    list(APPEND AEX_TEST_SOURCES
        runtimes/check_test.cpp
        support/host_bindings.cpp)
    list(APPEND AEX_TEST_LIBRARIES aex::host)
endif()

add_executable(aex_tests ${AEX_TEST_SOURCES})
target_link_libraries(aex_tests PRIVATE ${AEX_TEST_LIBRARIES} GTest::gtest_main)
aex_set_warnings(aex_tests)

include(GoogleTest)
gtest_discover_tests(aex_tests)

add_executable(aex_source_location_fallback
    debug/source_location_fallback_test.cpp)
target_link_libraries(aex_source_location_fallback PRIVATE aex::core)
target_compile_definitions(aex_source_location_fallback PRIVATE AEX_HAS_SOURCE_LOCATION=0)
aex_set_warnings(aex_source_location_fallback)

add_test(NAME SourceLocation.Fallback COMMAND aex_source_location_fallback)

if(TARGET aex::host)
    # These consumers are built by CTest only. The missing-binding target must
    # fail to link, so it cannot participate in the default build.
    add_executable(aex_host_binding_missing EXCLUDE_FROM_ALL
        hosts/host_binding_link_probe.cpp)
    target_link_libraries(aex_host_binding_missing PRIVATE aex::host)
    aex_set_warnings(aex_host_binding_missing)

    add_executable(aex_host_binding_supplied EXCLUDE_FROM_ALL
        hosts/host_binding_link_probe.cpp
        support/host_bindings.cpp)
    target_link_libraries(aex_host_binding_supplied PRIVATE aex::host)
    aex_set_warnings(aex_host_binding_supplied)

    add_test(NAME HostBindings.RequiresPlatformDefinition
        COMMAND ${CMAKE_COMMAND}
            "-DAEX_TEST_BINARY_DIR=${CMAKE_BINARY_DIR}"
            "-DAEX_TEST_CONFIG=$<CONFIG>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/hosts/check_binding_link.cmake")
    set_tests_properties(HostBindings.RequiresPlatformDefinition PROPERTIES RUN_SERIAL TRUE)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_executable(aex_noexceptions_smoke
        freestanding/noexceptions_smoke.cpp)
    target_link_libraries(aex_noexceptions_smoke PRIVATE aex::core)
    target_compile_options(aex_noexceptions_smoke PRIVATE -fno-exceptions -fno-rtti)
    aex_set_warnings(aex_noexceptions_smoke)
    add_test(NAME Runtimes.NoExceptions COMMAND aex_noexceptions_smoke)

    add_executable(aex_freestanding_smoke
        freestanding/freestanding_smoke.cpp)
    target_link_libraries(aex_freestanding_smoke PRIVATE aex::core)
    target_compile_options(aex_freestanding_smoke PRIVATE
        -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics)
    aex_set_warnings(aex_freestanding_smoke)
    add_test(NAME Runtimes.Freestanding COMMAND aex_freestanding_smoke)
endif()
