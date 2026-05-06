/**
 * Day 08: Nested Loops & Patterns
 * Create visual patterns with nested loops
 */

#include <iostream>
#include <iomanip>

int main() {
    std::cout << "=== Day 08: Nested Loops & Patterns ===\n\n";

    // ============================================
    // TODO 1: Rectangle of stars
    // Create a 5x10 rectangle of '*' characters
    // Outer loop: rows (5)
    // Inner loop: columns (10)
    // Expected:
    // **********
    // **********
    // **********
    // **********
    // **********
    // ============================================
    
    std::cout << "--- Rectangle (5x10) ---\n";
    // YOUR CODE HERE
    for (int row = 1; row <= 5; ++row) {
        for(int col = 1; col <= 10; ++col) {
            std::cout << "*";
        }
    }
    std::cout << "\n";

    // ============================================
    // TODO 2: Right Triangle
    // Create a right triangle with 5 rows:
    // *
    // **
    // ***
    // ****
    // *****
    // Hint: inner loop runs from 1 to current row number
    // ============================================
    
    std::cout << "--- Right Triangle ---\n";
    // YOUR CODE HERE
    for(int row = 1; row <= 5; ++row) {
        for(int col = 1; col <= row; ++col) {
            std::cout << "*";
        }
        std::cout << "\n"; // Move to next line after each row
    }
    std::cout << "\n";

    // ============================================
    // TODO 3: Inverted Triangle
    // Create an inverted triangle with 5 rows:
    // *****
    // ****
    // ***
    // **
    // *
    // Hint: inner loop count decreases each row
    // ============================================
    
    std::cout << "--- Inverted Triangle ---\n";
    // YOUR CODE HERE
    for(int row = 5; row >= 1; --row) {
        for(int col = 1; col <= row; ++col) {
            std::cout << "*";
        }
        std::cout << "\n"; // Move to next line after each row
    }
    std::cout << "\n";

    // ============================================
    // TODO 4: Number Pyramid
    // Create this pattern:
    // 1
    // 12
    // 123
    // 1234
    // 12345
    // Hint: inner loop prints numbers 1 to row number
    // ============================================
    
    std::cout << "--- Number Pyramid ---\n";
    // YOUR CODE HERE
    for(int row = 1; row <= 5; ++row) {
        for(int col = 1; col <= row; ++col) {
            std::cout << col; // Print the current column number
        }
        std::cout << "\n"; // Move to next line after each row
    }
    std::cout << "\n";

    // ============================================
    // TODO 5: Multiplication Table (10x10)
    // Create a formatted multiplication table
    // Use std::setw(4) for alignment
    // Expected format:
    //    1   2   3   4 ...
    //    2   4   6   8 ...
    //    3   6   9  12 ...
    // ============================================
    
    std::cout << "--- Multiplication Table ---\n";
    // YOUR CODE HERE
    for (int row = 1; row <= 10; ++row) {
        for (int col = 1; col <= 10; ++col) {
            std::cout << std::setw(4) << row * col << " ";
        }
    }
    
    std::cout << "\n";
    std::cout << "Day 08 Complete! 🎉\n";
    
    return 0;
}
