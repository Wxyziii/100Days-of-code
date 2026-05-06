#ifndef CONSTEXPR_UTILS_HPP
#define CONSTEXPR_UTILS_HPP

#include <array>
#include <cstddef>
#include <type_traits>
#include <string_view>

// ============================================================================
// Constexpr Math Functions
// ============================================================================

namespace cxpr_math {
    /**
     * Compile-time absolute value
     */
    template <typename T>
    constexpr T abs(T x) {
        return x < 0 ? -x : x;
    }
    
    /**
     * TODO: Implement compile-time factorial
     * 
     * n! = n * (n-1) * ... * 1
     * 0! = 1
     */
    constexpr unsigned long long factorial(int n) {
        if (n <= 1) return 1;
        unsigned long long result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }
    
    /**
     * TODO: Implement compile-time Fibonacci
     * 
     * fib(0) = 0, fib(1) = 1
     * fib(n) = fib(n-1) + fib(n-2)
     */
    constexpr unsigned long long fibonacci(int n) {
        if (n <= 0) return 0;
        if (n == 1) return 1;
        
        unsigned long long prev = 0, curr = 1;
        for (int i = 2; i <= n; ++i) {
            unsigned long long next = prev + curr;
            prev = curr;
            curr = next;
        }
        return curr;
    }
    
    /**
     * TODO: Implement compile-time power
     * 
     * pow(base, exp) = base^exp
     */
    constexpr double power(double base, int exp) {
        if (exp == 0) return 1.0;
        
        bool negative = exp < 0;
        if (negative) exp = -exp;
        
        double result = 1.0;
        for (int i = 0; i < exp; ++i) {
            result *= base;
        }
        
        return negative ? 1.0 / result : result;
    }
    
    /**
     * TODO: Implement compile-time integer square root
     * 
     * Returns floor(sqrt(n))
     */
    constexpr int isqrt(int n) {
        if (n < 0) return -1;  // Error
        if (n < 2) return n;
        
        int result = 0;
        int bit = 1 << 30;  // Start with highest bit
        
        while (bit > n) bit >>= 2;
        
        while (bit != 0) {
            if (n >= result + bit) {
                n -= result + bit;
                result = (result >> 1) + bit;
            } else {
                result >>= 1;
            }
            bit >>= 2;
        }
        
        return result;
    }
    
    /**
     * Compile-time GCD (Greatest Common Divisor)
     */
    constexpr int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    
    /**
     * Compile-time primality test
     */
    constexpr bool is_prime(int n) {
        if (n < 2) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }
}


// ============================================================================
// Constexpr Class Example: Fraction
// ============================================================================

class Fraction {
public:
    constexpr Fraction(int num = 0, int den = 1) 
        : num_(num), den_(den) {
        simplify();
    }
    
    constexpr int numerator() const { return num_; }
    constexpr int denominator() const { return den_; }
    
    constexpr Fraction operator+(const Fraction& other) const {
        return Fraction(
            num_ * other.den_ + other.num_ * den_,
            den_ * other.den_
        );
    }
    
    constexpr Fraction operator-(const Fraction& other) const {
        return Fraction(
            num_ * other.den_ - other.num_ * den_,
            den_ * other.den_
        );
    }
    
    constexpr Fraction operator*(const Fraction& other) const {
        return Fraction(num_ * other.num_, den_ * other.den_);
    }
    
    constexpr Fraction operator/(const Fraction& other) const {
        return Fraction(num_ * other.den_, den_ * other.num_);
    }
    
    constexpr bool operator==(const Fraction& other) const {
        return num_ == other.num_ && den_ == other.den_;
    }
    
    constexpr double to_double() const {
        return static_cast<double>(num_) / den_;
    }

private:
    int num_;
    int den_;
    
    constexpr void simplify() {
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
        int g = cxpr_math::gcd(num_, den_);
        if (g > 1) {
            num_ /= g;
            den_ /= g;
        }
    }
};


