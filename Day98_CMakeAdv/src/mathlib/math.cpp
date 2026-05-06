/**
 * @file math.cpp
 * @brief Implementation of math library functions
 */

#include "mathlib/math.hpp"
#include <algorithm>
#include <numeric>
#include <cmath>

namespace mathlib {

// ============================================
// Advanced Functions Implementation
// ============================================

int factorial(int n) {
    // TODO: Implement factorial
    // Handle negative input with exception
    // Handle base cases: 0! = 1, 1! = 1
    
    if (n < 0) {
        throw std::invalid_argument("Factorial of negative number");
    }
    if (n <= 1) return 1;
    
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

int fibonacci(int n) {
    // TODO: Implement Fibonacci
    // F(0) = 0, F(1) = 1, F(n) = F(n-1) + F(n-2)
    
    if (n < 0) {
        throw std::invalid_argument("Fibonacci of negative number");
    }
    if (n == 0) return 0;
    if (n == 1) return 1;
    
    int prev = 0, curr = 1;
    for (int i = 2; i <= n; ++i) {
        int next = prev + curr;
        prev = curr;
        curr = next;
    }
    return curr;
}

int gcd(int a, int b) {
    // TODO: Implement GCD using Euclidean algorithm
    a = std::abs(a);
    b = std::abs(b);
    
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int lcm(int a, int b) {
    // TODO: Implement LCM using GCD
    if (a == 0 || b == 0) return 0;
    return std::abs(a * b) / gcd(a, b);
}

bool isPrime(int n) {
    // TODO: Implement prime check
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

// ============================================
// Statistics Implementation
// ============================================

double mean(const std::vector<double>& data) {
    // TODO: Calculate mean
    if (data.empty()) {
        throw std::invalid_argument("Empty data set");
    }
    
    double sum = std::accumulate(data.begin(), data.end(), 0.0);
    return sum / static_cast<double>(data.size());
}

double stddev(const std::vector<double>& data) {
    // TODO: Calculate standard deviation
    if (data.size() < 2) {
        throw std::invalid_argument("Need at least 2 data points");
    }
    
    double m = mean(data);
    double sumSquares = 0.0;
    
    for (double x : data) {
        sumSquares += (x - m) * (x - m);
    }
    
    return std::sqrt(sumSquares / static_cast<double>(data.size() - 1));
}

double median(std::vector<double> data) {
    // TODO: Calculate median
    if (data.empty()) {
        throw std::invalid_argument("Empty data set");
    }
    
    std::sort(data.begin(), data.end());
    size_t n = data.size();
    
    if (n % 2 == 0) {
        return (data[n/2 - 1] + data[n/2]) / 2.0;
    } else {
        return data[n/2];
    }
}

// ============================================
// Vector Operations Implementation
// ============================================

double dotProduct(const std::vector<double>& a, const std::vector<double>& b) {
    // TODO: Calculate dot product
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vector sizes must match");
    }
    
    double result = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        result += a[i] * b[i];
    }
    return result;
}

double magnitude(const std::vector<double>& v) {
    // TODO: Calculate vector magnitude
    return std::sqrt(dotProduct(v, v));
}

std::vector<double> normalize(const std::vector<double>& v) {
    // TODO: Normalize vector
    double mag = magnitude(v);
    if (mag == 0.0) {
        throw std::invalid_argument("Cannot normalize zero vector");
    }
    
    std::vector<double> result(v.size());
    for (size_t i = 0; i < v.size(); ++i) {
        result[i] = v[i] / mag;
    }
    return result;
}

} // namespace mathlib
