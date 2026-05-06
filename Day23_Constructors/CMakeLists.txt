cmake_minimum_required(VERSION 3.16)
project(Day23_Constructors VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(constructors src/main.cpp)
target_include_directories(constructors PRIVATE ${CMAKE_SOURCE_DIR}/include)
