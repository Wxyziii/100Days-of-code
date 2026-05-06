# ============================================
# Main Application CMakeLists.txt
# ============================================

# Define the executable target
add_executable(mathapp
    main.cpp
)

# Link against our math library
target_link_libraries(mathapp
    PRIVATE
        MathLib::mathlib
)

# Set properties
set_target_properties(mathapp PROPERTIES
    OUTPUT_NAME mathapp
)

# Install the executable
install(TARGETS mathapp
    RUNTIME DESTINATION bin
)
