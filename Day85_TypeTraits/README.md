# Day 85: Type Traits & SFINAE Introduction

## Learning Objectives
- Understand type traits and compile-time type inspection
- Learn the basics of SFINAE (Substitution Failure Is Not An Error)
- Use `<type_traits>` header for compile-time decisions
- Implement basic type traits
- Apply `std::enable_if` for function overload selection

## Concepts Covered

### What are Type Traits?
Type traits are template classes that provide compile-time information about types:

```cpp
#include <type_traits>

std::is_integral<int>::value          // true
std::is_floating_point<double>::value // true
std::is_pointer<int*>::value          // true
std::is_same<int, int32_t>::value     // true (usually)
```

### C++17 `_v` Shorthand
Instead of `::value`, use the `_v` suffix:
```cpp
std::is_integral_v<int>           // true (shorter!)
std::is_same_v<int, long>         // false
```

### Categories of Type Traits

#### Primary Type Categories
```cpp
std::is_void<T>
std::is_null_pointer<T>
std::is_integral<T>
std::is_floating_point<T>
std::is_array<T>
std::is_pointer<T>
std::is_reference<T>
std::is_class<T>
std::is_function<T>
std::is_enum<T>
```

#### Composite Type Categories
```cpp
std::is_arithmetic<T>     // integral or floating point
std::is_fundamental<T>    // arithmetic, void, or nullptr_t
std::is_scalar<T>         // arithmetic, pointer, enum, nullptr_t, pointer-to-member
std::is_object<T>         // not function, not reference, not void
std::is_compound<T>       // array, function, pointer, reference, class, union, enum
```

#### Type Properties
```cpp
std::is_const<T>
std::is_volatile<T>
std::is_trivial<T>
std::is_standard_layout<T>
std::is_pod<T>            // deprecated in C++20
std::is_empty<T>
std::is_polymorphic<T>
std::is_abstract<T>
std::is_final<T>
```

#### Type Relationships
```cpp
std::is_same<T, U>
std::is_base_of<Base, Derived>
std::is_convertible<From, To>
std::is_assignable<T, U>
```

### Type Modifications
```cpp
std::remove_const<T>::type        // T without const
std::remove_reference<T>::type    // T without &/&&
std::add_pointer<T>::type         // T*
std::decay<T>::type               // Simulates pass-by-value

// C++14 _t suffix
std::remove_const_t<T>
std::remove_reference_t<T>
```

### SFINAE - Substitution Failure Is Not An Error
When template substitution fails, the compiler doesn't error - it just removes that overload from consideration:

```cpp
// Only enabled for integral types
template <typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
double_value(T val) {
    return val * 2;
}

// Only enabled for floating point types  
template <typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
double_value(T val) {
    return val * 2.0;
}

double_value(5);     // Calls integral version
double_value(3.14);  // Calls floating point version
```

### C++17 `if constexpr`
A cleaner alternative to SFINAE for compile-time branching:

```cpp
template <typename T>
auto process(T val) {
    if constexpr (std::is_integral_v<T>) {
        return val * 2;
    } else if constexpr (std::is_floating_point_v<T>) {
        return val * 2.0;
    } else {
        static_assert(always_false<T>, "Unsupported type");
    }
}
```

### Implementing Custom Type Traits
```cpp
// Check if type has a specific member
template <typename T, typename = void>
struct has_size : std::false_type {};

template <typename T>
struct has_size<T, std::void_t<decltype(std::declval<T>().size())>> 
    : std::true_type {};

// Usage
has_size<std::vector<int>>::value  // true
has_size<int>::value               // false
```

## Tasks

### Task 1: Using Standard Type Traits
Query and display various type traits for different types.

### Task 2: enable_if for Function Overloading
Create overloaded functions that work differently for different type categories.

### Task 3: if constexpr
Use `if constexpr` to implement type-dependent behavior.

### Task 4: Custom Type Trait
Implement a type trait to detect if a type has a specific member function.

### Task 5: Type Transformation
Use type transformations to implement a generic wrapper.

## Bonus Challenges
1. Implement `is_same` from scratch
2. Create a trait to detect if a type is iterable (has begin/end)
3. Implement a compile-time type list with type manipulation

## Common Mistakes

### 1. Forgetting ::value or ::type
```cpp
// WRONG
if (std::is_integral<T>) { }  // Always true (comparing type, not value)

// CORRECT
if (std::is_integral<T>::value) { }
if (std::is_integral_v<T>) { }
```

### 2. Using Type Traits at Runtime
```cpp
// Type traits are compile-time only
// This is evaluated at compile time, not runtime:
if constexpr (std::is_integral_v<T>) {
    // ...
}
```

### 3. SFINAE in Wrong Place
```cpp
// WRONG - SFINAE doesn't work on return type alone in this context
template <typename T>
std::enable_if_t<std::is_integral_v<T>, void>
func() { }

// CORRECT - use as default template parameter
template <typename T, 
          typename = std::enable_if_t<std::is_integral_v<T>>>
void func() { }
```

### 4. Forgetting decay for Universal References
```cpp
template <typename T>
void process(T&& val) {
    // T might be int& or const int&, not int
    if constexpr (std::is_integral_v<T>) { }  // May not work as expected
    
    // Use decay to get the underlying type
    if constexpr (std::is_integral_v<std::decay_t<T>>) { }  // Correct
}
```

## Expected Output
```
=== Type Traits Queries ===
int: is_integral=true, is_floating_point=false
double: is_integral=false, is_floating_point=true
std::string: is_class=true, is_trivial=false

=== SFINAE Overloading ===
print_type(42): Integer type: 42
print_type(3.14): Floating point type: 3.14
print_type("hello"): Other type

=== if constexpr ===
Processed int: doubled to 84
Processed double: squared to 9.8596
```

## Key Takeaways
- Type traits provide compile-time type information
- Use `_v` suffix in C++17+ for cleaner code
- SFINAE enables compile-time function overload selection
- `if constexpr` is cleaner than SFINAE for most use cases
- Custom type traits can detect member functions/types
- Always `decay` types from universal references
