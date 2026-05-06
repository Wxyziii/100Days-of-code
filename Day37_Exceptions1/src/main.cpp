/**
 * Day 37: Exception Handling Basics (try/catch/throw)
 * 
 * This program demonstrates exception handling in C++,
 * including throwing, catching, and handling different exception types.
 */

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <cmath>

// ============================================================================
// TASK 1: Create Functions that Throw Exceptions
// ============================================================================
// TODO: Create a function safeDivide that:
// - Takes two integers (numerator, denominator)
// - Throws std::invalid_argument if denominator is 0
// - Returns the result of division

double safeDivide(int numerator, int denominator) {
    // TODO: Check for division by zero
    // if (denominator == 0) {
    //     throw std::invalid_argument("Cannot divide by zero");
    // }
    
    // TODO: Return the result
    // return static_cast<double>(numerator) / denominator;
    
    std::cout << "[Implement safeDivide with exception]\n";
    return 0.0;
}

// TODO: Create a function getElement that:
// - Takes a vector and an index
// - Throws std::out_of_range if index is invalid
// - Returns the element at the index

int getElement(const std::vector<int>& vec, size_t index) {
    // TODO: Check bounds
    // if (index >= vec.size()) {
    //     throw std::out_of_range("Index " + std::to_string(index) + 
    //                             " out of range [0, " + std::to_string(vec.size()) + ")");
    // }
    
    // TODO: Return element
    // return vec[index];
    
    std::cout << "[Implement getElement with bounds checking]\n";
    return 0;
}

// TODO: Create a function squareRoot that:
// - Takes a double value
// - Throws std::domain_error if value is negative
// - Returns the square root

double squareRoot(double value) {
    // TODO: Check for negative input
    // if (value < 0) {
    //     throw std::domain_error("Cannot compute square root of negative number: " + 
    //                            std::to_string(value));
    // }
    
    // TODO: Return square root
    // return std::sqrt(value);
    
    std::cout << "[Implement squareRoot with domain check]\n";
    return 0.0;
}

// ============================================================================
// TASK 2: Write try-catch Blocks for Different Exception Types
// ============================================================================
// TODO: Create a function demonstrateCatching that:
// - Calls the functions from Task 1 with various inputs
// - Catches and handles each type of exception appropriately
// - Shows the difference between specific and general catches

void demonstrateCatching() {
    std::cout << "\n--- Demonstrating Exception Catching ---\n";
    
    // TODO: Test safeDivide
    // try {
    //     std::cout << "10 / 2 = " << safeDivide(10, 2) << "\n";
    //     std::cout << "10 / 0 = " << safeDivide(10, 0) << "\n";  // Will throw
    // } catch (const std::invalid_argument& e) {
    //     std::cerr << "Invalid argument: " << e.what() << "\n";
    // }
    
    // TODO: Test getElement
    // std::vector<int> numbers = {10, 20, 30, 40, 50};
    // try {
    //     std::cout << "Element 2: " << getElement(numbers, 2) << "\n";
    //     std::cout << "Element 10: " << getElement(numbers, 10) << "\n";  // Will throw
    // } catch (const std::out_of_range& e) {
    //     std::cerr << "Out of range: " << e.what() << "\n";
    // }
    
    // TODO: Test squareRoot
    // try {
    //     std::cout << "sqrt(16) = " << squareRoot(16) << "\n";
    //     std::cout << "sqrt(-4) = " << squareRoot(-4) << "\n";  // Will throw
    // } catch (const std::domain_error& e) {
    //     std::cerr << "Domain error: " << e.what() << "\n";
    // }
    
    std::cout << "[Implement exception catching demonstration]\n";
}

// ============================================================================
// TASK 3: Demonstrate Exception Propagation
// ============================================================================
// TODO: Create a chain of functions to show exception propagation
// level3() -> level2() -> level1() -> main()

void level3(int value) {
    std::cout << "  Level 3: Processing value " << value << "\n";
    // TODO: Throw exception if value is negative
    // if (value < 0) {
    //     throw std::runtime_error("Negative value not allowed in level3");
    // }
    std::cout << "  Level 3: Completed successfully\n";
}

void level2(int value) {
    std::cout << " Level 2: Calling level3\n";
    // TODO: Call level3 - exception will propagate up
    // level3(value);
    std::cout << " Level 2: Completed successfully\n";
}

void level1(int value) {
    std::cout << "Level 1: Calling level2\n";
    // TODO: Call level2 - exception will propagate up
    // level2(value);
    std::cout << "Level 1: Completed successfully\n";
}

void demonstratePropagation() {
    std::cout << "\n--- Exception Propagation Demo ---\n";
    
    // TODO: Call level1 with valid value
    // std::cout << "\nWith value 5:\n";
    // try {
    //     level1(5);
    // } catch (const std::exception& e) {
    //     std::cerr << "Caught at main: " << e.what() << "\n";
    // }
    
    // TODO: Call level1 with invalid value - watch it propagate!
    // std::cout << "\nWith value -1:\n";
    // try {
    //     level1(-1);
    // } catch (const std::exception& e) {
    //     std::cerr << "Caught at main: " << e.what() << "\n";
    // }
    
    std::cout << "[Implement propagation demonstration]\n";
}

// ============================================================================
// TASK 4: Use Standard Exception Classes Appropriately
// ============================================================================
// TODO: Create a function validateUser that:
// - Takes username and age
// - Throws std::invalid_argument for empty username
// - Throws std::out_of_range for age < 0 or > 150
// - Throws std::length_error for username > 50 chars

