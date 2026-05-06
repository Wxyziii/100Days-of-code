cmake_minimum_required(VERSION 3.16)
project(Day100_Capstone VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Main executable
add_executable(minidb src/main.cpp)

# Compiler warnings
if(MSVC)
    target_compile_options(minidb PRIVATE /W4)
else()
    target_compile_options(minidb PRIVATE -Wall -Wextra -Wpedantic)
endif()
