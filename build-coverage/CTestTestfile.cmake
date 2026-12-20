# CMake generated Testfile for 
# Source directory: /home/davit/Desktop/projects/C++/CAD_Project
# Build directory: /home/davit/Desktop/projects/C++/CAD_Project/build-coverage
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
include("/home/davit/Desktop/projects/C++/CAD_Project/build-coverage/tests_runner[1]_include.cmake")
add_test(websocket_integration "/usr/bin/node" "/home/davit/Desktop/projects/C++/CAD_Project/client/integration_test.js" "/home/davit/Desktop/projects/C++/CAD_Project/build-coverage/server" "/home/davit/Desktop/projects/C++/CAD_Project/client/integration_scenarios.json")
set_tests_properties(websocket_integration PROPERTIES  TIMEOUT "90" _BACKTRACE_TRIPLES "/home/davit/Desktop/projects/C++/CAD_Project/CMakeLists.txt;82;add_test;/home/davit/Desktop/projects/C++/CAD_Project/CMakeLists.txt;0;")
