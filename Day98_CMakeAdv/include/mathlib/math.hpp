#ifndef MATHLIB_MATH_HPP
#define MATHLIB_MATH_HPP

/**
 * @file math.hpp
 * @brief Math library header demonstrating library design
 */

#include <vector>
#include <stdexcept>
#include <cmath>

namespace mathlib {

// ============================================
// Basic Arithmetic
// ============================================

/**
 * @brief Add two numbers
 */
template<typename T>
T add(T a, T b) {
    return a + b;
}

/**
 * @brief Subtract two numbers
 */
template<typename T>
T subtract(T a, T b) {
    return a - b;
}

/**
 * @brief Multiply two numbers
 */
template<typename T>
T multiply(T a, T b) {
    return a * b;
}

/**
 * @brief Divide two numbers
 * @throws std::invalid_argument if b is zero
 */
template<typename T>
T divide(T a, T b) {
    if (b == T{0}) {
        throw std::invalid_argument("Division by zero");
    }
    return a / b;
}

// ============================================
// Advanced Functions
// ============================================

/**
 * @brief Calculate factorial
 */
int factorial(int n);

/**
 * @brief Calculate Fibonacci number
 */
int fibonacci(int n);

/**
 * @brief Calculate greatest common divisor
 */
int gcd(int a, int b);

/**
 * @brief Calculate least common multiple
 */
int lcm(int a, int b);

/**
 * @brief Check if number is prime
 */
bool isPrime(int n);

// ============================================
// Statistics
// ============================================

/**
 * @brief Calculate mean of a vector
 */
double mean(const std::vector<double>& data);

/**
 * @brief Calculate standard deviation
 */
double stddev(const std::vector<double>& data);

/**
 * @brief Calculate median
 */
double median(std::vector<double> data);

// ============================================
// Vector Operations
// ============================================

/**
 * @brief Dot product of two vectors
 */
double dotProduct(const std::vector<double>& a, const std::vector<double>& b);

/**
 * @brief Vector magnitude
 */
double magnitude(const std::vector<double>& v);

/**
 * @brief Normalize vector
 */
std::vector<double> normalize(const std::vector<double>& v);

} // namespace mathlib

#endif // MATHLIB_MATH_HPP
