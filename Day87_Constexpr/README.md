# Day 87: constexpr & Compile-Time Programming

## Learning Objectives
- Understand `constexpr` functions and variables
- Learn the differences between `const`, `constexpr`, and `consteval`
- Implement compile-time computations
- Use `if constexpr` for compile-time branching
- Understand `constinit` (C++20 preview)

## Concepts Covered

### const vs constexpr
| Feature | `const` | `constexpr` |
|---------|---------|-------------|
| Meaning | Cannot be modified | Can be evaluated at compile time |
| When evaluated | Compile or runtime | Compile time (if possible) |
| Use in array size | Maybe (implementation-dependent) | Yes |
| Function return | Runtime value | Compile-time if all inputs are constexpr |

### constexpr Variables
Must be initialized with a constant expression:

```cpp
constexpr int size = 10;           // OK
constexpr int computed = 5 * 2;    // OK
constexpr double pi = 3.14159;     // OK

int x = get_value();
constexpr int y = x;               // ERROR - x is not constexpr
```

### constexpr Functions
Can be evaluated at compile time when arguments are constexpr:

```cpp
constexpr int square(int n) {
    return n * n;
}

constexpr int a = square(5);  // Computed at compile time: 25
int b = 10;
int c = square(b);            // Computed at runtime
```

### C++14+ constexpr Functions
C++14 relaxed restrictions - now you can use:
- Local variables
- Multiple statements
- Loops
- Conditional statements

```cpp
constexpr int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}
```

### C++17 constexpr if
Compile-time conditional:

```cpp
template <typename T>
auto process(T val) {
    if constexpr (std::is_integral_v<T>) {
        return val * 2;           // Only compiled for integral types
    } else {
        return val;               // Only compiled for other types
    }
}
```

### C++20 consteval (Preview)
Forces compile-time evaluation:

```cpp
consteval int must_be_compile_time(int n) {
    return n * n;
}

constexpr int a = must_be_compile_time(5);  // OK
int b = 5;
int c = must_be_compile_time(b);            // ERROR - must be compile time
```

### C++20 constinit (Preview)
Ensures constant initialization of static/thread-local variables:

```cpp
constinit int global = compute();  // Must be constant initialized
                                   // But can be modified at runtime
```

### constexpr Classes
Classes can have constexpr constructors and member functions:

```cpp
class Point {
public:
    constexpr Point(int x, int y) : x_(x), y_(y) {}
    constexpr int x() const { return x_; }
    constexpr int y() const { return y_; }
    constexpr int manhattan_distance() const { return x_ + y_; }
    
private:
    int x_, y_;
};

constexpr Point p(3, 4);
constexpr int dist = p.manhattan_distance();  // Compile time: 7
```

### constexpr std::array (C++17)
Many standard library functions are constexpr in C++17/20:

```cpp
constexpr std::array<int, 5> arr = {1, 2, 3, 4, 5};
constexpr int first = arr[0];     // Compile time
constexpr size_t sz = arr.size(); // Compile time
```

### Compile-Time Lookup Tables
A powerful pattern:

```cpp
constexpr std::array<int, 10> squares = [] {
    std::array<int, 10> result{};
    for (int i = 0; i < 10; ++i) {
        result[i] = i * i;
    }
    return result;
}();

// Table is computed at compile time!
int get_square(int n) {
    return squares[n];  // O(1) lookup
}
```

## Tasks

### Task 1: constexpr Functions
Implement mathematical functions as constexpr.

### Task 2: constexpr Class
Create a constexpr-enabled class (e.g., Fraction, Complex number).

### Task 3: Compile-Time Lookup Table
Generate a lookup table at compile time.

### Task 4: constexpr String Operations
Implement compile-time string utilities.

### Task 5: Type-Based Dispatch with if constexpr
Use `if constexpr` for type-specific behavior.

## Bonus Challenges
1. Implement compile-time sorting of an array
2. Create a compile-time regular expression matcher (simple patterns)
3. Generate Fibonacci lookup table at compile time

## Common Mistakes

### 1. Non-constexpr in constexpr Context
```cpp
int runtime_value = 5;
constexpr int x = runtime_value;  // ERROR

// Solution: Ensure all dependencies are constexpr
constexpr int compile_value = 5;
constexpr int x = compile_value;  // OK
```

### 2. Forgetting constexpr on Member Functions
```cpp
class Bad {
    int x_;
public:
    constexpr Bad(int x) : x_(x) {}
    int get() const { return x_; }  // NOT constexpr!
};

constexpr Bad b(5);
constexpr int v = b.get();  // ERROR - get() is not constexpr

class Good {
    int x_;
public:
    constexpr Good(int x) : x_(x) {}
    constexpr int get() const { return x_; }  // constexpr!
};
```

### 3. Using Non-Literal Types
```cpp
constexpr std::string s = "hello";  // ERROR - std::string is not literal type

// std::string_view is constexpr in C++17
constexpr std::string_view sv = "hello";  // OK
```

### 4. Side Effects in constexpr Functions
```cpp
constexpr int bad_func() {
    std::cout << "Hello\n";  // ERROR - I/O not allowed
    return 42;
}

// constexpr functions must not have side effects when evaluated at compile time
```

### 5. Thinking constexpr Always Means Compile-Time
```cpp
constexpr int square(int n) { return n * n; }

int x = get_runtime_value();
int y = square(x);  // This is RUNTIME evaluation!

// constexpr means CAN be compile-time, not MUST be
// Use consteval in C++20 to force compile-time
```

## Expected Output
```
=== Compile-Time Math ===
factorial(5) = 120 (compile time)
fibonacci(10) = 55 (compile time)

=== Lookup Table ===
squares[7] = 49 (O(1) lookup)

=== constexpr Class ===
Fraction(3, 4) + Fraction(1, 4) = 1/1

=== if constexpr ===
Integer doubled: 84
Float squared: 9.8596
```

## Key Takeaways
- `constexpr` means "can be evaluated at compile time"
- C++14 allows loops and local variables in constexpr functions
- `if constexpr` enables compile-time branching
- constexpr classes need constexpr constructors and member functions
- Lookup tables computed at compile time are very efficient
- `consteval` (C++20) forces compile-time evaluation
- Standard library gains more constexpr support with each C++ version
