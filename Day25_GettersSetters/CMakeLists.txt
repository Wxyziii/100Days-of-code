cmake_minimum_required(VERSION 3.16)
project(Day25_GettersSetters VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(getters_setters src/main.cpp)
target_include_directories(getters_setters PRIVATE ${CMAKE_SOURCE_DIR}/include)
