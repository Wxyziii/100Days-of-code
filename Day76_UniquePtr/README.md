# Day 76: Smart Pointers - std::unique_ptr

## Learning Objectives
By the end of this lesson, you will:
- Understand RAII and automatic memory management
- Use `std::unique_ptr` for exclusive ownership
- Transfer ownership with `std::move`
- Use `std::make_unique` for safe construction
- Understand custom deleters

## Concepts

### The Problem with Raw Pointers
```cpp
void problematic() {
    int* ptr = new int(42);
    
    if (someCondition) {
        return;  // Memory leak!
    }
    
    process(ptr);  // Might throw - memory leak!
    
    delete ptr;  // Only reached in best case
}
```

### RAII (Resource Acquisition Is Initialization)
Smart pointers use RAII: the destructor automatically frees resources.
```cpp
void safe() {
    std::unique_ptr<int> ptr = std::make_unique<int>(42);
    
    if (someCondition) {
        return;  // ptr automatically deleted
    }
    
    process(ptr.get());  // If this throws, ptr still deleted
    
    // No manual delete needed - automatic cleanup
}
```

### std::unique_ptr Basics
```cpp
#include <memory>

// Creating unique_ptr
std::unique_ptr<int> p1(new int(42));           // Direct construction
std::unique_ptr<int> p2 = std::make_unique<int>(42);  // Preferred!

// Access the managed object
std::cout << *p2 << std::endl;      // Dereference: 42
std::cout << p2.get() << std::endl; // Get raw pointer (for C APIs)

// Check if valid
if (p2) {  // or p2 != nullptr
    std::cout << "p2 is valid" << std::endl;
}

// Release ownership (returns raw pointer, unique_ptr becomes null)
int* raw = p2.release();
delete raw;  // Now you're responsible

// Reset (delete current and take new)
p1.reset(new int(100));  // Delete old, manage new
p1.reset();              // Delete and become null
```

### Exclusive Ownership
`unique_ptr` cannot be copied - only moved:
```cpp
std::unique_ptr<int> p1 = std::make_unique<int>(42);

// std::unique_ptr<int> p2 = p1;        // ERROR: Copy not allowed!
std::unique_ptr<int> p2 = std::move(p1); // OK: Move transfers ownership

// Now p1 is null, p2 owns the object
```

### Using with Classes
```cpp
class Resource {
public:
    Resource() { std::cout << "Resource acquired\n"; }
    ~Resource() { std::cout << "Resource released\n"; }
    void use() { std::cout << "Resource used\n"; }
};

void demo() {
    std::unique_ptr<Resource> res = std::make_unique<Resource>();
    res->use();  // Use -> to call methods
}  // Prints: "Resource released"
```

### Arrays with unique_ptr
```cpp
// For arrays, use unique_ptr<T[]>
std::unique_ptr<int[]> arr = std::make_unique<int[]>(10);
arr[0] = 42;  // Array subscript works
// delete[] is called automatically

// But prefer std::vector<int> for most cases!
```

### unique_ptr in Containers
```cpp
std::vector<std::unique_ptr<Widget>> widgets;
widgets.push_back(std::make_unique<Widget>());  // OK
widgets.emplace_back(new Widget());             // Also OK

// Range-based for works
for (const auto& w : widgets) {
    w->doSomething();
}
```

### unique_ptr as Function Parameters
```cpp
// Take ownership: use unique_ptr by value (requires move)
void takeOwnership(std::unique_ptr<Widget> w) {
    // w owns the object now
}

// Just use: pass raw pointer or reference
void justUse(Widget* w) {  // or Widget& w
    w->doSomething();
}

// Usage
auto w = std::make_unique<Widget>();
justUse(w.get());          // Borrow
takeOwnership(std::move(w));  // Transfer
```

### Returning unique_ptr
```cpp
std::unique_ptr<Widget> createWidget() {
    return std::make_unique<Widget>();  // Implicit move
}

auto w = createWidget();  // Receives ownership
```

### Custom Deleters
```cpp
// For resources that need special cleanup
auto fileDeleter = [](FILE* f) {
    if (f) fclose(f);
};

std::unique_ptr<FILE, decltype(fileDeleter)> file(
    fopen("data.txt", "r"),
    fileDeleter
);
```

## Tasks

### Task 1: Basic unique_ptr Usage
Practice creating and using unique_ptr:
- Create and access managed objects
- Use reset() and release()
- Check validity

### Task 2: Ownership Transfer
Practice moving unique_ptr:
- Move between variables
- Pass to functions
- Return from functions

### Task 3: unique_ptr with Classes
Create a resource management scenario:
- Class with constructor/destructor logging
- Automatic cleanup demonstration
- Exception safety proof

### Task 4: Factory Pattern
Implement a factory using unique_ptr:
- Factory function returning unique_ptr
- Polymorphic object creation

## Bonus Challenges

1. **Custom Deleter**: Create a unique_ptr with a custom deleter for a C-style resource

2. **Pimpl Idiom**: Implement the "Pointer to Implementation" pattern using unique_ptr

3. **Resource Pool**: Create a simple object pool that returns unique_ptr objects

## Common Mistakes

1. **Using raw new/delete with smart pointers**:
   ```cpp
   std::unique_ptr<int> p(new int(42));    // OK but not preferred
   std::unique_ptr<int> p = std::make_unique<int>(42);  // Better!
   ```

2. **Calling get() and storing the pointer**:
   ```cpp
   int* raw = ptr.get();
   ptr.reset();  // raw is now dangling!
   ```

3. **Trying to copy**:
   ```cpp
   std::unique_ptr<int> p1 = std::make_unique<int>(42);
   std::unique_ptr<int> p2 = p1;  // Compile error!
   ```

4. **Using after move**:
   ```cpp
   auto p1 = std::make_unique<int>(42);
   auto p2 = std::move(p1);
   *p1 = 10;  // CRASH: p1 is null!
   ```

5. **Wrong array syntax**:
   ```cpp
   auto arr = std::make_unique<int>(10);    // Single int with value 10
   auto arr = std::make_unique<int[]>(10);  // Array of 10 ints
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day76_UniquePtr
```

## Additional Resources
- [cppreference: std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr)
- [C++ Core Guidelines: R.20-24](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#r20-use-unique_ptr-or-shared_ptr-to-represent-ownership)
