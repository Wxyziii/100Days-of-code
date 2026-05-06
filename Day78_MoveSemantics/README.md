# Day 78: Move Semantics & Rvalue References

## Learning Objectives
By the end of this lesson, you will:
- Understand lvalues vs rvalues
- Use rvalue references (&&)
- Implement move constructors and move assignment operators
- Use `std::move` to enable moving
- Understand perfect forwarding basics

## Concepts

### Lvalues and Rvalues
```cpp
int x = 10;        // x is an lvalue (has identity, addressable)
int y = x + 5;     // (x + 5) is an rvalue (temporary, no identity)

int* p = &x;       // OK: can take address of lvalue
// int* q = &(x+5); // Error: can't take address of rvalue

std::string getName() { return "Alice"; }
getName();         // rvalue - temporary returned value
```

### Rvalue References
```cpp
int&& rref = 10;           // OK: rvalue reference binds to rvalue
int&& rref2 = x;           // Error: can't bind rvalue ref to lvalue
int&& rref3 = std::move(x); // OK: std::move casts to rvalue

void process(int& x);      // Takes lvalues
void process(int&& x);     // Takes rvalues (temporaries)
```

### The Problem Move Semantics Solves
```cpp
std::vector<int> createLargeVector() {
    std::vector<int> v(1000000);
    return v;
}

// Without move semantics: expensive copy!
std::vector<int> result = createLargeVector();

// With move semantics: cheap move - just pointer swap
```

### Move Constructor & Move Assignment
```cpp
class Buffer {
    int* data;
    size_t size;
    
public:
    // Move constructor
    Buffer(Buffer&& other) noexcept 
        : data(other.data), size(other.size) {
        other.data = nullptr;  // Leave source in valid but empty state
        other.size = 0;
    }
    
    // Move assignment operator
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data;        // Clean up existing resource
            data = other.data;    // Steal from source
            size = other.size;
            other.data = nullptr; // Leave source empty
            other.size = 0;
        }
        return *this;
    }
};
```

### Rule of Five
If you define any of these, consider defining all five:
1. Destructor
2. Copy constructor
3. Copy assignment operator
4. Move constructor
5. Move assignment operator

```cpp
class Resource {
public:
    ~Resource();                                    // Destructor
    Resource(const Resource& other);                // Copy constructor
    Resource& operator=(const Resource& other);     // Copy assignment
    Resource(Resource&& other) noexcept;            // Move constructor
    Resource& operator=(Resource&& other) noexcept; // Move assignment
};
```

### std::move
`std::move` doesn't move - it casts to rvalue reference:
```cpp
std::string s1 = "Hello";
std::string s2 = std::move(s1);  // s1 is now in valid but unspecified state

// Don't use s1 after move (except to assign to it)
s1 = "New value";  // OK: assign new value
```

### When to Use std::move
```cpp
// Function taking by value - use move to avoid copy
void addToCollection(std::string name) {
    collection.push_back(std::move(name));  // Move into container
}

// Returning local - often unnecessary (NRVO)
std::string createString() {
    std::string s = "Hello";
    return s;  // Move or NRVO, don't use std::move here
}

// Moving member variables
class Wrapper {
    std::string data;
public:
    std::string extractData() {
        return std::move(data);  // Move member out
    }
};
```

### Perfect Forwarding (Advanced)
```cpp
template<typename T>
void wrapper(T&& arg) {
    // Forward preserves value category (lvalue/rvalue)
    actualFunction(std::forward<T>(arg));
}

// Without forward: arg is always lvalue inside wrapper
// With forward: preserves original value category
```

### noexcept and Move
Move operations should be noexcept when possible:
```cpp
// STL containers only use move if it's noexcept
Buffer(Buffer&& other) noexcept;  // Enable efficient container operations
```

## Tasks

### Task 1: Understanding Lvalues and Rvalues
Identify and work with lvalues and rvalues:
- Create examples of each
- Understand reference binding rules

### Task 2: Implement Move Operations
Create a class with move semantics:
- Move constructor
- Move assignment operator
- Compare with copy operations

### Task 3: Using std::move
Practice std::move in various scenarios:
- Moving into containers
- Moving function parameters
- Moving from temporary objects

### Task 4: Resource Management Class
Implement a complete resource-managing class:
- All Rule of Five members
- Proper noexcept specifications
- Demonstrate efficiency gains

## Bonus Challenges

1. **Perfect Forwarding**: Implement a factory function using perfect forwarding

2. **Move-Only Type**: Create a type that can only be moved, not copied

3. **Swap Optimization**: Implement an optimized swap using move semantics

## Common Mistakes

1. **Using moved-from objects**:
   ```cpp
   std::string s = "Hello";
   std::string t = std::move(s);
   std::cout << s.length();  // Valid but unspecified!
   ```

2. **std::move on return statement**:
   ```cpp
   std::string bad() {
       std::string s = "Hello";
       return std::move(s);  // Prevents NRVO! Don't do this.
   }
   ```

3. **Forgetting noexcept**:
   ```cpp
   // vector::push_back only moves if move is noexcept
   Buffer(Buffer&& other);           // Bad: might throw
   Buffer(Buffer&& other) noexcept;  // Good: can't throw
   ```

4. **Moving const objects**:
   ```cpp
   const std::string s = "Hello";
   std::string t = std::move(s);  // Actually copies! Can't move from const
   ```

5. **Not leaving moved-from object valid**:
   ```cpp
   Buffer(Buffer&& other) {
       data = other.data;
       // Forgot to null out other.data - double delete!
   }
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day78_MoveSemantics
```

## Additional Resources
- [cppreference: Move constructors](https://en.cppreference.com/w/cpp/language/move_constructor)
- [cppreference: std::move](https://en.cppreference.com/w/cpp/utility/move)
