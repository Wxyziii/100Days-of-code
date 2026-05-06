# Day 25: Getters & Setters Design Pattern

## Learning Objectives
By the end of this day, you will:
- Understand the getter/setter pattern
- Implement getters with proper return types
- Implement setters with validation
- Know when to use getters vs direct access
- Apply the pattern to real-world scenarios

## Concepts

### What are Getters and Setters?
**Getters** (accessors) return the value of private members.
**Setters** (mutators) modify the value of private members.

```cpp
class Person {
private:
    std::string name;
    int age;
    
public:
    // Getter for name
    std::string getName() const {
        return name;
    }
    
    // Setter for name
    void setName(const std::string& newName) {
        name = newName;
    }
    
    // Getter for age
    int getAge() const {
        return age;
    }
    
    // Setter for age with validation
    void setAge(int newAge) {
        if (newAge >= 0 && newAge <= 150) {
            age = newAge;
        }
    }
};
```

### Why Use Getters/Setters?

1. **Validation**: Check values before setting
2. **Read-only access**: Provide getter without setter
3. **Computed properties**: Calculate values on-the-fly
4. **Debugging**: Add logging when values change
5. **Flexibility**: Change internal representation later

### Best Practices

```cpp
class Rectangle {
private:
    double width;
    double height;
    
public:
    // Return by value for primitives
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    
    // Return by const reference for objects (efficient)
    const std::string& getName() const { return name; }
    
    // Computed property (no stored value)
    double getArea() const { return width * height; }
    
    // Setter with validation
    void setWidth(double w) {
        if (w > 0) width = w;
    }
};
```

### The `const` Keyword
Mark getters as `const` to indicate they don't modify the object:
```cpp
std::string getName() const;  // Can be called on const objects
```

### When NOT to Use Getters/Setters
- Simple data containers (use struct)
- Performance-critical inner loops
- When direct access is needed for compatibility

## Tasks

### Task 1: Basic Getter/Setter
Create a `Product` class with private name and price, with getters and setters.

### Task 2: Validation in Setter
Create an `Email` class that validates email format in the setter.

### Task 3: Read-Only Property
Create a `Counter` class with read-only count (getter only, no setter).

### Task 4: Computed Property
Create a `Circle` class where area and circumference are computed (no stored value).

### Task 5: Chained Setters
Implement setters that return `*this` to allow method chaining.

## Bonus Challenges
1. Create a `Password` class with a setter that enforces strength requirements
2. Implement a `TimeSpan` class with computed hours, minutes, seconds from total seconds
3. Create lazy initialization - compute and cache expensive values only when first accessed

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Non-const getter | Can't call on const objects | Add `const` qualifier |
| Returning reference to private | Breaks encapsulation | Return by value or const ref |
| No validation in setter | Invalid data gets through | Always validate input |
| Getter/setter for everything | Over-engineering | Only when needed |

## Key Takeaways
- Getters provide controlled read access to private data
- Setters allow validation before changing data
- Use `const` on getters that don't modify the object
- Not every member needs a getter and setter
- Computed properties don't store data
- Tomorrow: Static members shared across all objects
