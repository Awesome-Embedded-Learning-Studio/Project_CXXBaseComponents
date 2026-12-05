# aex foundation unit tests. Each links the header-only aex::aex + gtest_main.
set(AEX_BASE_TESTS
    expected/expected_test.cpp
    hash/constexpr_fnv1a_test.cpp
    indexed_vector/indexed_vector_test.cpp
    lockfree/mpsc_queue_test.cpp
    policy_chain/policy_chain_test.cpp
    scope_guard/scope_guard_test.cpp
    weak_ptr/weak_ptr_test.cpp
)

foreach(_src IN LISTS AEX_BASE_TESTS)
    get_filename_component(_name ${_src} NAME_WE)
    add_executable(${_name} ${_src})
    target_link_libraries(${_name} PRIVATE aex::aex GTest::gtest_main)
    target_compile_features(${_name} PRIVATE cxx_std_23)
    gtest_discover_tests(${_name})
endforeach()
