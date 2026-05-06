cmake_minimum_required(VERSION 3.16)
project(Day06_WhileLoops VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(while_loops src/main.cpp)
target_include_directories(while_loops PRIVATE ${CMAKE_SOURCE_DIR}/include)