// ============================================================================
// Constexpr Class Example: Point
// ============================================================================

struct Point {
    int x, y;
    
    constexpr Point(int x = 0, int y = 0) : x(x), y(y) {}
    
    constexpr Point operator+(const Point& other) const {
        return Point(x + other.x, y + other.y);
    }
    
    constexpr Point operator-(const Point& other) const {
        return Point(x - other.x, y - other.y);
    }
    
    constexpr int dot(const Point& other) const {
        return x * other.x + y * other.y;
    }
    
    constexpr int manhattan_distance() const {
        return cxpr_math::abs(x) + cxpr_math::abs(y);
    }
    
    constexpr int squared_magnitude() const {
        return x * x + y * y;
    }
};


// ============================================================================
// Compile-Time Lookup Tables
// ============================================================================

namespace lookup_tables {
    /**
     * Generate squares table at compile time
     */
    template <size_t N>
    constexpr std::array<int, N> generate_squares() {
        std::array<int, N> result{};
        for (size_t i = 0; i < N; ++i) {
            result[i] = static_cast<int>(i * i);
        }
        return result;
    }
    
    /**
     * Generate Fibonacci table at compile time
     */
    template <size_t N>
    constexpr std::array<unsigned long long, N> generate_fibonacci() {
        std::array<unsigned long long, N> result{};
        if (N > 0) result[0] = 0;
        if (N > 1) result[1] = 1;
        for (size_t i = 2; i < N; ++i) {
            result[i] = result[i-1] + result[i-2];
        }
        return result;
    }
    
    /**
     * Generate prime number sieve at compile time
     */
    template <size_t N>
    constexpr std::array<bool, N> generate_sieve() {
        std::array<bool, N> is_prime{};
        for (size_t i = 0; i < N; ++i) {
            is_prime[i] = true;
        }
        
        if (N > 0) is_prime[0] = false;
        if (N > 1) is_prime[1] = false;
        
        for (size_t i = 2; i * i < N; ++i) {
            if (is_prime[i]) {
                for (size_t j = i * i; j < N; j += i) {
                    is_prime[j] = false;
                }
            }
        }
        return is_prime;
    }
    
    // Pre-computed tables (computed at compile time!)
    constexpr auto squares_100 = generate_squares<100>();
    constexpr auto fib_50 = generate_fibonacci<50>();
    constexpr auto primes_1000 = generate_sieve<1000>();
}


// ============================================================================
// Constexpr String Utilities (C++17)
// ============================================================================

namespace cxpr_string {
    /**
     * Compile-time string length
     */
    constexpr size_t strlen(const char* str) {
        size_t len = 0;
        while (str[len] != '\0') ++len;
        return len;
    }
    
    /**
     * Compile-time string comparison
     */
    constexpr int strcmp(const char* s1, const char* s2) {
        while (*s1 && (*s1 == *s2)) {
            ++s1;
            ++s2;
        }
        return *s1 - *s2;
    }
    
    /**
     * Compile-time character search
     */
    constexpr const char* strchr(const char* str, char c) {
        while (*str) {
            if (*str == c) return str;
            ++str;
        }
        return (c == '\0') ? str : nullptr;
    }
    
    /**
     * Check if string contains substring
     */
    constexpr bool contains(std::string_view str, std::string_view substr) {
        if (substr.empty()) return true;
        if (str.size() < substr.size()) return false;
        
        for (size_t i = 0; i <= str.size() - substr.size(); ++i) {
            bool match = true;
            for (size_t j = 0; j < substr.size() && match; ++j) {
                if (str[i + j] != substr[j]) match = false;
            }
            if (match) return true;
        }
        return false;
    }
    
    /**
     * Compile-time hash function (djb2)
     */
    constexpr unsigned long hash(const char* str) {
        unsigned long hash = 5381;
        int c;
        while ((c = *str++)) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash;
    }
}

#endif // CONSTEXPR_UTILS_HPP
