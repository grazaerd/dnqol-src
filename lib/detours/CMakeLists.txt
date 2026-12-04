cmake_minimum_required(VERSION 3.5)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(detours)

add_library(detours STATIC
            detours.cpp
            disasm.cpp
            modules.cpp)