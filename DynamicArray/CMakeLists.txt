cmake_minimum_required(VERSION 3.24)

project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Array INTERFACE)

target_include_directories(Array INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)


add_executable(DynamicArray
    src/main.cpp
)

target_link_libraries(DynamicArray PRIVATE Array)

include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(ArrayTests
    tests/array_test.cpp
    tests/array_iterator_test.cpp
)

target_link_libraries(ArrayTests PRIVATE
    Array
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(ArrayTests)