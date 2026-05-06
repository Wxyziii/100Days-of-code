/**
 * Day 12: Recursion Basics
 * Functions that call themselves
 */

#include <iostream>

// ============================================
// TODO 1: Implement factorial(int n)
// n! = n * (n-1) * (n-2) * ... * 1
// Base case: 0! = 1, 1! = 1
// Recursive case: n! = n * (n-1)!
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 2: Implement fibonacci(int n)
// F(0) = 0, F(1) = 1
// F(n) = F(n-1) + F(n-2)
// Sequence: 0, 1, 1, 2, 3, 5, 8, 13, 21...
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement sum(int n)
// Returns sum of 1 + 2 + 3 + ... + n
// Base case: sum(1) = 1
// Recursive case: sum(n) = n + sum(n-1)
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Implement countDigits(int n)
// Returns the number of digits in n
// Base case: n < 10 -> 1 digit
// Recursive case: 1 + countDigits(n / 10)
// Example: countDigits(12345) = 5
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 5: Implement power(int base, int exp)
// Calculates base^exp recursively
// Base case: exp == 0 -> 1
// Recursive case: base * power(base, exp-1)
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 12: Recursion Basics ===\n\n";

    // Test Task 1: factorial
    std::cout << "--- Task 1: factorial() ---\n";
    // YOUR CODE: Test factorial(5) = 120, factorial(0) = 1
    
    std::cout << "\n";

    // Test Task 2: fibonacci
    std::cout << "--- Task 2: fibonacci() ---\n";
    // YOUR CODE: Print first 10 fibonacci numbers
    
    std::cout << "\n";

    // Test Task 3: sum
    std::cout << "--- Task 3: sum() ---\n";
    // YOUR CODE: Test sum(10) = 55, sum(100) = 5050
    
    std::cout << "\n";

    // Test Task 4: countDigits
    std::cout << "--- Task 4: countDigits() ---\n";
    // YOUR CODE: Test with 12345, 1, 1000000
    
    std::cout << "\n";

    // Test Task 5: power
    std::cout << "--- Task 5: power() ---\n";
    // YOUR CODE: Test power(2, 10) = 1024
    
    std::cout << "\n";
    std::cout << "Day 12 Complete! 🎉\n";
    
    return 0;
}
