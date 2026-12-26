# Tests, built on their own so the main build is unchanged:
#   cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.14)
project(QubitTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_executable(test_qubit test_qubit.cpp ${ROOT}/Qubit.cpp)
target_include_directories(test_qubit PRIVATE ${ROOT})
add_test(NAME test_qubit COMMAND test_qubit)
