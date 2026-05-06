/**
 * Day 11: Function Overloading
 * Same name, different signatures
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Overload print() for different types
// - print(int value)     -> "Integer: X"
// - print(double value)  -> "Double: X"
// - print(std::string s) -> "String: X"
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 2: Overload max() for different parameter counts
// - max(int a, int b)           -> returns larger
// - max(int a, int b, int c)    -> returns largest of 3
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Overload area() for different shapes
// - area(double radius)               -> circle area (π * r²)
// - area(double width, double height) -> rectangle area
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Overload display() for arrays
// - display(int arr[], int size)
// - display(double arr[], int size)
// Both should print array elements in format: [1, 2, 3, 4]
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 11: Function Overloading ===\n\n";

    // Test Task 1: print overloads
    std::cout << "--- Task 1: print() overloads ---\n";
    // YOUR CODE: Call print(42), print(3.14159), print("Hello")
    
    std::cout << "\n";

    // Test Task 2: max overloads
    std::cout << "--- Task 2: max() overloads ---\n";
    // YOUR CODE: Call max(10, 20) and max(5, 15, 10)
    
    std::cout << "\n";

    // Test Task 3: area overloads
    std::cout << "--- Task 3: area() overloads ---\n";
    // YOUR CODE: Call area(5.0) for circle, area(4.0, 6.0) for rectangle
    
    std::cout << "\n";

    // Test Task 4: display overloads
    std::cout << "--- Task 4: display() overloads ---\n";
    int intArr[] = {1, 2, 3, 4, 5};
    double dblArr[] = {1.1, 2.2, 3.3};
    // YOUR CODE: Call display for both arrays
    
    std::cout << "\n";
    std::cout << "Day 11 Complete! 🎉\n";
    
    return 0;
}
