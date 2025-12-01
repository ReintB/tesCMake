cmake_minimum_required(VERSION 3.10.0)
project(cobaCMae VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build calculator core as a library
add_library(calc STATIC src/calculator.cpp)
target_include_directories(calc PUBLIC ${CMAKE_SOURCE_DIR}/src)

# GUI executable (WIN32 subsystem -> no console window when launching on Windows)
add_executable(cobaCMae WIN32 main.cpp)
target_link_libraries(cobaCMae PRIVATE calc)

# Small test program (no external test framework) hooked into CTest
add_executable(calculator_test tests/calculator_test.cpp)
target_link_libraries(calculator_test PRIVATE calc)

include(CTest)
enable_testing()
add_test(NAME calculator_test COMMAND calculator_test)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
