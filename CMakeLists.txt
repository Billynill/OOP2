cmake_minimum_required(VERSION 3.16)
project(OOP2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(binary_lib
        Binary.cpp
        Binary.hpp
)
target_include_directories(binary_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(demo
        main.cpp
)
target_link_libraries(demo PRIVATE binary_lib)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tests_bin
        tests.cpp
)
target_link_libraries(tests_bin PRIVATE binary_lib gtest gtest_main)
# Добавьте эту строку:
target_include_directories(tests_bin PRIVATE ${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

add_test(NAME binary_tests COMMAND tests_bin)