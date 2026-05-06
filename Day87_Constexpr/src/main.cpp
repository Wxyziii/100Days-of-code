/**
 * Day 87: constexpr & Compile-Time Programming
 * 
 * This program demonstrates:
 * - constexpr variables and functions
 * - Compile-time computations
 * - constexpr classes
 * - Compile-time lookup tables
 * - if constexpr for type-based branching
 */

#include <iostream>
#include <array>
#include <string_view>
#include <type_traits>
#include "ConstexprUtils.hpp"

// ============================================================================
// Task 1: constexpr Functions
// ============================================================================

namespace Task1 {
    /**
     * TODO: Test compile-time math functions
     * 
     * Verify that computations happen at compile time using static_assert
     */
    
    void run() {
        std::cout << "\n=== Task 1: constexpr Functions ===\n";
        
        // Compile-time evaluation verified with static_assert
        static_assert(cxpr_math::factorial(5) == 120, "factorial test");
        static_assert(cxpr_math::factorial(0) == 1, "factorial(0) test");
        static_assert(cxpr_math::factorial(10) == 3628800, "factorial(10) test");
        
        static_assert(cxpr_math::fibonacci(0) == 0, "fib(0) test");
        static_assert(cxpr_math::fibonacci(1) == 1, "fib(1) test");
        static_assert(cxpr_math::fibonacci(10) == 55, "fib(10) test");
        static_assert(cxpr_math::fibonacci(20) == 6765, "fib(20) test");
        
        static_assert(cxpr_math::power(2, 10) == 1024.0, "power test");
        static_assert(cxpr_math::power(3, 4) == 81.0, "power test");
        
        static_assert(cxpr_math::isqrt(0) == 0, "isqrt(0) test");
        static_assert(cxpr_math::isqrt(1) == 1, "isqrt(1) test");
        static_assert(cxpr_math::isqrt(16) == 4, "isqrt(16) test");
        static_assert(cxpr_math::isqrt(17) == 4, "isqrt(17) test");
        static_assert(cxpr_math::isqrt(100) == 10, "isqrt(100) test");
        
        static_assert(cxpr_math::gcd(48, 18) == 6, "gcd test");
        static_assert(cxpr_math::gcd(17, 13) == 1, "gcd coprime test");
        
        static_assert(cxpr_math::is_prime(2), "2 is prime");
        static_assert(cxpr_math::is_prime(17), "17 is prime");
        static_assert(!cxpr_math::is_prime(4), "4 is not prime");
        static_assert(!cxpr_math::is_prime(100), "100 is not prime");
        
        std::cout << "All static_asserts passed - computations verified at compile time!\n";
        
        // Print values
        std::cout << "\nfactorial(10) = " << cxpr_math::factorial(10) << "\n";
        std::cout << "fibonacci(20) = " << cxpr_math::fibonacci(20) << "\n";
        std::cout << "power(2, 10) = " << cxpr_math::power(2, 10) << "\n";
        std::cout << "isqrt(1000) = " << cxpr_math::isqrt(1000) << "\n";
        std::cout << "gcd(252, 105) = " << cxpr_math::gcd(252, 105) << "\n";
        
        std::cout << "\nPrimes up to 30: ";
        for (int i = 2; i <= 30; ++i) {
            if (cxpr_math::is_prime(i)) {
                std::cout << i << " ";
            }
        }
        std::cout << "\n";
    }
}

// ============================================================================
// Task 2: constexpr Classes
// ============================================================================

namespace Task2 {
    /**
     * TODO: Test constexpr classes (Fraction, Point)
     */
    
    void run() {
        std::cout << "\n=== Task 2: constexpr Classes ===\n";
        
        // Fraction arithmetic at compile time
        constexpr Fraction half(1, 2);
        constexpr Fraction quarter(1, 4);
        constexpr Fraction sum = half + quarter;
        constexpr Fraction product = half * quarter;
        
        static_assert(sum.numerator() == 3, "sum numerator");
        static_assert(sum.denominator() == 4, "sum denominator");
        static_assert(product.numerator() == 1, "product numerator");
        static_assert(product.denominator() == 8, "product denominator");
        
        std::cout << "\nFraction arithmetic (computed at compile time):\n";
        std::cout << "  1/2 + 1/4 = " << sum.numerator() << "/" << sum.denominator() << "\n";
        std::cout << "  1/2 * 1/4 = " << product.numerator() << "/" << product.denominator() << "\n";
        std::cout << "  1/2 as double = " << half.to_double() << "\n";
        
        // Auto-simplification
        constexpr Fraction unsimplified(6, 8);
        static_assert(unsimplified.numerator() == 3, "simplification");
        static_assert(unsimplified.denominator() == 4, "simplification");
        std::cout << "  6/8 simplified = " << unsimplified.numerator() << "/" 
                  << unsimplified.denominator() << "\n";
        
        // Point arithmetic at compile time
        constexpr Point p1(3, 4);
        constexpr Point p2(1, 2);
        constexpr Point sum_p = p1 + p2;
        constexpr int dot = p1.dot(p2);
        
        static_assert(sum_p.x == 4, "point sum x");
        static_assert(sum_p.y == 6, "point sum y");
        static_assert(dot == 11, "dot product");
        static_assert(p1.manhattan_distance() == 7, "manhattan distance");
        static_assert(p1.squared_magnitude() == 25, "squared magnitude");
        
        std::cout << "\nPoint arithmetic (computed at compile time):\n";
        std::cout << "  (3,4) + (1,2) = (" << sum_p.x << "," << sum_p.y << ")\n";
        std::cout << "  (3,4) . (1,2) = " << dot << "\n";
        std::cout << "  manhattan_distance(3,4) = " << p1.manhattan_distance() << "\n";
    }
}

