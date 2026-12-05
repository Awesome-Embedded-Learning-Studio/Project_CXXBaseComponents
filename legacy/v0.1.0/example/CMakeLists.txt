# aex examples — tiny standalone programs exercising the foundation headers.
add_executable(example_policy_chain example_policy_chain.cpp)
target_link_libraries(example_policy_chain PRIVATE aex::aex)
target_compile_features(example_policy_chain PRIVATE cxx_std_23)
