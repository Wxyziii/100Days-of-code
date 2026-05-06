cmake_minimum_required(VERSION 3.16)
project(Day02_DataTypes VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(data_types src/main.cpp)
target_include_directories(data_types PRIVATE ${CMAKE_SOURCE_DIR}/include)
