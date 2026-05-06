/**
 * Day 03: Arithmetic & Math Operations
 * Master mathematical operations and the cmath library
 */

#include <iostream>
#include <cmath>

int main() {
    std::cout << "=== Day 03: Arithmetic & Math Operations ===\n\n";

    // ============================================
    // TODO 1: Circle calculations
    // Given radius = 5.0:
    // 1. Declare a const double PI = 3.14159265359
    // 2. Calculate area = PI * radius * radius
    // 3. Calculate circumference = 2 * PI * radius
    // 4. Print both results
    // ============================================
    
    std::cout << "--- Circle Calculations ---\n";
    double radius = 5.0;
    // YOUR CODE HERE
    double PI = 3.14159265359;
    double area;
    area = PI * radius * radius;
    double circumference;
    circumference = 2 * PI * radius;
    
    std::cout << area << " " << circumference;
    std::cout << "\n";

    // ============================================
    // TODO 2: Integer vs Floating-point division
    // Calculate and print:
    // 1. 7 / 2 (integer division)
    // 2. 7.0 / 2.0 (floating-point division)
    // 3. 7 / 2.0 (mixed - what happens?)
    // 4. static_cast<double>(7) / 2
    // ============================================
    
    std::cout << "--- Division Types ---\n";
    // YOUR CODE HERE
    int x = 7;
    int y = 2;
    std::cout << x / y << "\n";

    double dx = 7.0;
    double dy = 2.0;

    std::cout << dx / dy << "\n";

    int ix = 7;
    double da = 2.0;

    std::cout << ix / da << "\n";

    std::cout << static_cast<double>(7) / 2;
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Modulo operator
    // 1. Check if 17 is odd or even using % 2
    // 2. Extract the last digit of 12345 using % 10
    // 3. Extract the last two digits of 12345 using % 100
    // ============================================
    
    std::cout << "--- Modulo Operator ---\n";
    int number = 12345;
    // YOUR CODE HERE
    
    if (17 % 2 != 0) {
        std::cout << "Odd";
    } else {
        std::cout << "Even\n";
    }

    int lastdigit;
    lastdigit = number % 10;
    std::cout << lastdigit;
    
    int lastdigits;
    lastdigits = number % 100;
    std::cout << lastdigits;

    std::cout << "\n";

    // ============================================
    // TODO 4: cmath functions
    // 1. Calculate square root of 144 using sqrt()
    // 2. Calculate 2^10 using pow(2, 10)
    // 3. Get absolute value of -42 using abs()
    // 4. Round 3.7 using round(), ceil(), floor()
    // ============================================
    
    std::cout << "--- cmath Functions ---\n";
    // YOUR CODE HERE
    std::cout << sqrt(144);
    std::cout << pow(2, 10);
    std::cout << abs(-42);
    std::cout << round(3.7);
    std::cout << ceil(3.7);
    std::cout << floor(3.7);
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Simple Calculator
    // 1. Declare two doubles: a = 15.0, b = 4.0
    // 2. Print the result of: a+b, a-b, a*b, a/b
    // 3. Also print: a % (int)b for integer remainder
    // ============================================
    
    std::cout << "--- Simple Calculator ---\n";
    double a = 15.0, b = 4.0;
    // YOUR CODE HERE
    std::cout << a+b << " " << a-b << " " << a*b << " " << a/b << "\n";
    std::cout << (static_cast<int>(a) % static_cast<int>(b));
    
    std::cout << "\n";
    std::cout << "Day 03 Complete! 🎉\n";
    
    return 0;
}