// ============================================================================
// Task 3: Compile-Time Lookup Tables
// ============================================================================

namespace Task3 {
    /**
     * TODO: Use pre-computed lookup tables
     */
    
    void run() {
        std::cout << "\n=== Task 3: Compile-Time Lookup Tables ===\n";
        
        // These tables were computed at compile time
        std::cout << "\nSquares table (first 15):\n  ";
        for (int i = 0; i < 15; ++i) {
            std::cout << lookup_tables::squares_100[i] << " ";
        }
        std::cout << "\n";
        
        std::cout << "\nFibonacci table (first 20):\n  ";
        for (int i = 0; i < 20; ++i) {
            std::cout << lookup_tables::fib_50[i] << " ";
        }
        std::cout << "\n";
        
        std::cout << "\nPrime numbers up to 50:\n  ";
        for (int i = 2; i <= 50; ++i) {
            if (lookup_tables::primes_1000[i]) {
                std::cout << i << " ";
            }
        }
        std::cout << "\n";
        
        // Count primes
        int prime_count = 0;
        for (size_t i = 0; i < 1000; ++i) {
            if (lookup_tables::primes_1000[i]) ++prime_count;
        }
        std::cout << "\nNumber of primes below 1000: " << prime_count << "\n";
        
        // Verify some values at compile time
        static_assert(lookup_tables::squares_100[12] == 144, "12^2 = 144");
        static_assert(lookup_tables::fib_50[10] == 55, "fib(10) = 55");
        static_assert(lookup_tables::primes_1000[97] == true, "97 is prime");
        static_assert(lookup_tables::primes_1000[98] == false, "98 is not prime");
        
        std::cout << "All lookup table values verified at compile time!\n";
    }
}

// ============================================================================
// Task 4: constexpr String Operations
// ============================================================================

namespace Task4 {
    /**
     * TODO: Test compile-time string utilities
     */
    
    void run() {
        std::cout << "\n=== Task 4: constexpr String Operations ===\n";
        
        // Compile-time string operations
        constexpr const char* hello = "Hello, World!";
        constexpr size_t len = cxpr_string::strlen(hello);
        
        static_assert(len == 13, "strlen test");
        static_assert(cxpr_string::strcmp("abc", "abc") == 0, "strcmp equal");
        static_assert(cxpr_string::strcmp("abc", "abd") < 0, "strcmp less");
        static_assert(cxpr_string::strcmp("abd", "abc") > 0, "strcmp greater");
        
        std::cout << "\nString length (compile time): strlen(\"" << hello << "\") = " << len << "\n";
        
        // string_view operations
        constexpr std::string_view sv = "The quick brown fox";
        static_assert(cxpr_string::contains(sv, "quick"), "contains test");
        static_assert(!cxpr_string::contains(sv, "slow"), "not contains test");
        
        std::cout << "\nContains tests (compile time):\n";
        std::cout << "  \"" << sv << "\" contains \"quick\": " 
                  << std::boolalpha << cxpr_string::contains(sv, "quick") << "\n";
        std::cout << "  \"" << sv << "\" contains \"slow\": "
                  << cxpr_string::contains(sv, "slow") << "\n";
        
        // Compile-time hash for switch statement
        constexpr unsigned long hash_hello = cxpr_string::hash("hello");
        constexpr unsigned long hash_world = cxpr_string::hash("world");
        
        std::cout << "\nString hashes (compile time):\n";
        std::cout << "  hash(\"hello\") = " << hash_hello << "\n";
        std::cout << "  hash(\"world\") = " << hash_world << "\n";
        
        // Demo: Using hash for switch-like behavior
        auto process_command = [](const char* cmd) {
            switch (cxpr_string::hash(cmd)) {
                case cxpr_string::hash("start"):
                    return "Starting...";
                case cxpr_string::hash("stop"):
                    return "Stopping...";
                case cxpr_string::hash("help"):
                    return "Showing help...";
                default:
                    return "Unknown command";
            }
        };
        
        std::cout << "\nSwitch on string hash:\n";
        std::cout << "  process(\"start\") = " << process_command("start") << "\n";
        std::cout << "  process(\"stop\") = " << process_command("stop") << "\n";
        std::cout << "  process(\"other\") = " << process_command("other") << "\n";
    }
}

