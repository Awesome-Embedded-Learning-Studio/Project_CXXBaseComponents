# Check the same consumer with and without a platform definition. Build the
# supplied variant first so compiler errors cannot masquerade as missing symbols.
set(build_command "${CMAKE_COMMAND}" --build "${AEX_TEST_BINARY_DIR}")
if(NOT "${AEX_TEST_CONFIG}" STREQUAL "")
    list(APPEND build_command --config "${AEX_TEST_CONFIG}")
endif()

execute_process(
    COMMAND ${build_command} --target aex_host_binding_supplied
    RESULT_VARIABLE supplied_result
    OUTPUT_VARIABLE supplied_output
    ERROR_VARIABLE supplied_error)
if(NOT "${supplied_result}" STREQUAL "0")
    message(FATAL_ERROR
        "Consumer with a platform binding failed to build:\n${supplied_output}\n${supplied_error}")
endif()

execute_process(
    COMMAND ${build_command} --target aex_host_binding_missing
    RESULT_VARIABLE missing_result
    OUTPUT_VARIABLE missing_output
    ERROR_VARIABLE missing_error)
if("${missing_result}" STREQUAL "0")
    message(FATAL_ERROR "Consumer linked without a platform binding")
endif()
if(NOT "${missing_output}\n${missing_error}" MATCHES "AssertionFailed")
    message(FATAL_ERROR
        "Consumer failed for an unexpected reason:\n${missing_output}\n${missing_error}")
endif()
