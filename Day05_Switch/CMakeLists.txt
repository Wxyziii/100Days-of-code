cmake_minimum_required(VERSION 3.16)
project(Day05_Switch VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(switch_demo src/main.cpp)
target_include_directories(switch_demo PRIVATE ${CMAKE_SOURCE_DIR}/include)
