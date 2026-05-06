/**
 * Day 14: 2D Arrays
 * Work with matrices and tables
 */

#include <iostream>
#include <iomanip>

const int ROWS = 3;
const int COLS = 4;

// ============================================
// TODO 1: Implement printMatrix()
// Print 2D array in matrix format with alignment
// Use std::setw(4) for nice formatting
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 2: Implement sumMatrix()
// Returns sum of all elements in 2D array
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement rowSums() and colSums()
// Calculate and print sum of each row
// Calculate and print sum of each column
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Implement transposeMatrix()
// Swap rows and columns
// Original[i][j] becomes Transposed[j][i]
// Note: Result has swapped dimensions
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 5: Implement addMatrices()
// Add two matrices element by element
// result[i][j] = a[i][j] + b[i][j]
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 14: 2D Arrays ===\n\n";

    int matrix[ROWS][COLS] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    // Test Task 1
    std::cout << "--- Task 1: printMatrix() ---\n";
    // YOUR CODE: Print the matrix
    
    std::cout << "\n";

    // Test Task 2
    std::cout << "--- Task 2: sumMatrix() ---\n";
    // YOUR CODE: Print total sum (should be 78)
    
    std::cout << "\n";

    // Test Task 3
    std::cout << "--- Task 3: Row & Column Sums ---\n";
    // YOUR CODE: Print row sums and column sums
    
    std::cout << "\n";

    // Test Task 4
    std::cout << "--- Task 4: Transpose ---\n";
    // YOUR CODE: Transpose and print (4x3 result)
    
    std::cout << "\n";

    // Test Task 5
    std::cout << "--- Task 5: Matrix Addition ---\n";
    int matrixB[ROWS][COLS] = {
        {1, 1, 1, 1},
        {2, 2, 2, 2},
        {3, 3, 3, 3}
    };
    // YOUR CODE: Add matrices and print result
    
    std::cout << "\n";
    std::cout << "Day 14 Complete! 🎉\n";
    
    return 0;
}
