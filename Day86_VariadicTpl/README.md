# Day 86: Variadic Templates

## Learning Objectives
- Understand variadic templates and parameter packs
- Learn pack expansion patterns
- Implement recursive template functions
- Use fold expressions (C++17)
- Create flexible, type-safe variadic functions

## Concepts Covered

### What are Variadic Templates?
Variadic templates allow functions and classes to accept any number of template arguments:

```cpp
template <typename... Args>  // Template parameter pack
void print(Args... args) {   // Function parameter pack
    // Args is a pack of types
    // args is a pack of values
}

print(1, "hello", 3.14);  // Args = {int, const char*, double}
```

### Parameter Pack Syntax
- `typename... Args` - Template parameter pack (types)
- `Args... args` - Function parameter pack (values)
- `sizeof...(Args)` - Number of elements in pack

### Pack Expansion
The `...` operator expands a pack:
```cpp
template <typename... Args>
void example(Args... args) {
    // Pattern... expands the pattern for each element
    
    int arr[] = {args...};           // Simple expansion
    int arr2[] = {(args * 2)...};    // Expression expansion
    call(process(args)...);          // Function call expansion
}
```

### Recursive Pattern (Pre-C++17)
Process one element, recurse on the rest:

```cpp
// Base case
void print() { }

// Recursive case
template <typename T, typename... Rest>
void print(T first, Rest... rest) {
    std::cout << first << " ";
    print(rest...);  // Recurse with remaining arguments
}
```

### Fold Expressions (C++17)
Cleaner alternative to recursion:

```cpp
// Syntax: (pack op ... op init) or (init op ... op pack)

template <typename... Args>
auto sum(Args... args) {
    return (args + ...);        // Unary right fold: a1 + (a2 + (a3 + ...))
}

template <typename... Args>
auto sum_with_init(Args... args) {
    return (0 + ... + args);    // Binary left fold: ((0 + a1) + a2) + ...
}

template <typename... Args>
void print_all(Args... args) {
    (std::cout << ... << args); // Binary left fold with <<
}
```

### Fold Expression Types
| Type | Syntax | Expansion |
|------|--------|-----------|
| Unary right fold | `(pack op ...)` | `a1 op (a2 op (a3 op ...))` |
| Unary left fold | `(... op pack)` | `((a1 op a2) op a3) op ...` |
| Binary right fold | `(pack op ... op init)` | `a1 op (a2 op (... op init))` |
| Binary left fold | `(init op ... op pack)` | `((init op a1) op a2) op ...` |

### Variadic Class Templates
```cpp
template <typename... Types>
class Tuple {
    // Store multiple types
};

template <typename... Bases>
class MultipleInheritance : public Bases... {
    // Inherit from all base classes
};
```

### Perfect Forwarding with Packs
```cpp
template <typename... Args>
auto make_unique_wrapper(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}
```

### Index Sequences
For accessing pack elements by index:
```cpp
template <typename... Args, size_t... I>
void process_impl(std::tuple<Args...>& t, std::index_sequence<I...>) {
    (process(std::get<I>(t)), ...);
}

template <typename... Args>
void process_tuple(std::tuple<Args...>& t) {
    process_impl(t, std::index_sequence_for<Args...>{});
}
```

## Tasks

### Task 1: Variadic Print Function
Implement a `print` function that prints any number of arguments.

### Task 2: Sum Function with Fold Expressions
Create variadic sum, product, and logical operations using fold expressions.

### Task 3: Type-Safe Printf
Implement a simple type-safe printf replacement.

### Task 4: Tuple Implementation
Create a basic tuple class using variadic templates.

### Task 5: Variadic make_unique
Implement a factory function that creates objects with any constructor arguments.

## Bonus Challenges
1. Implement `std::invoke` using variadic templates
2. Create a compile-time type list with operations (append, remove, etc.)
3. Implement a variadic `compose` function that chains function calls

## Common Mistakes

### 1. Forgetting Pack Expansion
```cpp
// WRONG - no expansion
template <typename... Args>
void bad(Args... args) {
    call(args);  // Error: args is a pack, not a single value
}

// CORRECT
template <typename... Args>
void good(Args... args) {
    call(args...);  // Expand the pack
}
```

### 2. Incorrect Fold Expression for Empty Packs
```cpp
// Problem: empty pack with && or ||
template <typename... Args>
bool all(Args... args) {
    return (args && ...);  // Error if empty pack!
}

// Solution: Use binary fold with initial value
template <typename... Args>
bool all(Args... args) {
    return (true && ... && args);  // OK for empty pack (returns true)
}
```

### 3. Forgetting to Forward
```cpp
// WRONG - may copy or lose rvalue-ness
template <typename... Args>
void wrapper(Args&&... args) {
    target(args...);  // Args are lvalues here!
}

// CORRECT
template <typename... Args>
void wrapper(Args&&... args) {
    target(std::forward<Args>(args)...);  // Preserve value categories
}
```

### 4. Incorrect Expansion Context
```cpp
// WRONG - tries to expand in wrong place
template <typename... Args>
void bad(Args... args) {
    std::vector<int> v = {args...};  // OK only if all args are int
}

// Be explicit about what you're expanding
```

## Expected Output
```
=== Variadic Print ===
1 hello 3.14 true

=== Fold Expressions ===
sum(1, 2, 3, 4, 5) = 15
product(1, 2, 3, 4) = 24
all_true(true, true, true) = true
any_true(false, true, false) = true

=== Type-Safe Printf ===
Name: Alice, Age: 30, Score: 95.5

=== Make Unique ===
Created Person: Bob, 25
```

## Key Takeaways
- `typename... Args` declares a parameter pack
- `args...` expands a pack
- Fold expressions (C++17) simplify variadic operations
- Always use `std::forward<Args>(args)...` for perfect forwarding
- `sizeof...(Args)` gives pack size at compile time
- Empty packs need special handling in some fold expressions
