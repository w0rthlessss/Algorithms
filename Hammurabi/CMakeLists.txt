cmake_minimum_required(VERSION 3.10.0)
project(Hammurabi VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Hammurabi src/main.cpp src/round.cpp src/rng.cpp)
target_compile_features(Hammurabi PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(Hammurabi PRIVATE /utf-8)
endif()

