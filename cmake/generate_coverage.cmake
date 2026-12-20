execute_process(
    COMMAND "${TEST_RUNNER}" --gtest_color=yes
    RESULT_VARIABLE test_result
)

if(test_result AND NOT test_result EQUAL 0)
    message(STATUS "Tests reported failures; generating coverage anyway")
endif()

execute_process(
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${COVERAGE_DIR}"
)

execute_process(
    COMMAND "${GCOVR_EXECUTABLE}"
        --root ".."
        --object-directory "CMakeFiles/project_lib.dir"
        --html-details "${COVERAGE_DIR}/index.html"
        --xml-pretty --xml "${COVERAGE_DIR}/coverage.xml"
        --print-summary
    RESULT_VARIABLE gcovr_result
    WORKING_DIRECTORY "${BUILD_DIRECTORY}"
)

if(NOT gcovr_result EQUAL 0)
    message(FATAL_ERROR "gcovr failed with exit code ${gcovr_result}")
endif()
