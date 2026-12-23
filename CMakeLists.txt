cmake_minimum_required(VERSION 3.16)

project(CAD_Project LANGUAGES CXX)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable gcovr code coverage" OFF)
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(FATAL_ERROR "AddressSanitizer is supported only with GCC or Clang")
    endif()

    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

if(ENABLE_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(FATAL_ERROR "Code coverage is supported only with GCC or Clang")
    endif()

    find_program(GCOVR_EXECUTABLE gcovr)
    if(NOT GCOVR_EXECUTABLE)
        message(FATAL_ERROR
            "gcovr was not found. Install it (for example: pip install gcovr)"
        )
    endif()

    add_compile_options(-O0 -g --coverage)
    add_link_options(--coverage)
endif()

find_package(Boost REQUIRED)
find_package(Threads REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/sources/*.cpp"
)
list(FILTER PROJECT_SOURCES EXCLUDE REGEX "/main\\.cpp$")

add_library(project_lib STATIC ${PROJECT_SOURCES})
target_include_directories(project_lib PUBLIC
    "${PROJECT_SOURCE_DIR}/headers"
)
target_link_libraries(project_lib PUBLIC
    Boost::headers
    Threads::Threads
    nlohmann_json::nlohmann_json
)
target_compile_options(project_lib PRIVATE -Wall -Wextra)

add_executable(server sources/main.cpp)
target_link_libraries(server PRIVATE project_lib)

enable_testing()
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/tests/*.cpp"
)

add_executable(tests_runner ${TEST_SOURCES})
target_link_libraries(tests_runner PRIVATE
    project_lib
    GTest::gtest
    GTest::gtest_main
    Threads::Threads
)
target_compile_options(tests_runner PRIVATE -Wall -Wextra)

add_custom_target(run_tests
    COMMAND $<TARGET_FILE:tests_runner> --gtest_color=yes
    DEPENDS tests_runner
    USES_TERMINAL
)

include(GoogleTest)
gtest_discover_tests(tests_runner
    EXTRA_ARGS --gtest_color=yes
)

find_program(NODE_EXECUTABLE NAMES node nodejs)
if(NODE_EXECUTABLE)
    add_test(
        NAME websocket_integration
        COMMAND ${NODE_EXECUTABLE}
            "${PROJECT_SOURCE_DIR}/client/integration_test.js"
            "$<TARGET_FILE:server>"
            "${PROJECT_SOURCE_DIR}/client/integration_scenarios.json"
    )
    set_tests_properties(websocket_integration PROPERTIES TIMEOUT 90)
else()
    message(STATUS "Node.js not found; WebSocket integration test will not be registered")
endif()

if(ENABLE_COVERAGE)
    set(COVERAGE_COMMON_ARGUMENTS
        -DGCOVR_EXECUTABLE=${GCOVR_EXECUTABLE}
        -DPROJECT_SOURCE_DIR=${PROJECT_SOURCE_DIR}
        -DOBJECT_DIRECTORY=CMakeFiles/project_lib.dir
        -DBUILD_DIRECTORY=${CMAKE_BINARY_DIR}
        -DCOVERAGE_DIR=${CMAKE_BINARY_DIR}/coverage
        -P ${PROJECT_SOURCE_DIR}/cmake/generate_coverage.cmake
    )

    add_custom_target(coverage-gtest
        COMMAND ${CMAKE_COMMAND}
            -DTEST_RUNNER=$<TARGET_FILE:tests_runner>
            -DCOVERAGE_MODE=gtest
            ${COVERAGE_COMMON_ARGUMENTS}
        DEPENDS tests_runner
        COMMENT "Running GTests and generating gcovr coverage"
        USES_TERMINAL
    )

    if(NODE_EXECUTABLE)
        add_custom_target(coverage-integration
            COMMAND ${CMAKE_COMMAND}
                -DCTEST_EXECUTABLE=${CMAKE_CTEST_COMMAND}
                -DCOVERAGE_MODE=integration
                ${COVERAGE_COMMON_ARGUMENTS}
            DEPENDS server
            COMMENT "Running integration scenarios and generating gcovr coverage"
            USES_TERMINAL
        )

        add_custom_target(coverage-all
            COMMAND ${CMAKE_COMMAND}
                -DTEST_RUNNER=$<TARGET_FILE:tests_runner>
                -DCTEST_EXECUTABLE=${CMAKE_CTEST_COMMAND}
                -DCOVERAGE_MODE=both
                ${COVERAGE_COMMON_ARGUMENTS}
            DEPENDS tests_runner server
            COMMENT "Running GTests and integration scenarios, then generating gcovr coverage"
            USES_TERMINAL
        )
    endif()

    add_custom_target(coverage DEPENDS coverage-gtest)
endif()
