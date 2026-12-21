# CMake generated Testfile for 
# Source directory: /home/davis/CAD_Project
# Build directory: /home/davis/CAD_Project/build-coverage
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
include("/home/davis/CAD_Project/build-coverage/tests_runner[1]_include.cmake")
add_test(websocket_integration "/usr/bin/node" "/home/davis/CAD_Project/client/integration_test.js" "/home/davis/CAD_Project/build-coverage/server" "/home/davis/CAD_Project/client/integration_scenarios.json")
set_tests_properties(websocket_integration PROPERTIES  TIMEOUT "90" _BACKTRACE_TRIPLES "/home/davis/CAD_Project/CMakeLists.txt;82;add_test;/home/davis/CAD_Project/CMakeLists.txt;0;")
