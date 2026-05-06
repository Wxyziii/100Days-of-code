/**
 * Day 18: Pointers & Arrays
 * The relationship between pointers and arrays
 */

#include <iostream>

// ============================================
// TODO 2: Implement sumArray using pointer arithmetic
// int sumArray(const int* arr, int size)
// Don't use arr[i] - use pointer arithmetic only
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement findElement using pointer
// const int* findElement(const int* arr, int size, int target)
// Returns pointer to element if found, nullptr otherwise
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Implement reverseArray using two pointers
// void reverseArray(int* arr, int size)
// Use front and back pointers
// ============================================

// YOUR CODE HERE


void printArray(const int* arr, int size) {
    std::cout << "[";
    for (int i = 0; i < size; i++) {
        std::cout << *(arr + i);
        if (i < size - 1) std::cout << ", ";
    }
    std::cout << "]\n";
}

int main() {
    std::cout << "=== Day 18: Pointers & Arrays ===\n\n";

    int numbers[] = {10, 20, 30, 40, 50};
    int size = 5;

    // ============================================
    // TODO 1: Traverse array using pointer
    // 1. Create pointer to first element
    // 2. Use pointer arithmetic to print each element
    // 3. Also print the address of each element
    // ============================================
    
    std::cout << "--- Task 1: Pointer Traversal ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // Test Task 2
    std::cout << "--- Task 2: Sum with Pointer ---\n";
    // YOUR CODE: Call sumArray and print result
    // Expected: 150
    
    std::cout << "\n";

    // Test Task 3
    std::cout << "--- Task 3: Find Element ---\n";
    // YOUR CODE: Find 30 (found) and 99 (not found)
    
    std::cout << "\n";

    // Test Task 4
    std::cout << "--- Task 4: Reverse Array ---\n";
    int toReverse[] = {1, 2, 3, 4, 5};
    // YOUR CODE: Reverse and print
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Demonstrate const with pointers
    // Show difference between:
    // const int* ptr (pointer to const int)
    // int* const ptr (const pointer to int)
    // ============================================
    
    std::cout << "--- Task 5: Const Pointers ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";
    std::cout << "Day 18 Complete! 🎉\n";
    
    return 0;
}