// ============================================================================
// Task 5: if constexpr for Type-Based Dispatch
// ============================================================================

namespace Task5 {
    /**
     * TODO: Use if constexpr for compile-time type branching
     */
    
    // Different processing based on type
    template <typename T>
    auto process(T value) {
        if constexpr (std::is_integral_v<T>) {
            std::cout << "  Integer: " << value << " -> doubled: " << (value * 2) << "\n";
            return value * 2;
        }
        else if constexpr (std::is_floating_point_v<T>) {
            std::cout << "  Float: " << value << " -> squared: " << (value * value) << "\n";
            return value * value;
        }
        else if constexpr (std::is_same_v<T, std::string_view> || 
                          std::is_same_v<std::decay_t<T>, const char*>) {
            std::cout << "  String: \"" << value << "\" -> length: " 
                      << std::string_view(value).size() << "\n";
            return std::string_view(value).size();
        }
        else {
            std::cout << "  Unknown type\n";
            return T{};
        }
    }
    
    // Compile-time size computation for arrays vs containers
    template <typename T>
    constexpr size_t get_size(const T& container) {
        if constexpr (std::is_array_v<T>) {
            return std::extent_v<T>;  // Compile-time array size
        }
        else {
            return container.size();  // Runtime container size
        }
    }
    
    // Serialize different types differently
    template <typename T>
    std::string serialize(const T& value) {
        if constexpr (std::is_arithmetic_v<T>) {
            return "num:" + std::to_string(value);
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            return "str:" + value;
        }
        else if constexpr (std::is_same_v<T, bool>) {
            return value ? "bool:true" : "bool:false";
        }
        else {
            return "unknown";
        }
    }

    void run() {
        std::cout << "\n=== Task 5: if constexpr ===\n";
        
        std::cout << "\nprocess() with different types:\n";
        process(42);
        process(3.14);
        process("hello");
        
        std::cout << "\nget_size() for arrays vs containers:\n";
        int arr[10];
        std::array<int, 5> std_arr;
        
        // Array size is computed at compile time
        constexpr size_t arr_size = get_size(arr);
        static_assert(arr_size == 10, "array size");
        
        std::cout << "  C array size: " << arr_size << " (compile time)\n";
        std::cout << "  std::array size: " << get_size(std_arr) << "\n";
        
        std::cout << "\nserialize() different types:\n";
        std::cout << "  " << serialize(42) << "\n";
        std::cout << "  " << serialize(3.14) << "\n";
        std::cout << "  " << serialize(std::string("hello")) << "\n";
    }
}

// ============================================================================
// Bonus: Advanced constexpr Techniques
// ============================================================================

namespace Bonus {
    // Compile-time array reversal
    template <typename T, size_t N>
    constexpr std::array<T, N> reverse(const std::array<T, N>& arr) {
        std::array<T, N> result{};
        for (size_t i = 0; i < N; ++i) {
            result[i] = arr[N - 1 - i];
        }
        return result;
    }
    
    // Compile-time array transformation
    template <typename T, size_t N, typename F>
    constexpr std::array<T, N> transform(const std::array<T, N>& arr, F func) {
        std::array<T, N> result{};
        for (size_t i = 0; i < N; ++i) {
            result[i] = func(arr[i]);
        }
        return result;
    }
    
    // Compile-time count elements matching predicate
    template <typename T, size_t N, typename Pred>
    constexpr size_t count_if(const std::array<T, N>& arr, Pred pred) {
        size_t count = 0;
        for (const auto& elem : arr) {
            if (pred(elem)) ++count;
        }
        return count;
    }

    void run() {
        std::cout << "\n=== Bonus: Advanced constexpr ===\n";
        
        // Compile-time array operations
        constexpr std::array<int, 5> original = {1, 2, 3, 4, 5};
        constexpr auto reversed = reverse(original);
        constexpr auto doubled = transform(original, [](int x) { return x * 2; });
        
        static_assert(reversed[0] == 5, "reverse test");
        static_assert(doubled[2] == 6, "transform test");
        
        std::cout << "\nOriginal: ";
        for (int x : original) std::cout << x << " ";
        
        std::cout << "\nReversed: ";
        for (int x : reversed) std::cout << x << " ";
        
        std::cout << "\nDoubled: ";
        for (int x : doubled) std::cout << x << " ";
        std::cout << "\n";
        
        // Compile-time predicate counting
        constexpr size_t evens = count_if(original, [](int x) { return x % 2 == 0; });
        static_assert(evens == 2, "count_if test");
        std::cout << "\nEven count: " << evens << " (computed at compile time)\n";
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 87: constexpr & Compile-Time Programming  \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    return 0;
}
