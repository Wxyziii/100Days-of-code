/**
 * Day 17: Pointers - Introduction
 * Memory addresses and pointer basics
 */

#include <iostream>

// ============================================
// TODO 5: Implement swap using pointers
// void swap(int* a, int* b)
// Swaps values using pointer dereferencing
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 17: Pointers Introduction ===\n\n";

    // ============================================
    // TODO 1: Basic pointer operations
    // 1. Declare int variable num = 42
    // 2. Declare pointer to int, assign address of num
    // 3. Print: value of num, address of num, pointer value, dereferenced pointer
    // ============================================
    
    std::cout << "--- Task 1: Basic Pointer Ops ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 2: Modify through pointer
    // 1. Declare int x = 10
    // 2. Create pointer to x
    // 3. Change x's value to 20 using pointer
    // 4. Print x to verify
    // ============================================
    
    std::cout << "--- Task 2: Modify via Pointer ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Pointer arithmetic preview
    // 1. Create int array: {10, 20, 30, 40, 50}
    // 2. Create pointer to first element
    // 3. Print value at ptr, ptr+1, ptr+2
    // 4. Observe how pointer moves by sizeof(int)
    // ============================================
    
    std::cout << "--- Task 3: Pointer Arithmetic ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Null pointer safety
    // 1. Declare int* ptr = nullptr
    // 2. Check if ptr is null before dereferencing
    // 3. Print appropriate message
    // ============================================
    
    std::cout << "--- Task 4: Null Pointer ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Swap using pointers
    // 1. Declare int a = 5, b = 10
    // 2. Call swap(&a, &b)
    // 3. Print a and b to verify swap
    // ============================================
    
    std::cout << "--- Task 5: Swap Function ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";
    std::cout << "Day 17 Complete! 🎉\n";
    
    return 0;
}
