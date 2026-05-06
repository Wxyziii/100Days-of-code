# Day 72: Lambda Expressions

## Learning Objectives
By the end of this lesson, you will:
- Understand lambda syntax and components
- Use different capture modes (by value, by reference, mixed)
- Create generic lambdas with auto parameters
- Understand mutable lambdas and their use cases
- Use lambdas with STL algorithms effectively

## Concepts

### Lambda Syntax
A lambda expression creates an anonymous function object:
```cpp
[capture](parameters) -> return_type { body }
```

**Components:**
- `[capture]` - What external variables to access
- `(parameters)` - Function parameters (optional if empty)
- `-> return_type` - Return type (usually deduced, optional)
- `{ body }` - Function body

### Basic Examples
```cpp
// Simple lambda
auto greet = []() { std::cout << "Hello!"; };
greet();  // Prints: Hello!

// Lambda with parameters
auto add = [](int a, int b) { return a + b; };
int sum = add(3, 4);  // sum = 7

// Explicit return type
auto divide = [](int a, int b) -> double { return static_cast<double>(a) / b; };
```

### Capture Modes
```cpp
int x = 10;
int y = 20;

// Capture by value (copy)
auto f1 = [x]() { return x; };  // x is copied

// Capture by reference
auto f2 = [&x]() { x++; };  // Can modify x

// Capture all by value
auto f3 = [=]() { return x + y; };  // Both copied

// Capture all by reference
auto f4 = [&]() { x++; y++; };  // Both by reference

// Mixed capture
auto f5 = [=, &x]() { x = y; };  // y by value, x by reference
auto f6 = [&, x]() { return x + y; };  // x by value, y by reference
```

### Mutable Lambdas
By default, captured-by-value variables are const in the lambda body:
```cpp
int counter = 0;
auto increment = [counter]() mutable {
    return ++counter;  // Modifies the copy, not original
};

std::cout << increment();  // 1
std::cout << increment();  // 2
std::cout << counter;      // Still 0!
```

### Generic Lambdas (C++14+)
Use `auto` for parameters to create template-like lambdas:
```cpp
auto print = [](const auto& value) {
    std::cout << value << std::endl;
};

print(42);        // Works with int
print(3.14);      // Works with double
print("Hello");   // Works with string
```

### Lambdas with STL Algorithms
```cpp
std::vector<int> nums = {1, 5, 3, 4, 2};

// Sort descending
std::sort(nums.begin(), nums.end(), [](int a, int b) {
    return a > b;
});

// Find first even number
auto it = std::find_if(nums.begin(), nums.end(), [](int n) {
    return n % 2 == 0;
});

// Count elements greater than threshold
int threshold = 3;
int count = std::count_if(nums.begin(), nums.end(), [threshold](int n) {
    return n > threshold;
});
```

### Immediately Invoked Lambda Expression (IILE)
```cpp
// Initialize complex const variable
const auto config = []() {
    Config c;
    c.load("settings.ini");
    c.validate();
    return c;
}();  // Note the () - invokes immediately
```

## Tasks

### Task 1: Basic Lambdas
Create lambdas for:
- Mathematical operations
- String manipulation
- Predicate functions (return bool)

### Task 2: Capture Modes
Demonstrate different capture modes:
- Capture by value vs reference
- Mixed captures
- Mutable lambdas

### Task 3: Lambdas with Algorithms
Use lambdas with:
- `std::sort` with custom comparators
- `std::find_if` for complex searches
- `std::transform` for data processing
- `std::partition` to split collections

### Task 4: Generic Lambdas
Create versatile generic lambdas for:
- Printing any type
- Comparing any comparable types
- Processing containers of different types

## Bonus Challenges

1. **Lambda Recursion**: Create a recursive lambda (hint: use `std::function` or C++23's deducing this)

2. **Closure State Machine**: Implement a simple state machine using mutable lambdas

3. **Lambda Factory**: Create a function that returns lambdas with different behaviors based on parameters

## Common Mistakes

1. **Dangling reference capture**:
   ```cpp
   std::function<int()> createBadLambda() {
       int local = 42;
       return [&local]() { return local; };  // DANGER: local dies!
   }
   // Fix: capture by value [local] or [=]
   ```

2. **Forgetting mutable**:
   ```cpp
   int x = 0;
   auto f = [x]() { return ++x; };  // Error: x is const
   auto f = [x]() mutable { return ++x; };  // OK
   ```

3. **Capture by value doesn't update**:
   ```cpp
   int x = 10;
   auto f = [x]() { return x; };
   x = 20;
   f();  // Returns 10, not 20!
   ```

4. **Implicit capture of `this`**:
   ```cpp
   class MyClass {
       int value = 42;
       auto getLambda() {
           return [=]() { return value; };  // Captures 'this', not value!
           // If object dies, lambda has dangling this pointer
           // C++20: Use [=, this] to be explicit
       }
   };
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day72_Lambdas
```

## Additional Resources
- [cppreference: Lambda expressions](https://en.cppreference.com/w/cpp/language/lambda)
- [C++ Core Guidelines: F.50-52](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#f50-use-a-lambda-when-a-function-wont-do-to-capture-local-variables-or-to-write-a-local-function)
