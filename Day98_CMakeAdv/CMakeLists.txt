# ============================================
# Day 98: Advanced CMake - Root CMakeLists.txt
# ============================================

cmake_minimum_required(VERSION 3.16)

# Project definition
project(Day98_CMakeAdv 
    VERSION 1.0.0
    DESCRIPTION "Advanced CMake demonstration project"
    LANGUAGES CXX
)

# ============================================
# Project-wide settings
# ============================================

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Position independent code (for shared libraries)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Add custom CMake modules path
list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

# ============================================
# Options
# ============================================

option(BUILD_SHARED_LIBS "Build shared libraries instead of static" OFF)
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_DOCS "Build documentation" OFF)
option(ENABLE_WARNINGS "Enable compiler warnings" ON)

# ============================================
# Compiler Warnings
# ============================================

if(ENABLE_WARNINGS)
    if(MSVC)
        add_compile_options(/W4 /WX-)
    else()
        add_compile_options(-Wall -Wextra -Wpedantic)
    endif()
endif()

# ============================================
# Find Dependencies
# ============================================

# TODO: Add find_package calls for external dependencies
# Example:
# find_package(Threads REQUIRED)
# find_package(Boost 1.70 COMPONENTS filesystem system)
# 
# if(Boost_FOUND)
#     message(STATUS "Found Boost: ${Boost_VERSION}")
# endif()

# ============================================
# Include Sub-directories
# ============================================

# The math library
add_subdirectory(src/mathlib)

# The main application
add_subdirectory(src/app)

# Tests (if enabled)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ============================================
# Installation Rules
# ============================================

# Install the library
install(TARGETS mathlib
    EXPORT MathLibTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

# Install headers
install(DIRECTORY include/mathlib
    DESTINATION include
)

# Generate and install CMake config files
install(EXPORT MathLibTargets
    FILE MathLibTargets.cmake
    NAMESPACE MathLib::
    DESTINATION lib/cmake/MathLib
)

# Create package config file
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/MathLibConfig.cmake.in
    ${CMAKE_BINARY_DIR}/MathLibConfig.cmake
    INSTALL_DESTINATION lib/cmake/MathLib
)

write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/MathLibConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_BINARY_DIR}/MathLibConfig.cmake
    ${CMAKE_BINARY_DIR}/MathLibConfigVersion.cmake
    DESTINATION lib/cmake/MathLib
)

# ============================================
# CPack Configuration (Packaging)
# ============================================

set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_VENDOR "100 Days of Code")
set(CPACK_RESOURCE_FILE_LICENSE ${CMAKE_SOURCE_DIR}/README.md)

# Platform-specific generators
if(WIN32)
    set(CPACK_GENERATOR "ZIP;NSIS")
else()
    set(CPACK_GENERATOR "TGZ;DEB")
endif()

include(CPack)

# ============================================
# Summary
# ============================================

message(STATUS "")
message(STATUS "======== Build Configuration ========")
message(STATUS "Project:       ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type:    ${CMAKE_BUILD_TYPE}")
message(STATUS "Shared libs:   ${BUILD_SHARED_LIBS}")
message(STATUS "Build tests:   ${BUILD_TESTS}")
message(STATUS "C++ Standard:  ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:      ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "=====================================")
message(STATUS "")