void validateUser(const std::string& username, int age) {
    // TODO: Check for empty username
    // if (username.empty()) {
    //     throw std::invalid_argument("Username cannot be empty");
    // }
    
    // TODO: Check username length
    // if (username.length() > 50) {
    //     throw std::length_error("Username too long (max 50 characters)");
    // }
    
    // TODO: Check age range
    // if (age < 0 || age > 150) {
    //     throw std::out_of_range("Age must be between 0 and 150");
    // }
    
    std::cout << "[Implement user validation with appropriate exceptions]\n";
}

void demonstrateStandardExceptions() {
    std::cout << "\n--- Standard Exception Classes Demo ---\n";
    
    // TODO: Test with various invalid inputs
    // try {
    //     validateUser("", 25);           // Empty username
    // } catch (const std::invalid_argument& e) {
    //     std::cerr << "Invalid argument: " << e.what() << "\n";
    // }
    
    // try {
    //     validateUser("John", -5);       // Invalid age
    // } catch (const std::out_of_range& e) {
    //     std::cerr << "Out of range: " << e.what() << "\n";
    // }
    
    // try {
    //     std::string longName(100, 'x'); // 100 x's
    //     validateUser(longName, 25);     // Too long
    // } catch (const std::length_error& e) {
    //     std::cerr << "Length error: " << e.what() << "\n";
    // }
    
    std::cout << "[Implement standard exceptions demonstration]\n";
}

// ============================================================================
// TASK 5: Implement Calculator with Comprehensive Error Handling
// ============================================================================
// TODO: Create a Calculator class that:
// - Has methods: add, subtract, multiply, divide, power, squareRoot
// - Throws appropriate exceptions for errors
// - Has a safe evaluate method that catches all exceptions

class Calculator {
public:
    // TODO: Implement add (throws std::overflow_error for very large results)
    double add(double a, double b) {
        std::cout << "[Implement add]\n";
        return 0;
    }
    
    // TODO: Implement subtract
    double subtract(double a, double b) {
        std::cout << "[Implement subtract]\n";
        return 0;
    }
    
    // TODO: Implement multiply (throws std::overflow_error if result is infinite)
    double multiply(double a, double b) {
        std::cout << "[Implement multiply]\n";
        return 0;
    }
    
    // TODO: Implement divide (throws std::invalid_argument for division by zero)
    double divide(double a, double b) {
        // if (b == 0) {
        //     throw std::invalid_argument("Division by zero");
        // }
        // return a / b;
        std::cout << "[Implement divide]\n";
        return 0;
    }
    
    // TODO: Implement power (throws std::domain_error for 0^negative)
    double power(double base, double exponent) {
        // if (base == 0 && exponent < 0) {
        //     throw std::domain_error("Cannot raise 0 to negative power");
        // }
        // return std::pow(base, exponent);
        std::cout << "[Implement power]\n";
        return 0;
    }
    
    // TODO: Implement squareRoot (throws std::domain_error for negative)
    double sqrt(double value) {
        // if (value < 0) {
        //     throw std::domain_error("Cannot compute square root of negative number");
        // }
        // return std::sqrt(value);
        std::cout << "[Implement sqrt]\n";
        return 0;
    }
};

void demonstrateCalculator() {
    std::cout << "\n--- Calculator Demo ---\n";
    Calculator calc;
    
    // TODO: Test various operations with error handling
    // try {
    //     std::cout << "10 + 5 = " << calc.add(10, 5) << "\n";
    //     std::cout << "10 / 0 = " << calc.divide(10, 0) << "\n";
    // } catch (const std::exception& e) {
    //     std::cerr << "Calculator error: " << e.what() << "\n";
    // }
    
    std::cout << "[Implement calculator demonstration]\n";
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 37: Exception Handling Basics ===\n";
    
    // Basic try-catch example
    std::cout << "\n--- Basic try-catch ---\n";
    try {
        std::cout << "Inside try block\n";
        throw std::runtime_error("Something went wrong!");
        std::cout << "This line never executes\n";
    } catch (const std::runtime_error& e) {
        std::cerr << "Caught exception: " << e.what() << "\n";
    }
    std::cout << "Program continues after catch\n";
    
    // Task 1 & 2: Functions and catching
    demonstrateCatching();
    
    // Task 3: Propagation
    demonstratePropagation();
    
    // Task 4: Standard exceptions
    demonstrateStandardExceptions();
    
    // Task 5: Calculator
    demonstrateCalculator();
    
    // Catching all exceptions
    std::cout << "\n--- Catch-all (...) Demo ---\n";
    try {
        throw 42;  // Throwing an int (not recommended!)
    } catch (const std::exception& e) {
        std::cerr << "Standard exception\n";
    } catch (...) {
        std::cerr << "Unknown exception caught\n";
    }
    
    // Multiple catch blocks
    std::cout << "\n--- Multiple Catch Blocks ---\n";
    try {
        throw std::out_of_range("Test");
    } catch (const std::out_of_range& e) {
        std::cerr << "out_of_range: " << e.what() << "\n";
    } catch (const std::logic_error& e) {
        std::cerr << "logic_error: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "exception: " << e.what() << "\n";
    }
    
    std::cout << "\n=== Key Points ===\n";
    std::cout << "1. Use try-catch for error handling\n";
    std::cout << "2. Throw by value, catch by const reference\n";
    std::cout << "3. Order catches from specific to general\n";
    std::cout << "4. Exceptions propagate up the call stack\n";
    std::cout << "5. Use standard exceptions when appropriate\n";
    
    return 0;
}
