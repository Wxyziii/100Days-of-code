cmake_minimum_required(VERSION 3.16)
project(Day03_MathOps VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(math_ops src/main.cpp)
target_include_directories(math_ops PRIVATE ${CMAKE_SOURCE_DIR}/include)
