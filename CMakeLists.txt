cmake_minimum_required(VERSION 3.16)

project(CAD_Project LANGUAGES CXX)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
    set_property(
        CACHE CMAKE_BUILD_TYPE
        PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel
    )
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
