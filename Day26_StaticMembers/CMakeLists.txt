cmake_minimum_required(VERSION 3.16)
project(Day26_StaticMembers VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(static_members src/main.cpp)
target_include_directories(static_members PRIVATE ${CMAKE_SOURCE_DIR}/include)
