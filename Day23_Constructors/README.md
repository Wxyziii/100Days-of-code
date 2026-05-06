# Day 23: Constructors & Destructors

## Learning Objectives
By the end of this day, you will:
- Understand constructors and their purpose
- Create default and parameterized constructors
- Use member initializer lists
- Understand destructors and when they're called
- Know the difference between constructors types

## Concepts

### What is a Constructor?
A **constructor** is a special member function that automatically runs when an object is created. It initializes the object's state.

```cpp
class Player {
public:
    std::string name;
    int health;
    
    // Default constructor
    Player() {
        name = "Unknown";
        health = 100;
    }
    
    // Parameterized constructor
    Player(std::string n, int h) {
        name = n;
        health = h;
    }
};
```

### Constructor Rules
- Same name as the class
- No return type (not even `void`)
- Called automatically when object is created
- Can be overloaded (multiple constructors)

### Member Initializer List
More efficient way to initialize members:
```cpp
class Player {
public:
    std::string name;
    int health;
    
    // Using initializer list (preferred)
    Player(std::string n, int h) : name(n), health(h) {
        // Constructor body (if needed)
    }
};
```

### Why Use Initializer Lists?
- **Required** for `const` members and references
- **More efficient** - initializes directly, no assignment
- **Required** for members without default constructors

### Destructors
A **destructor** is called automatically when an object is destroyed:
```cpp
class FileHandler {
public:
    FileHandler() {
        std::cout << "Opening file..." << std::endl;
    }
    
    ~FileHandler() {  // Destructor: ~ before class name
        std::cout << "Closing file..." << std::endl;
    }
};
```

### When Destructors Run
- Local objects: when they go out of scope
- Dynamic objects: when `delete` is called
- Program end: global/static objects

## Tasks

### Task 1: Create Default Constructor
Create a `Rectangle` class with a default constructor that initializes width=1 and height=1.

### Task 2: Create Parameterized Constructor
Add a constructor that takes width and height as parameters.

### Task 3: Use Member Initializer List
Create a `Student` class using initializer list for name (string) and id (const int).

### Task 4: Add a Destructor
Add a destructor to a `Logger` class that prints "Logger destroyed" when called.

### Task 5: Track Object Count
Create a class that uses constructor/destructor to track how many objects exist.

## Bonus Challenges
1. Create a `Date` class with validation in the constructor
2. Implement copy constructor for a `DynamicArray` class
3. Create a class that logs all constructor/destructor calls with timestamps

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| `Player p();` | Declares function, not object | Use `Player p;` or `Player p{};` |
| Return type on constructor | Syntax error | Constructors have no return type |
| Initializer list order | Members initialized in declaration order | Match list order to declaration |
| Forgetting virtual destructor | Memory leaks with inheritance | Add `virtual` for base classes |

## Key Takeaways
- Constructors initialize objects when they're created
- Use initializer lists for efficiency and const members
- Destructors clean up when objects are destroyed
- C++ manages object lifetime automatically for stack objects
- Tomorrow: Access modifiers to protect your data
