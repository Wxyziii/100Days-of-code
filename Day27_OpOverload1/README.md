# Day 27: Operator Overloading Basics (+, -, ==)

## Learning Objectives
By the end of this day, you will:
- Understand what operator overloading is
- Overload arithmetic operators (+, -, *, /)
- Overload comparison operators (==, !=, <, >)
- Know the difference between member and non-member overloading
- Follow best practices for operator overloading

## Concepts

### What is Operator Overloading?
**Operator overloading** lets you define custom behavior for operators when used with your classes.

```cpp
Vector2D a(1, 2);
Vector2D b(3, 4);
Vector2D c = a + b;  // Wouldn't work without overloading!
```

### Syntax
```cpp
class Vector2D {
public:
    double x, y;
    
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}
    
    // Overload + operator (member function)
    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }
};
```

### Member vs Non-Member Overloading

**Member function** (left operand is `this`):
```cpp
class Number {
    int value;
public:
    Number operator+(const Number& other) const {
        return Number(value + other.value);
    }
};
```

**Non-member function** (both operands are parameters):
```cpp
Number operator+(const Number& a, const Number& b) {
    return Number(a.getValue() + b.getValue());
}
```

### Common Operators to Overload

| Operator | Use Case | Return Type |
|----------|----------|-------------|
| `+` `-` `*` `/` | Math operations | New object |
| `==` `!=` | Equality comparison | bool |
| `<` `>` `<=` `>=` | Ordering | bool |
| `+=` `-=` | Compound assignment | Reference to `*this` |

### Comparison Operators
```cpp
class Point {
public:
    int x, y;
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Point& other) const {
        return !(*this == other);  // Reuse == operator
    }
    
    bool operator<(const Point& other) const {
        // Compare by distance from origin, for example
        return (x*x + y*y) < (other.x*other.x + other.y*other.y);
    }
};
```

## Tasks

### Task 1: Overload + Operator
Create a `Money` class and overload `+` to add two Money objects.

### Task 2: Overload - Operator  
Add subtraction operator to the Money class.

### Task 3: Overload == and !=
Add equality comparison operators to the Money class.

### Task 4: Overload < and > 
Add less-than and greater-than operators for Money comparison.

### Task 5: Create a Fraction Class
Create a `Fraction` class with +, -, ==, and simplification.

## Bonus Challenges
1. Overload compound operators (`+=`, `-=`)
2. Implement `*` and `/` for Fraction class
3. Create a `Complex` number class with full arithmetic support

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Returning reference to local | Dangling reference | Return by value |
| Missing `const` on comparison | Can't compare const objects | Add `const` qualifier |
| Not implementing `!=` | Incomplete interface | Implement in terms of `==` |
| Changing `this` in `+` | Wrong semantics | `+` returns new object |

## Best Practices
- Use `const` for operators that don't modify
- Implement `!=` using `==`: `return !(*this == other);`
- Return new objects for `+`, `-`, `*`, `/`
- Return `*this` for `+=`, `-=`, `*=`, `/=`
- Consider symmetry: if `a + b` works, `b + a` should too

## Key Takeaways
- Operators are just functions with special syntax
- Overload operators to make your classes intuitive
- Follow conventions for return types
- Tomorrow: Advanced operators (<<, [], ())
