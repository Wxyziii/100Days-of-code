/**
 * Day 74: Function Templates
 * 
 * Learn to write generic functions that work with any type.
 * Templates enable code reuse and type safety without sacrificing performance.
 */

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>
#include <cmath>
#include <array>

// ============================================================
// TASK 1: Basic Function Templates
// ============================================================

// Example: A simple max template
template<typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

// TODO: Create a minimum template
// Returns the smaller of two values
template<typename T>
T minimum(T a, T b) {
    // TODO: Implement
    return a;  // Placeholder
}

// TODO: Create a swap template
// Exchanges the values of two variables
template<typename T>
void mySwap(T& a, T& b) {
    // TODO: Implement (use a temporary variable)
}

// TODO: Create a clamp template
// Returns value if it's between min and max, otherwise returns the boundary
// clamp(5, 0, 10) = 5, clamp(-5, 0, 10) = 0, clamp(15, 0, 10) = 10
template<typename T>
T clamp(T value, T minVal, T maxVal) {
    // TODO: Implement
    return value;  // Placeholder
}

void task1_basic_templates() {
    std::cout << "=== Task 1: Basic Function Templates ===" << std::endl;
    
    // --- maximum ---
    std::cout << "max(3, 7) = " << maximum(3, 7) << std::endl;
    std::cout << "max(3.14, 2.72) = " << maximum(3.14, 2.72) << std::endl;
    std::cout << "max('a', 'z') = " << maximum('a', 'z') << std::endl;
    
    // --- minimum ---
    // TODO: Test your minimum template
    std::cout << "min(3, 7) = " << minimum(3, 7) << std::endl;
    std::cout << "min(3.14, 2.72) = " << minimum(3.14, 2.72) << std::endl;
    
    // --- mySwap ---
    int x = 10, y = 20;
    std::cout << "\nBefore swap: x=" << x << ", y=" << y << std::endl;
    // TODO: Call mySwap(x, y);
    std::cout << "After swap:  x=" << x << ", y=" << y << std::endl;
    
    std::string s1 = "Hello", s2 = "World";
    std::cout << "Before swap: s1=" << s1 << ", s2=" << s2 << std::endl;
    // TODO: Call mySwap(s1, s2);
    std::cout << "After swap:  s1=" << s1 << ", s2=" << s2 << std::endl;
    
    // --- clamp ---
    std::cout << "\nclamp(5, 0, 10) = " << clamp(5, 0, 10) << std::endl;
    std::cout << "clamp(-5, 0, 10) = " << clamp(-5, 0, 10) << std::endl;
    std::cout << "clamp(15, 0, 10) = " << clamp(15, 0, 10) << std::endl;
    std::cout << "clamp(0.5, 0.0, 1.0) = " << clamp(0.5, 0.0, 1.0) << std::endl;
}

// ============================================================
// TASK 2: Multi-Type Templates
// ============================================================

// TODO: Create an add template with two different type parameters
// Should work with different types: add(3, 4.5) -> 7.5
template<typename T, typename U>
auto add(T a, U b) {
    // TODO: Return a + b (auto return type handles the result)
    return a;  // Placeholder
}

// TODO: Create a compare template that compares two different types
// Returns -1 if a < b, 0 if equal, 1 if a > b
template<typename T, typename U>
int compare(T a, U b) {
    // TODO: Implement
    return 0;  // Placeholder
}

// TODO: Create a printPair template that prints two values of different types
template<typename T, typename U>
void printPair(const T& first, const U& second) {
    // TODO: Print as "(first, second)"
}

void task2_multi_type_templates() {
    std::cout << "\n=== Task 2: Multi-Type Templates ===" << std::endl;
    
    // --- add ---
    std::cout << "add(3, 4.5) = " << add(3, 4.5) << std::endl;
    std::cout << "add(1.5, 2) = " << add(1.5, 2) << std::endl;
    
    // String concatenation (if you want to support it)
    // std::cout << "add(string, string) = " << add(std::string("Hello "), std::string("World")) << std::endl;
    
    // --- compare ---
    std::cout << "\ncompare(3, 5) = " << compare(3, 5) << std::endl;
    std::cout << "compare(5, 3) = " << compare(5, 3) << std::endl;
    std::cout << "compare(3, 3.0) = " << compare(3, 3.0) << std::endl;
    
    // --- printPair ---
    std::cout << "\nPrinting pairs:" << std::endl;
    // TODO: Call printPair with different type combinations
    // printPair(1, "hello");
    // printPair(3.14, 42);
    // printPair("name", std::string("value"));
}

// ============================================================
// TASK 3: Template Specialization
// ============================================================

// Primary template for printing
template<typename T>
void print(const T& value) {
    std::cout << value;
}

// TODO: Create a specialization for bool
// Should print "true" or "false" instead of 1 or 0
template<>
void print<bool>(const bool& value) {
    // TODO: Implement
}

// Primary template for equality check
template<typename T>
bool isEqual(T a, T b) {
    return a == b;
}

// TODO: Create a specialization for double
// Should use epsilon comparison for floating-point
template<>
bool isEqual<double>(double a, double b) {
    // TODO: Implement (use epsilon like 1e-9)
    return a == b;  // Placeholder
}

// TODO: Create a specialization for float
template<>
bool isEqual<float>(float a, float b) {
    // TODO: Implement
    return a == b;  // Placeholder
}

// Primary template for getting type name
template<typename T>
std::string getTypeName() {
    return "unknown";
}

// TODO: Create specializations for common types
template<> std::string getTypeName<int>() { return "int"; }
template<> std::string getTypeName<double>() { return "double"; }
// TODO: Add more specializations for: float, char, std::string, bool

