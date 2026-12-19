cmake_minimum_required(VERSION 3.24)

project(Dice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(DiceLibrary src/dice.cpp src/rng.cpp)
target_include_directories(DiceLibrary PUBLIC headers)

add_executable(Dice src/main.cpp)
target_link_libraries(Dice PRIVATE DiceLibrary)

if(MSVC)
    target_compile_options(DiceLibrary PRIVATE /W4 /utf-8)
    target_compile_options(Dice PRIVATE /W4 /utf-8)
else()
    target_compile_options(DiceLibrary PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Dice PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(DiceTests tests/dice_test.cpp)
    target_link_libraries(DiceTests PRIVATE DiceLibrary GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(DiceTests)
endif()
