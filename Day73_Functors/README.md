# Day 73: Function Objects (Functors) and std::function

## Learning Objectives
By the end of this lesson, you will:
- Understand function objects (functors) and their advantages
- Create custom functors with operator()
- Use standard library functors from `<functional>`
- Master `std::function` as a generic callable wrapper
- Compare functors, lambdas, and function pointers

## Concepts

### What is a Functor?
A functor (function object) is any object that can be called like a function:
```cpp
struct Multiplier {
    int factor;
    
    Multiplier(int f) : factor(f) {}
    
    int operator()(int x) const {
        return x * factor;
    }
};

Multiplier times5(5);
int result = times5(10);  // Calls operator(), result = 50
```

### Why Functors?
1. **State**: Can maintain state between calls
2. **Inline**: Often inlined by compiler (faster than function pointers)
3. **Type Safety**: Each functor has its own type
4. **Configurability**: Can be configured via constructor

### Standard Library Functors
`<functional>` provides many useful functors:
```cpp
#include <functional>

std::plus<int> add;           // add(3, 4) = 7
std::minus<int> subtract;     // subtract(10, 3) = 7
std::multiplies<int> mult;    // mult(3, 4) = 12
std::divides<int> div;        // div(12, 4) = 3
std::modulus<int> mod;        // mod(10, 3) = 1
std::negate<int> neg;         // neg(5) = -5

std::equal_to<int> eq;        // eq(3, 3) = true
std::not_equal_to<int> neq;   // neq(3, 4) = true
std::greater<int> gt;         // gt(5, 3) = true
std::less<int> lt;            // lt(3, 5) = true
std::greater_equal<int> ge;   // ge(5, 5) = true
std::less_equal<int> le;      // le(3, 5) = true

std::logical_and<bool> land;  // land(true, false) = false
std::logical_or<bool> lor;    // lor(true, false) = true
std::logical_not<bool> lnot;  // lnot(true) = false
```

### Transparent Comparators (C++14)
Use `std::less<>` (void template) for heterogeneous comparison:
```cpp
std::set<std::string, std::less<>> mySet;
mySet.find("literal");  // Works without creating temp string
```

### std::function
A general-purpose polymorphic function wrapper:
```cpp
#include <functional>

// Can hold any callable with signature: int(int, int)
std::function<int(int, int)> operation;

// Assign a lambda
operation = [](int a, int b) { return a + b; };
std::cout << operation(3, 4);  // 7

// Assign a function pointer
int multiply(int a, int b) { return a * b; }
operation = multiply;
std::cout << operation(3, 4);  // 12

// Assign a functor
operation = std::multiplies<int>();
std::cout << operation(3, 4);  // 12
```

### std::bind (Legacy, prefer lambdas)
Creates function wrappers with bound arguments:
```cpp
void print(int a, int b, int c) {
    std::cout << a << " " << b << " " << c;
}

using namespace std::placeholders;
auto bound = std::bind(print, 1, _2, _1);  // Reorder args
bound(3, 2);  // Prints: 1 2 3
```

### Functor vs Lambda vs Function Pointer
| Feature | Functor | Lambda | Function Ptr |
|---------|---------|--------|--------------|
| State | Yes | Yes | No |
| Inline | Yes | Yes | Rarely |
| Syntax | Verbose | Concise | Verbose |
| Type | Named | Unique | Named |

## Tasks

### Task 1: Custom Functors
Create functors for:
- Mathematical operations with configurable state
- Predicates for filtering
- Transformers for data manipulation

### Task 2: STL Functors
Use standard library functors with:
- Sorting with `std::greater`
- Accumulating with `std::multiplies`
- Transforming with `std::negate`

### Task 3: std::function
Practice `std::function` with:
- Callbacks
- Event handlers
- Strategy pattern
- Storing different callable types

### Task 4: Functor State
Create stateful functors:
- Running average calculator
- ID generator
- Rate limiter

## Bonus Challenges

1. **Composable Functors**: Create a system to compose functors (f∘g where h(x) = f(g(x)))

2. **Memoizing Functor**: Create a functor that caches results

3. **Pipeline Functor**: Build a data processing pipeline using functors

## Common Mistakes

1. **std::function overhead**:
   ```cpp
   // Avoid in tight loops
   std::function<int(int)> f = [](int x) { return x * x; };
   // Use auto when type erasure isn't needed
   auto f = [](int x) { return x * x; };  // Zero overhead
   ```

2. **Forgetting const on operator()**:
   ```cpp
   struct Bad {
       int operator()(int x) { return x; }  // Non-const
   };
   // Problem with algorithms that take const& to functor
   ```

3. **Empty std::function call**:
   ```cpp
   std::function<void()> f;  // Empty
   f();  // Throws std::bad_function_call!
   // Always check: if (f) f();
   ```

4. **Bind placeholders scope**:
   ```cpp
   using std::placeholders::_1;  // Or use namespace
   // NOT: using namespace std;  // _1 conflicts
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day73_Functors
```

## Additional Resources
- [cppreference: Function objects](https://en.cppreference.com/w/cpp/utility/functional)
- [cppreference: std::function](https://en.cppreference.com/w/cpp/utility/functional/function)
