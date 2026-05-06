# ============================================
# Tests CMakeLists.txt
# ============================================

# Create test executable
add_executable(math_tests
    test_math.cpp
)

# Link against math library
target_link_libraries(math_tests
    PRIVATE
        MathLib::mathlib
)

# Include test framework header
target_include_directories(math_tests
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

# ============================================
# Register tests with CTest
# ============================================

# Add test
add_test(
    NAME MathLibTests
    COMMAND math_tests
)

# Set test properties
set_tests_properties(MathLibTests PROPERTIES
    TIMEOUT 30
    LABELS "unit"
)

# Alternative: Add individual tests
# add_test(NAME Factorial COMMAND math_tests --filter=Factorial)
# add_test(NAME Statistics COMMAND math_tests --filter=Statistics)
