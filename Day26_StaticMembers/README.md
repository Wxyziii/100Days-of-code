# Day 26: Static Members and Methods

## Learning Objectives
By the end of this day, you will:
- Understand static members vs instance members
- Declare and initialize static variables
- Create static methods
- Know when to use static members
- Implement common static patterns (counters, factories)

## Concepts

### What are Static Members?
**Static members** belong to the class itself, not to individual objects. All objects share the same static member.

```cpp
class Player {
public:
    std::string name;          // Instance member - each object has its own
    static int totalPlayers;   // Static member - shared by all objects
    
    Player(std::string n) : name(n) {
        totalPlayers++;        // Every new player increases the count
    }
};

// Initialize static member outside class
int Player::totalPlayers = 0;
```

### Instance vs Static Members

| Feature | Instance Member | Static Member |
|---------|-----------------|---------------|
| Belongs to | Each object | The class |
| Memory | One per object | One total |
| Access | Through object | Through class |
| `this` pointer | Available | Not available |

### Static Methods
Methods that don't need an object to be called:
```cpp
class MathUtils {
public:
    static int add(int a, int b) {
        return a + b;
    }
    
    static double PI;
};

double MathUtils::PI = 3.14159;

// Usage - no object needed!
int sum = MathUtils::add(5, 3);
```

### Static Method Limitations
- Cannot access non-static members
- Cannot use `this` pointer
- Cannot be virtual

### Common Use Cases
1. **Object counting**: Track how many objects exist
2. **Shared configuration**: Settings used by all objects
3. **Utility functions**: Math operations, conversions
4. **Factory methods**: Create objects in specific ways
5. **Singleton pattern**: Ensure only one instance exists

## Tasks

### Task 1: Object Counter
Create a class that tracks total number of instances created.

### Task 2: Shared Configuration
Create a `GameSettings` class with static members for volume, difficulty, etc.

### Task 3: Utility Class
Create a `StringUtils` class with static methods for string operations.

### Task 4: ID Generator
Create a class where each object gets a unique auto-incremented ID.

### Task 5: Simple Factory
Create a static factory method that creates objects with preset configurations.

## Bonus Challenges
1. Implement a singleton pattern for a `Logger` class
2. Create a `Cache` class with static storage for expensive computations
3. Track both total objects created and currently existing objects

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| `static int x = 5;` in class | Only const static allowed inline | Initialize outside class |
| `this->staticMember` | Static has no `this` | Use `ClassName::member` |
| Non-const static in header | Multiple definitions | Define in .cpp file |
| Accessing instance from static | No `this` available | Pass object as parameter |

## Key Takeaways
- Static members are shared across all objects
- Static methods can be called without creating an object
- Initialize static members outside the class definition
- Use `ClassName::member` to access static members
- Static is useful for counters, utilities, and shared state
- Tomorrow: Operator overloading to customize operators
