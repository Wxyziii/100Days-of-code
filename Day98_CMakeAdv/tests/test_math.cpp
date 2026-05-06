/**
 * Unit tests for mathlib
 * Demonstrates CTest integration
 */

#include <iostream>
#include <cmath>
#include <cassert>
#include "mathlib/math.hpp"

// Simple test macros
#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "FAIL: " << message << "\n"; \
            std::cerr << "  at " << __FILE__ << ":" << __LINE__ << "\n"; \
            return false; \
        } \
    } while(false)

#define TEST_ASSERT_EQ(expected, actual) \
    TEST_ASSERT((expected) == (actual), \
        #expected " == " #actual " (got " + std::to_string(actual) + ")")

#define TEST_ASSERT_NEAR(expected, actual, tolerance) \
    TEST_ASSERT(std::abs((expected) - (actual)) <= (tolerance), \
        #expected " ~= " #actual)

// Test functions
bool testFactorial() {
    std::cout << "Testing factorial...\n";
    
    TEST_ASSERT_EQ(1, mathlib::factorial(0));
    TEST_ASSERT_EQ(1, mathlib::factorial(1));
    TEST_ASSERT_EQ(120, mathlib::factorial(5));
    TEST_ASSERT_EQ(3628800, mathlib::factorial(10));
    
    // Test exception for negative
    try {
        mathlib::factorial(-1);
        TEST_ASSERT(false, "Should throw for negative input");
    } catch (const std::invalid_argument&) {
        // Expected
    }
    
    std::cout << "  PASS\n";
    return true;
}

bool testFibonacci() {
    std::cout << "Testing fibonacci...\n";
    
    TEST_ASSERT_EQ(0, mathlib::fibonacci(0));
    TEST_ASSERT_EQ(1, mathlib::fibonacci(1));
    TEST_ASSERT_EQ(1, mathlib::fibonacci(2));
    TEST_ASSERT_EQ(55, mathlib::fibonacci(10));
    
    std::cout << "  PASS\n";
    return true;
}

bool testGCD() {
    std::cout << "Testing gcd...\n";
    
    TEST_ASSERT_EQ(6, mathlib::gcd(48, 18));
    TEST_ASSERT_EQ(1, mathlib::gcd(17, 13));
    TEST_ASSERT_EQ(5, mathlib::gcd(0, 5));
    
    std::cout << "  PASS\n";
    return true;
}

bool testLCM() {
    std::cout << "Testing lcm...\n";
    
    TEST_ASSERT_EQ(36, mathlib::lcm(12, 18));
    TEST_ASSERT_EQ(221, mathlib::lcm(17, 13));
    
    std::cout << "  PASS\n";
    return true;
}

bool testIsPrime() {
    std::cout << "Testing isPrime...\n";
    
    TEST_ASSERT(mathlib::isPrime(2), "2 is prime");
    TEST_ASSERT(mathlib::isPrime(17), "17 is prime");
    TEST_ASSERT(mathlib::isPrime(97), "97 is prime");
    TEST_ASSERT(!mathlib::isPrime(1), "1 is not prime");
    TEST_ASSERT(!mathlib::isPrime(4), "4 is not prime");
    TEST_ASSERT(!mathlib::isPrime(100), "100 is not prime");
    
    std::cout << "  PASS\n";
    return true;
}

bool testStatistics() {
    std::cout << "Testing statistics...\n";
    
    std::vector<double> data = {2, 4, 4, 4, 5, 5, 7, 9};
    
    TEST_ASSERT_NEAR(5.0, mathlib::mean(data), 0.001);
    TEST_ASSERT_NEAR(4.5, mathlib::median(data), 0.001);
    TEST_ASSERT_NEAR(2.138, mathlib::stddev(data), 0.01);
    
    std::cout << "  PASS\n";
    return true;
}

bool testVectorOps() {
    std::cout << "Testing vector operations...\n";
    
    std::vector<double> v1 = {1, 2, 3};
    std::vector<double> v2 = {4, 5, 6};
    
    TEST_ASSERT_NEAR(32.0, mathlib::dotProduct(v1, v2), 0.001);
    TEST_ASSERT_NEAR(3.742, mathlib::magnitude(v1), 0.01);
    
    auto norm = mathlib::normalize(v1);
    TEST_ASSERT_NEAR(1.0, mathlib::magnitude(norm), 0.001);
    
    std::cout << "  PASS\n";
    return true;
}

int main() {
    std::cout << "==============================\n";
    std::cout << "Running MathLib Tests\n";
    std::cout << "==============================\n\n";
    
    int passed = 0;
    int failed = 0;
    
    auto runTest = [&](bool (*test)(), const char* name) {
        try {
            if (test()) {
                ++passed;
            } else {
                ++failed;
                std::cerr << "Test failed: " << name << "\n";
            }
        } catch (const std::exception& e) {
            ++failed;
            std::cerr << "Test threw exception: " << name << ": " << e.what() << "\n";
        }
    };
    
    runTest(testFactorial, "factorial");
    runTest(testFibonacci, "fibonacci");
    runTest(testGCD, "gcd");
    runTest(testLCM, "lcm");
    runTest(testIsPrime, "isPrime");
    runTest(testStatistics, "statistics");
    runTest(testVectorOps, "vectorOps");
    
    std::cout << "\n==============================\n";
    std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
    std::cout << "==============================\n";
    
    return failed > 0 ? 1 : 0;
}
