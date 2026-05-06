# Day 84: Rule of Three/Five/Zero

## Learning Objectives
- Master the Rule of Three and understand when it applies
- Learn the Rule of Five for move semantics
- Understand the Rule of Zero and its benefits
- Implement copy and move operations correctly
- Know when to use `= default` and `= delete`

## Concepts Covered

### The Problem: Resource Owning Classes
When a class owns a resource (heap memory, file handle, etc.), the compiler-generated special member functions do the wrong thing:

```cpp
class Bad {
    int* data;
public:
    Bad() : data(new int(42)) {}
    ~Bad() { delete data; }
    // Compiler generates: Bad(const Bad&) and operator=
    // These do SHALLOW COPIES - causing double delete!
};

Bad a;
Bad b = a;  // b.data points to same memory as a.data
// When both destructors run -> double delete -> CRASH
```

### The Rule of Three (C++98)
If you define any of these, you probably need to define all three:
1. **Destructor**
2. **Copy Constructor**
3. **Copy Assignment Operator**

```cpp
class RuleOfThree {
    int* data;
    size_t size;
public:
    // Constructor
    RuleOfThree(size_t n) : data(new int[n]), size(n) {}
    
    // 1. Destructor
    ~RuleOfThree() { delete[] data; }
    
    // 2. Copy Constructor - deep copy
    RuleOfThree(const RuleOfThree& other) 
        : data(new int[other.size]), size(other.size) {
        std::copy(other.data, other.data + size, data);
    }
    
    // 3. Copy Assignment - deep copy with self-assignment check
    RuleOfThree& operator=(const RuleOfThree& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            std::copy(other.data, other.data + size, data);
        }
        return *this;
    }
};
```

### The Rule of Five (C++11)
With move semantics, add two more:
4. **Move Constructor**
5. **Move Assignment Operator**

```cpp
class RuleOfFive {
    int* data;
    size_t size;
public:
    RuleOfFive(size_t n) : data(new int[n]), size(n) {}
    ~RuleOfFive() { delete[] data; }
    
    // Copy constructor
    RuleOfFive(const RuleOfFive& other)
        : data(new int[other.size]), size(other.size) {
        std::copy(other.data, other.data + size, data);
    }
    
    // Copy assignment (copy-and-swap idiom)
    RuleOfFive& operator=(RuleOfFive other) {  // Pass by value!
        swap(*this, other);
        return *this;
    }
    
    // 4. Move constructor
    RuleOfFive(RuleOfFive&& other) noexcept 
        : data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }
    
    // 5. Move assignment
    RuleOfFive& operator=(RuleOfFive&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }
    
    friend void swap(RuleOfFive& a, RuleOfFive& b) noexcept {
        using std::swap;
        swap(a.data, b.data);
        swap(a.size, b.size);
    }
};
```

### The Rule of Zero (Modern C++)
**Best practice**: Design classes so they don't need custom special members.

Use RAII types (smart pointers, standard containers) to manage resources:

```cpp
class RuleOfZero {
    std::unique_ptr<int[]> data;
    size_t size;
public:
    RuleOfZero(size_t n) : data(std::make_unique<int[]>(n)), size(n) {}
    
    // No destructor needed - unique_ptr handles it
    // No copy needed - unique_ptr makes class move-only by default
    // No move needed - compiler generates correct move operations
};
```

### Copy-and-Swap Idiom
A safe, elegant way to implement copy assignment:

```cpp
class Widget {
    int* data;
public:
    // Pass by VALUE triggers copy constructor
    Widget& operator=(Widget other) {
        swap(*this, other);
        return *this;
    }
    
    friend void swap(Widget& a, Widget& b) noexcept {
        using std::swap;
        swap(a.data, b.data);
    }
};
```

Benefits:
- Automatically handles self-assignment
- Strong exception guarantee
- Reuses copy constructor logic

### When to Use Each Rule

| Situation | Rule |
|-----------|------|
| Class owns raw resources | Rule of Five |
| Class uses only RAII members | Rule of Zero |
| Need to disable copy/move | Use `= delete` |
| Want compiler defaults explicitly | Use `= default` |

## Tasks

### Task 1: Implement Rule of Three
Create a `DynamicArray` class that properly implements the Rule of Three.

### Task 2: Upgrade to Rule of Five
Extend `DynamicArray` with move constructor and move assignment for efficiency.

### Task 3: Copy-and-Swap Idiom
Implement copy assignment using the copy-and-swap idiom.

### Task 4: Rule of Zero
Refactor `DynamicArray` to use `std::unique_ptr` and apply the Rule of Zero.

### Task 5: Move-Only Class
Create a class that can be moved but not copied (like `std::unique_ptr`).

## Bonus Challenges
1. Implement a `SharedBuffer` class with reference counting (like `shared_ptr`)
2. Create a class that is copyable but not movable (rare but possible)
3. Implement the "pimpl" idiom with proper special members

## Common Mistakes

### 1. Forgetting Self-Assignment Check
```cpp
// BAD - crashes on self-assignment
Widget& operator=(const Widget& other) {
    delete data;          // Deletes our own data!
    data = new int(*other.data);  // other.data is now invalid!
    return *this;
}

// GOOD
Widget& operator=(const Widget& other) {
    if (this != &other) {
        delete data;
        data = new int(*other.data);
    }
    return *this;
}

// BEST - copy-and-swap handles it automatically
```

### 2. Not Marking Move Operations noexcept
```cpp
// BAD - std::vector won't use your move constructor!
Widget(Widget&& other) { ... }

// GOOD
Widget(Widget&& other) noexcept { ... }
```

### 3. Leaving Moved-From Object in Invalid State
```cpp
// BAD
Widget(Widget&& other) : data(other.data) {
    // other.data still points to our memory!
}

// GOOD
Widget(Widget&& other) noexcept : data(other.data) {
    other.data = nullptr;  // Leave in valid state
}
```

### 4. Implementing Only Some Operations
```cpp
// BAD - defines destructor but not copy operations
class Leaky {
    int* ptr;
public:
    Leaky() : ptr(new int) {}
    ~Leaky() { delete ptr; }
    // Compiler generates default copy -> DOUBLE DELETE
};
```

## Expected Output
```
=== Rule of Three ===
Original: [1, 2, 3, 4, 5]
Copy constructed: [1, 2, 3, 4, 5]
Copy assigned: [1, 2, 3, 4, 5]

=== Rule of Five ===
Move constructed (no allocation)
Move assigned (no allocation)
Original after move: [empty]

=== Rule of Zero ===
Zero boilerplate, same safety!
```

## Key Takeaways
- If you define destructor, copy ctor, or copy assignment → define all three (Rule of Three)
- In modern C++, also consider move operations (Rule of Five)
- Prefer using RAII members so you need none of these (Rule of Zero)
- Use `= default` for clarity, `= delete` to disable operations
- Move operations should be `noexcept` for container optimization
- Copy-and-swap is the safest way to implement assignment
