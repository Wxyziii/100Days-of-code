cmake_minimum_required(VERSION 3.16)
project(Day01_HelloCpp VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable warnings for better learning
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Add executable
add_executable(hello_cpp src/main.cpp)

# Include directory (for future header files)
target_include_directories(hello_cpp PRIVATE ${CMAKE_SOURCE_DIR}/include)
