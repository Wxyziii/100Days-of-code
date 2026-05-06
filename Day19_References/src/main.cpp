/**
 * Day 19: References
 * Safer alternatives to pointers
 */

#include <iostream>
#include <string>

// ============================================
// TODO 2: Implement swap using references
// void swap(int& a, int& b)
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement printPerson using const reference
// void printPerson(const std::string& name, const int& age)
// Use const& to avoid copying large strings
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Return reference to array element
// int& getElement(int arr[], int index)
// Returns reference allowing modification
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 19: References ===\n\n";

    // ============================================
    // TODO 1: Basic reference usage
    // 1. Declare int x = 10
    // 2. Create reference ref to x
    // 3. Modify x through ref
    // 4. Show both have same address
    // ============================================
    
    std::cout << "--- Task 1: Basic References ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // Test Task 2
    std::cout << "--- Task 2: Swap with References ---\n";
    int a = 5, b = 10;
    std::cout << "Before: a=" << a << ", b=" << b << "\n";
    // YOUR CODE: Call swap(a, b)
    std::cout << "After:  a=" << a << ", b=" << b << "\n";
    
    std::cout << "\n";

    // Test Task 3
    std::cout << "--- Task 3: Const Reference ---\n";
    // YOUR CODE: Call printPerson("Alice", 30)
    
    std::cout << "\n";

    // Test Task 4
    std::cout << "--- Task 4: Return Reference ---\n";
    int arr[] = {10, 20, 30, 40, 50};
    // YOUR CODE: Use getElement to modify arr[2] to 300
    // Then print array
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Compare reference vs pointer
    // Show same operation done both ways
    // Incrementing a value using reference and pointer
    // ============================================
    
    std::cout << "--- Task 5: Reference vs Pointer ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";
    std::cout << "Day 19 Complete! 🎉\n";
    
    return 0;
}
