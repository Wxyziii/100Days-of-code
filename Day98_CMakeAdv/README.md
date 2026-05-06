# Day 98: Advanced CMake

## Learning Objectives
- Understand CMake project structure for larger projects
- Learn to create and use CMake libraries
- Practice find_package for external dependencies
- Implement CTest for automated testing
- Configure installation and packaging

## Concepts Covered
- CMake targets (executables, libraries)
- Library types (STATIC, SHARED, INTERFACE)
- Target properties and visibility
- find_package and Config files
- CTest integration
- CPack for packaging
- Modern CMake practices

## Tasks

### Task 1: Multi-Target Project
Create a project with multiple targets:
- Static library for core functionality
- Shared library for plugins
- Multiple executables using libraries
- Proper target dependencies

### Task 2: External Dependencies
Use find_package to integrate dependencies:
- Find system libraries
- Use CONFIG and MODULE modes
- Handle optional dependencies
- Create FindXXX.cmake module

### Task 3: Testing with CTest
Integrate testing:
- Add test executables
- Register tests with add_test
- Configure test properties
- Generate test reports

### Task 4: Installation Rules
Configure installation:
- Install targets to appropriate directories
- Install headers
- Generate CMake config files
- Support different configurations

## Project Structure
```
Day98_CMakeAdv/
├── CMakeLists.txt          # Root CMake file
├── cmake/
│   └── FindMyLib.cmake     # Custom find module
├── include/
│   └── mathlib/
│       └── math.hpp
├── src/
│   ├── mathlib/
│   │   ├── CMakeLists.txt
│   │   └── math.cpp
│   └── app/
│       ├── CMakeLists.txt
│       └── main.cpp
└── tests/
    ├── CMakeLists.txt
    └── test_math.cpp
```

## Bonus Challenges
1. Add CPack configuration for installers
2. Create export sets for downstream projects
3. Add sanitizer options (ASan, UBSan)
4. Configure IDE generator settings

## Common Mistakes to Avoid
- Using include_directories instead of target_include_directories
- Forgetting target visibility (PUBLIC, PRIVATE, INTERFACE)
- Not using generator expressions where needed
- Hardcoding paths instead of using variables
- Not handling optional dependencies properly

## Expected Output
```
$ cmake -B build
-- The CXX compiler identification is MSVC 19.29
-- Configuring MathLib library
-- Found Threads: TRUE
-- Configuring done
-- Generating done

$ cmake --build build
[1/4] Building CXX object src/mathlib/math.cpp
[2/4] Linking CXX static library libmathlib.a
[3/4] Building CXX object src/app/main.cpp
[4/4] Linking CXX executable myapp

$ ctest --test-dir build
Test #1: MathTests .............. Passed
100% tests passed, 0 tests failed
```
