# ============================================
# MathLib Library CMakeLists.txt
# ============================================

# Define the library target
add_library(mathlib
    math.cpp
)

# Alias for use as MathLib::mathlib
add_library(MathLib::mathlib ALIAS mathlib)

# Include directories
# PUBLIC: Available to library and consumers
# PRIVATE: Only available to library
# INTERFACE: Only available to consumers
target_include_directories(mathlib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Set target properties
set_target_properties(mathlib PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    OUTPUT_NAME mathlib
)

# Link dependencies (if any)
# target_link_libraries(mathlib
#     PUBLIC
#         SomePublicDependency
#     PRIVATE
#         SomePrivateDependency
# )

# Compile definitions
target_compile_definitions(mathlib
    PRIVATE
        MATHLIB_BUILD
    PUBLIC
        $<$<CONFIG:Debug>:MATHLIB_DEBUG>
)
