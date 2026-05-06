/**
 * Day 98: Advanced CMake - Main Application
 * 
 * This application demonstrates using a CMake-built library.
 */

#include <iostream>
#include <vector>
#include "mathlib/math.hpp"

int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 98: Advanced CMake Demo\n";
    std::cout << "========================================\n\n";
    
    // Basic arithmetic
    std::cout << "=== Basic Arithmetic ===\n";
    std::cout << "add(5, 3) = " << mathlib::add(5, 3) << "\n";
    std::cout << "subtract(10, 4) = " << mathlib::subtract(10, 4) << "\n";
    std::cout << "multiply(6, 7) = " << mathlib::multiply(6, 7) << "\n";
    std::cout << "divide(20.0, 4.0) = " << mathlib::divide(20.0, 4.0) << "\n";
    
    // Advanced functions
    std::cout << "\n=== Advanced Functions ===\n";
    std::cout << "factorial(5) = " << mathlib::factorial(5) << "\n";
    std::cout << "fibonacci(10) = " << mathlib::fibonacci(10) << "\n";
    std::cout << "gcd(48, 18) = " << mathlib::gcd(48, 18) << "\n";
    std::cout << "lcm(12, 18) = " << mathlib::lcm(12, 18) << "\n";
    std::cout << "isPrime(17) = " << (mathlib::isPrime(17) ? "true" : "false") << "\n";
    
    // Statistics
    std::cout << "\n=== Statistics ===\n";
    std::vector<double> data = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    std::cout << "Data: [2, 4, 4, 4, 5, 5, 7, 9]\n";
    std::cout << "mean = " << mathlib::mean(data) << "\n";
    std::cout << "stddev = " << mathlib::stddev(data) << "\n";
    std::cout << "median = " << mathlib::median(data) << "\n";
    
    // Vector operations
    std::cout << "\n=== Vector Operations ===\n";
    std::vector<double> v1 = {1.0, 2.0, 3.0};
    std::vector<double> v2 = {4.0, 5.0, 6.0};
    std::cout << "v1 = [1, 2, 3], v2 = [4, 5, 6]\n";
    std::cout << "dotProduct(v1, v2) = " << mathlib::dotProduct(v1, v2) << "\n";
    std::cout << "magnitude(v1) = " << mathlib::magnitude(v1) << "\n";
    
    auto normalized = mathlib::normalize(v1);
    std::cout << "normalize(v1) = [" 
              << normalized[0] << ", " 
              << normalized[1] << ", " 
              << normalized[2] << "]\n";
    
    std::cout << "\n========================================\n";
    std::cout << "   CMake Project Structure:\n";
    std::cout << "   - Root CMakeLists.txt (config)\n";
    std::cout << "   - src/mathlib/ (library)\n";
    std::cout << "   - src/app/ (application)\n";
    std::cout << "   - tests/ (unit tests)\n";
    std::cout << "========================================\n";
    
    return 0;
}
