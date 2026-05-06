/**
 * Day 10: Functions - Parameters & Return Values
 * Pass data in, get results out
 */

#include <iostream>

// ============================================
// TODO 1: Define add(int a, int b)
// Returns the sum of a and b
// ============================================

// YOUR CODE HERE
void add(int a, int b) {
    int sum = a + b;
    std::cout << a << " + " << b << " = " << sum << "\n";
}

// ============================================
// TODO 2: Define max(int a, int b)
// Returns the larger of the two values
// ============================================

// YOUR CODE HERE
void max(int a, int b) {
    int maximum = (a > b) ? a : b;
    std::cout << "Max of " << a << " and " << b << " is " << maximum << "\n";
}

// ============================================
// TODO 3: Define isEven(int n)
// Returns true if n is even, false otherwise
// ============================================

// YOUR CODE HERE
bool isEven(int n) {
    return (n % 2 == 0);
}

// ============================================
// TODO 4: Define power(int base, int exp)
// Returns base raised to the power of exp
// Example: power(2, 3) returns 8
// Use a loop (don't use cmath)
// ============================================

// YOUR CODE HERE
void power(int base, int exp) {
    int result = 1;
    for(int i = 0; i < exp; i++) {
        result *= base;
    }
}

// ============================================
// TODO 5: Define clamp(int value, int minVal, int maxVal)
// Returns value constrained to [minVal, maxVal]
// If value < minVal, return minVal
// If value > maxVal, return maxVal
// Otherwise return value unchanged
// ============================================

// YOUR CODE HERE
void clamp(int valye, int minVal, int maxVal) {
    if (valye < minVal) {
        std::cout << "Clamped value: " << minVal << "\n";
    } else if (valye > maxVal) {
        std::cout << "Clamped value: " << maxVal << "\n";
    } else {
        std::cout << "Clamped value: " << valye << "\n";
    }
}

int main() {
    std::cout << "=== Day 10: Functions - Parameters & Return ===\n\n";

    // Test Task 1: add()
    std::cout << "--- Task 1: add() ---\n";
    // YOUR CODE: Call add(5, 3) and print result
    // Expected: "5 + 3 = 8"
    add(5, 3);
    std::cout << "\n";

    // Test Task 2: max()
    std::cout << "--- Task 2: max() ---\n";
    // YOUR CODE: Test with (10, 20), (100, 50), (7, 7)
    max(10, 20);
    max(100, 50);
    max(7, 7);

    std::cout << "\n";

    // Test Task 3: isEven()
    std::cout << "--- Task 3: isEven() ---\n";
    // YOUR CODE: Test with 4, 7, 0
    // Print "X is even" or "X is odd"
    if (isEven(4)) {
        std::cout << "4 is even\n";
    } else {
        std::cout << "4 is odd\n";
    }

    if (isEven(7)) {
        std::cout << "7 is even\n";
    } else {
        std::cout << "7 is odd\n";
    }

    if (isEven(0)) {
        std::cout << "0 is even\n";
    } else {
        std::cout << "0 is odd\n";
    }

    std::cout << "\n";

    // Test Task 4: power()
    std::cout << "--- Task 4: power() ---\n";
    // YOUR CODE: Calculate 2^10, 3^4, 5^3
    // Expected: 1024, 81, 125
    power(2, 10);
    power(3, 4);
    power(5, 3);

    std::cout << "\n";

    // Test Task 5: clamp()
    std::cout << "--- Task 5: clamp() ---\n";
    // YOUR CODE: Test clamp with:
    // clamp(50, 0, 100) -> 50 (unchanged)
    // clamp(-10, 0, 100) -> 0 (clamped to min)
    // clamp(150, 0, 100) -> 100 (clamped to max)
    clamp(50, 0, 100);
    clamp(-10, 0, 100);
    clamp(150, 0, 100);

    std::cout << "\n";
    std::cout << "Day 10 Complete! 🎉\n";
    
    return 0;
}
