# Day 37: Exception Handling Basics (try/catch/throw)

## Learning Objectives
By the end of this lesson, you will:
- Understand why exceptions are needed for error handling
- Use `try`, `catch`, and `throw` keywords effectively
- Handle different exception types
- Know when to use exceptions vs error codes
- Implement proper exception safety

## Concepts Covered
- **try block**: Code that might throw an exception
- **catch block**: Code that handles the exception
- **throw statement**: Signals an error condition
- **Standard exceptions**: `std::exception` and derived classes
- **Exception propagation**: How exceptions move up the call stack
- **Stack unwinding**: Automatic cleanup during exceptions

## Key Syntax
```cpp
#include <stdexcept>

void divide(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Division by zero!");
    }
    return a / b;
}

try {
    int result = divide(10, 0);
} catch (const std::invalid_argument& e) {
    std::cerr << "Error: " << e.what() << "\n";
} catch (const std::exception& e) {
    std::cerr << "General error: " << e.what() << "\n";
} catch (...) {
    std::cerr << "Unknown error!\n";
}
```

## Standard Exception Hierarchy
```
std::exception
├── std::logic_error
│   ├── std::invalid_argument
│   ├── std::domain_error
│   ├── std::length_error
│   └── std::out_of_range
└── std::runtime_error
    ├── std::overflow_error
    ├── std::underflow_error
    └── std::range_error
```

## Tasks
1. Create functions that throw exceptions for invalid input
2. Write try-catch blocks to handle different exception types
3. Demonstrate exception propagation through function calls
4. Use standard exception classes appropriately
5. Implement a calculator with comprehensive error handling

## Bonus Challenges
- [ ] Implement exception-safe resource management (RAII)
- [ ] Create a function with a no-throw guarantee
- [ ] Handle exceptions in constructors
- [ ] Use `noexcept` specifier appropriately

## Common Mistakes to Avoid
1. **Catching by value** - Always catch by const reference
2. **Empty catch blocks** - At least log the error
3. **Throwing in destructors** - Can cause std::terminate
4. **Using exceptions for control flow** - Use for errors only
5. **Not ordering catch blocks properly** - Specific before general

## Exception vs Error Codes
| Exceptions | Error Codes |
|------------|-------------|
| Cannot be ignored | Can be ignored |
| Good for rare errors | Good for expected cases |
| Cleaner code flow | Requires checking after each call |
| Has overhead | No overhead |

## Key Takeaways
- Use exceptions for exceptional (unexpected) situations
- Catch by const reference to avoid slicing
- Order catch blocks from specific to general
- Always handle or rethrow - never swallow silently
- Consider exception safety in your designs
