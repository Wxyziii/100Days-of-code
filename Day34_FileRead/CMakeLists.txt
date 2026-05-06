cmake_minimum_required(VERSION 3.10)
project(Day34_FileRead VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME} src/main.cpp)

# Enable warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copy sample data files to build directory
configure_file(${CMAKE_SOURCE_DIR}/src/sample.txt ${CMAKE_BINARY_DIR}/sample.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/src/students.csv ${CMAKE_BINARY_DIR}/students.csv COPYONLY)
