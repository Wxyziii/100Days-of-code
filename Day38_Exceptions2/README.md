# Day 38: Custom Exception Classes

## Learning Objectives
By the end of this lesson, you will:
- Create custom exception classes that inherit from `std::exception`
- Store additional error information in exceptions
- Design exception hierarchies for your applications
- Use `noexcept` specifier for the `what()` method
- Implement exception chaining (nested exceptions)

## Concepts Covered
- **Custom Exceptions**: User-defined exception types
- **Exception Hierarchy**: Organizing exceptions by category
- **Error Context**: Storing filename, line number, error codes
- **what() method**: Override to provide error message
- **noexcept specifier**: Promise that a function won't throw
- **Nested Exceptions**: Wrapping one exception in another

## Key Syntax
```cpp
#include <exception>
#include <string>

class FileException : public std::exception {
    std::string message;
public:
    FileException(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Usage
throw FileException("Cannot open file: data.txt");
```

## Exception Design Guidelines
1. Inherit from `std::exception` or its subclasses
2. Override `what()` with `noexcept`
3. Store all relevant error information
4. Create a hierarchy for related exceptions
5. Provide constructors for different use cases

## Tasks
1. Create a custom `ValidationException` class
2. Build an exception hierarchy for a file system (FileException, ReadException, WriteException)
3. Create exceptions with error codes and context information
4. Implement an exception that stores multiple errors
5. Demonstrate exception chaining with nested exceptions

## Bonus Challenges
- [ ] Create an exception with stack trace information
- [ ] Implement serializable exceptions (can be logged/stored)
- [ ] Create a macro for throwing exceptions with file/line info
- [ ] Design an error reporting system using exceptions

## Common Mistakes to Avoid
1. **Forgetting noexcept on what()** - Destructors and what() should not throw
2. **Storing temporary references** - Copy data, don't store references
3. **Catching base when derived needed** - Order matters
4. **Too many exception types** - Balance granularity with simplicity
5. **Not providing what()** - Always give meaningful messages

## Key Takeaways
- Custom exceptions provide domain-specific error handling
- Always inherit from std::exception hierarchy
- Store enough context for debugging and recovery
- Use noexcept on what() - it should never throw
- Design exception hierarchies thoughtfully