void task3_template_specialization() {
    std::cout << "\n=== Task 3: Template Specialization ===" << std::endl;
    
    // --- print specialization ---
    std::cout << "Printing values:" << std::endl;
    std::cout << "int: "; print(42); std::cout << std::endl;
    std::cout << "double: "; print(3.14); std::cout << std::endl;
    std::cout << "bool true: "; print(true); std::cout << std::endl;
    std::cout << "bool false: "; print(false); std::cout << std::endl;
    
    // --- isEqual specialization ---
    std::cout << "\nEquality checks:" << std::endl;
    std::cout << "isEqual(5, 5) = " << isEqual(5, 5) << std::endl;
    std::cout << "isEqual(5, 6) = " << isEqual(5, 6) << std::endl;
    
    // Floating point comparison
    double a = 0.1 + 0.2;
    double b = 0.3;
    std::cout << "0.1 + 0.2 == 0.3 (naive): " << (a == b) << std::endl;
    std::cout << "isEqual(0.1+0.2, 0.3): " << isEqual(a, b) << std::endl;
    
    // --- getTypeName ---
    std::cout << "\nType names:" << std::endl;
    std::cout << "Type of 42: " << getTypeName<int>() << std::endl;
    std::cout << "Type of 3.14: " << getTypeName<double>() << std::endl;
}

// ============================================================
// TASK 4: Non-Type Template Parameters
// ============================================================

// TODO: Create a power template that computes base^N at compile time
// N is a non-type template parameter
template<int N>
int power(int base) {
    // TODO: Implement (hint: recursive template or constexpr if)
    return base;  // Placeholder
}

// Specialization for N=0 (base case)
template<>
int power<0>(int /*base*/) {
    return 1;
}

// TODO: Create a FixedBuffer template with non-type size parameter
template<typename T, size_t Size>
struct FixedBuffer {
    T data[Size];
    
    constexpr size_t size() const { return Size; }
    
    // TODO: Add operator[] for access
    T& operator[](size_t index) {
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        return data[index];
    }
    
    // TODO: Add fill method to set all elements to a value
    void fill(const T& value) {
        // TODO: Implement
    }
};

// TODO: Create a repeat template that calls a function N times
template<int N, typename Func>
void repeat(Func f) {
    // TODO: Implement (call f() N times)
}

void task4_non_type_parameters() {
    std::cout << "\n=== Task 4: Non-Type Template Parameters ===" << std::endl;
    
    // --- power ---
    std::cout << "2^0 = " << power<0>(2) << std::endl;
    std::cout << "2^1 = " << power<1>(2) << std::endl;
    std::cout << "2^5 = " << power<5>(2) << std::endl;
    std::cout << "3^4 = " << power<4>(3) << std::endl;
    
    // --- FixedBuffer ---
    std::cout << "\nFixedBuffer:" << std::endl;
    FixedBuffer<int, 5> buffer;
    buffer.fill(0);
    buffer[0] = 10;
    buffer[1] = 20;
    buffer[2] = 30;
    
    std::cout << "Buffer size: " << buffer.size() << std::endl;
    std::cout << "Buffer contents: ";
    for (size_t i = 0; i < buffer.size(); ++i) {
        std::cout << buffer[i] << " ";
    }
    std::cout << std::endl;
    
    // --- repeat ---
    std::cout << "\nRepeat 3 times:" << std::endl;
    int counter = 0;
    repeat<3>([&counter]() {
        std::cout << "Iteration " << ++counter << std::endl;
    });
}

// ============================================================
// BONUS: Variadic Templates
// ============================================================

// TODO: Create a variadic print function that prints all arguments
// Base case: no arguments
void printAll() {
    std::cout << std::endl;
}

// Recursive case: print first, then rest
template<typename T, typename... Args>
void printAll(const T& first, const Args&... rest) {
    std::cout << first;
    if constexpr (sizeof...(rest) > 0) {
        std::cout << ", ";
    }
    printAll(rest...);
}

// TODO: Create a variadic sum function
template<typename T>
T sum(T value) {
    return value;
}

template<typename T, typename... Args>
auto sum(T first, Args... rest) {
    // TODO: Implement recursive sum
    return first + sum(rest...);
}

void bonus_variadic_templates() {
    std::cout << "\n=== Bonus: Variadic Templates ===" << std::endl;
    
    // --- printAll ---
    std::cout << "printAll: ";
    printAll(1, 2.5, "hello", 'x', true);
    
    // --- sum ---
    std::cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum(1.5, 2.5, 3.0) = " << sum(1.5, 2.5, 3.0) << std::endl;
}

// ============================================================
// DEMONSTRATION: Compile-Time Computation
// ============================================================

// Compile-time factorial using constexpr
template<int N>
struct Factorial {
    static constexpr int value = N * Factorial<N-1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

// Modern C++17 constexpr if version
template<int N>
constexpr int factorial() {
    if constexpr (N <= 1) return 1;
    else return N * factorial<N-1>();
}

void demo_compile_time() {
    std::cout << "\n=== Demo: Compile-Time Computation ===" << std::endl;
    
    // These are computed at compile time!
    constexpr int f5 = Factorial<5>::value;
    constexpr int f7 = factorial<7>();
    
    std::cout << "5! = " << f5 << std::endl;
    std::cout << "7! = " << f7 << std::endl;
    
    // Can use in array sizes (must be compile-time constant)
    std::array<int, Factorial<3>::value> arr;  // Array of 6 elements
    std::cout << "Array size (3!): " << arr.size() << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 74: Function Templates                ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_basic_templates();
    task2_multi_type_templates();
    task3_template_specialization();
    task4_non_type_parameters();
    
    bonus_variadic_templates();
    demo_compile_time();
    
    return 0;
}
