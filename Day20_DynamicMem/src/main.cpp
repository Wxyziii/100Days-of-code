/**
 * Day 20: Dynamic Memory (new/delete)
 * Manual heap memory management
 */

#include <iostream>

int main() {
    std::cout << "=== Day 20: Dynamic Memory ===\n\n";

    // ============================================
    // TODO 1: Single dynamic allocation
    // 1. Allocate single int with new
    // 2. Assign value 42
    // 3. Print the value
    // 4. Delete the memory
    // 5. Set pointer to nullptr
    // ============================================
    
    std::cout << "--- Task 1: Single Allocation ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 2: Dynamic array
    // 1. Ask for array size (use size = 5 for testing)
    // 2. Allocate array with new[]
    // 3. Fill with values 1, 2, 3, 4, 5
    // 4. Print the array
    // 5. Delete with delete[]
    // ============================================
    
    std::cout << "--- Task 2: Dynamic Array ---\n";
    int size = 5;
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Resize array
    // 1. Start with array of 5 elements: {1,2,3,4,5}
    // 2. "Resize" to 8 elements:
    //    - Allocate new array of size 8
    //    - Copy old elements
    //    - Delete old array
    //    - Add new elements 6, 7, 8
    // 3. Print result
    // 4. Clean up
    // ============================================
    
    std::cout << "--- Task 3: Resize Array ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Dynamic 2D array
    // Create a 3x4 matrix dynamically:
    // 1. Allocate array of int* (rows)
    // 2. For each row, allocate array of int (cols)
    // 3. Fill with values (row*4 + col)
    // 4. Print as matrix
    // 5. Delete properly (rows first, then outer array)
    // ============================================
    
    std::cout << "--- Task 4: Dynamic 2D Array ---\n";
    int rows = 3, cols = 4;
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Demonstrate cleanup pattern
    // Show the safe pattern:
    // 1. Create pointer initialized to nullptr
    // 2. Allocate
    // 3. Use
    // 4. Delete
    // 5. Set to nullptr
    // 6. Check before use
    // ============================================
    
    std::cout << "--- Task 5: Safe Cleanup ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";
    std::cout << "Day 20 Complete! 🎉\n";
    std::cout << "Phase 1 (Foundations) Complete! 🏆\n";
    
    return 0;
}
