# Day 74: Function Templates

## Learning Objectives
By the end of this lesson, you will:
- Understand the need for and basics of templates
- Create function templates with single and multiple type parameters
- Understand template argument deduction
- Use explicit template specialization
- Master non-type template parameters

## Concepts

### Why Templates?
Without templates, you'd need to write separate functions for each type:
```cpp
int max(int a, int b) { return (a > b) ? a : b; }
double max(double a, double b) { return (a > b) ? a : b; }
std::string max(std::string a, std::string b) { return (a > b) ? a : b; }
// ... tedious and error-prone
```

### Basic Function Template
```cpp
template<typename T>
T max(T a, T b) {
    return (a > b) ? a : b;
}

// Usage - type deduced automatically
int i = max(3, 7);           // T = int
double d = max(3.14, 2.72);  // T = double
std::string s = max(std::string("apple"), std::string("banana"));  // T = string

// Explicit type specification
auto x = max<double>(3, 7.5);  // Forces T = double
```

### typename vs class
Both are interchangeable in template parameters:
```cpp
template<typename T>  // Modern style
template<class T>     // Older style, still valid
```

### Multiple Type Parameters
```cpp
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

// C++14 and later: simpler with auto return
template<typename T, typename U>
auto add(T a, U b) {
    return a + b;
}

auto result = add(3, 4.5);  // T=int, U=double, returns double
```

### Template Argument Deduction
The compiler deduces types from function arguments:
```cpp
template<typename T>
void print(const T& value) {
    std::cout << value << std::endl;
}

print(42);       // T deduced as int
print(3.14);     // T deduced as double
print("hello");  // T deduced as const char*
```

### Non-Type Template Parameters
Templates can take constant values as parameters:
```cpp
template<typename T, int Size>
class FixedArray {
    T data[Size];
public:
    int size() const { return Size; }
};

template<int N>
int factorial() {
    if constexpr (N <= 1) return 1;
    else return N * factorial<N-1>();
}

int f5 = factorial<5>();  // Computed at compile time! = 120
```

### Template Specialization
Provide specific implementation for particular types:
```cpp
// Primary template
template<typename T>
bool isZero(T value) {
    return value == 0;
}

// Specialization for double (handle floating-point comparison)
template<>
bool isZero<double>(double value) {
    return std::abs(value) < 1e-10;
}

// Specialization for const char*
template<>
bool isZero<const char*>(const char* value) {
    return value == nullptr || value[0] == '\0';
}
```

### SFINAE and Constraints (C++20)
```cpp
// C++20 concepts
template<typename T>
concept Numeric = std::is_arithmetic_v<T>;

template<Numeric T>
T square(T value) {
    return value * value;
}

// Pre-C++20: SFINAE with enable_if
template<typename T>
typename std::enable_if<std::is_arithmetic<T>::value, T>::type
square(T value) {
    return value * value;
}
```

## Tasks

### Task 1: Basic Function Templates
Create templates for:
- `minimum` - returns smaller of two values
- `swap` - exchanges two values
- `clamp` - limits value to a range

### Task 2: Multi-Type Templates
Create templates that work with different types:
- `convert` - converts between types
- `compare` - compares values of different types
- `makeArray` - creates array from variadic arguments

### Task 3: Template Specialization
Create specialized templates:
- `print` with specialization for bool (print "true"/"false")
- `isEqual` with specialization for floating-point
- `toString` with various type specializations

### Task 4: Non-Type Parameters
Create templates using non-type parameters:
- `power<N>` - compile-time power calculation
- `FixedString<N>` - string with fixed max length
- `repeat<N>` - repeats an operation N times

## Bonus Challenges

1. **Variadic Templates**: Create a function template that takes any number of arguments and prints them all

2. **Recursive Templates**: Implement compile-time fibonacci calculation

3. **Type Traits**: Create your own `is_pointer` type trait

## Common Mistakes

1. **Forgetting template definition visibility**:
   ```cpp
   // header.h
   template<typename T> T max(T a, T b);  // Declaration only
   
   // source.cpp
   template<typename T> T max(T a, T b) { ... }  // Not visible!
   
   // Fix: Put template definitions in headers
   ```

2. **Type deduction ambiguity**:
   ```cpp
   template<typename T>
   T max(T a, T b);
   
   max(1, 2.0);  // Error! T cannot be both int and double
   // Fix: max<double>(1, 2.0) or use two type parameters
   ```

3. **Missing typename in dependent types**:
   ```cpp
   template<typename T>
   void foo() {
       T::iterator it;          // Error: is 'iterator' a type?
       typename T::iterator it; // Correct
   }
   ```

4. **Template instantiation errors**:
   ```cpp
   template<typename T>
   void sort(T& container) {
       // Uses operator< on elements
   }
   
   struct NoCompare {};
   std::vector<NoCompare> v;
   sort(v);  // Error: No operator< for NoCompare
   // Fix: Ensure type meets requirements
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day74_FuncTemplates
```

## Additional Resources
- [cppreference: Function templates](https://en.cppreference.com/w/cpp/language/function_template)
- [cppreference: Template argument deduction](https://en.cppreference.com/w/cpp/language/template_argument_deduction)
