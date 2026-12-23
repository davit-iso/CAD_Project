file(GLOB_RECURSE gcda_files "${BUILD_DIRECTORY}/*.gcda")
file(REMOVE ${gcda_files})

set(test_result 0)

if(COVERAGE_MODE STREQUAL "gtest" OR COVERAGE_MODE STREQUAL "both")
    execute_process(
        COMMAND "${TEST_RUNNER}" --gtest_color=yes
        RESULT_VARIABLE test_result
    )
endif()

if(COVERAGE_MODE STREQUAL "integration" OR COVERAGE_MODE STREQUAL "both")
    execute_process(
        COMMAND "${CTEST_EXECUTABLE}"
            --test-dir "${BUILD_DIRECTORY}"
            -R "^websocket_integration$"
            --output-on-failure
        RESULT_VARIABLE integration_result
    )
    if(integration_result AND NOT integration_result EQUAL 0)
        set(test_result ${integration_result})
    endif()
endif()

if(test_result AND NOT test_result EQUAL 0)
    message(STATUS "Tests reported failures; generating coverage anyway")
endif()

if(COVERAGE_MODE STREQUAL "gtest")
    set(REPORT_DIR "${COVERAGE_DIR}/gtest")
elseif(COVERAGE_MODE STREQUAL "integration")
    set(REPORT_DIR "${COVERAGE_DIR}/integration")
elseif(COVERAGE_MODE STREQUAL "both")
    set(REPORT_DIR "${COVERAGE_DIR}/all")
else()
    message(FATAL_ERROR "Unknown coverage mode: ${COVERAGE_MODE}")
endif()

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${REPORT_DIR}"
)

execute_process(
    COMMAND "${GCOVR_EXECUTABLE}"
        --root ".."
        --object-directory "CMakeFiles/project_lib.dir"
        --html-details "${REPORT_DIR}/index.html"
        --xml-pretty --xml "${REPORT_DIR}/coverage.xml"
        --print-summary
    RESULT_VARIABLE gcovr_result
    WORKING_DIRECTORY "${BUILD_DIRECTORY}"
)

if(NOT gcovr_result EQUAL 0)
    message(FATAL_ERROR "gcovr failed with exit code ${gcovr_result}")
endif()
