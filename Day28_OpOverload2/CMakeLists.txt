cmake_minimum_required(VERSION 3.16)
project(Day28_OpOverload2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(op_overload2 src/main.cpp)
target_include_directories(op_overload2 PRIVATE ${CMAKE_SOURCE_DIR}/include)
