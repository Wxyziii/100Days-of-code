/**
 * Day 13: Arrays - Fundamentals
 * Store and manipulate collections of data
 */

#include <iostream>

// ============================================
// TODO 1: Implement sumArray(int arr[], int size)
// Returns the sum of all elements
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 2: Implement findMinMax(int arr[], int size, int& min, int& max)
// Finds minimum and maximum values
// Use reference parameters to return both values
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement reverseArray(int arr[], int size)
// Reverses the array in place
// [1,2,3,4,5] becomes [5,4,3,2,1]
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Implement linearSearch(int arr[], int size, int target)
// Returns index of target if found, -1 otherwise
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 5: Implement copyArray(int source[], int dest[], int size)
// Copies all elements from source to dest
// ============================================

// YOUR CODE HERE


// Helper function to print array
void printArray(int arr[], int size) {
    std::cout << "[";
    for (int i = 0; i < size; i++) {
        std::cout << arr[i];
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

int main() {
    std::cout << "=== Day 13: Arrays - Fundamentals ===\n\n";

    int numbers[] = {64, 34, 25, 12, 22, 11, 90};
    int size = sizeof(numbers) / sizeof(numbers[0]);

    std::cout << "Original array: ";
    printArray(numbers, size);
    std::cout << "\n";

    // Test Task 1
    std::cout << "--- Task 1: sumArray() ---\n";
    // YOUR CODE: Calculate and print sum
    
    std::cout << "\n";

    // Test Task 2
    std::cout << "--- Task 2: findMinMax() ---\n";
    // YOUR CODE: Find and print min, max
    
    std::cout << "\n";

    // Test Task 3
    std::cout << "--- Task 3: reverseArray() ---\n";
    int toReverse[] = {1, 2, 3, 4, 5};
    // YOUR CODE: Reverse and print
    
    std::cout << "\n";

    // Test Task 4
    std::cout << "--- Task 4: linearSearch() ---\n";
    // YOUR CODE: Search for 25 (found) and 100 (not found)
    
    std::cout << "\n";

    // Test Task 5
    std::cout << "--- Task 5: copyArray() ---\n";
    int dest[7];
    // YOUR CODE: Copy numbers to dest and print
    
    std::cout << "\n";
    std::cout << "Day 13 Complete! 🎉\n";
    
    return 0;
}
