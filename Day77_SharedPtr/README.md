# Day 77: Smart Pointers - std::shared_ptr & std::weak_ptr

## Learning Objectives
By the end of this lesson, you will:
- Understand shared ownership with `std::shared_ptr`
- Use reference counting for automatic memory management
- Solve circular reference problems with `std::weak_ptr`
- Choose between unique_ptr, shared_ptr, and weak_ptr
- Understand the performance implications

## Concepts

### std::shared_ptr Basics
Multiple shared_ptrs can own the same object. The object is destroyed when the last shared_ptr is destroyed.

```cpp
#include <memory>

std::shared_ptr<int> p1 = std::make_shared<int>(42);
std::cout << p1.use_count() << std::endl;  // 1

std::shared_ptr<int> p2 = p1;  // Copy - both share ownership
std::cout << p1.use_count() << std::endl;  // 2
std::cout << p2.use_count() << std::endl;  // 2

p1.reset();  // p1 releases ownership
std::cout << p2.use_count() << std::endl;  // 1

// Object destroyed when p2 goes out of scope
```

### Creating shared_ptr
```cpp
// Preferred: make_shared (single allocation, exception safe)
auto p1 = std::make_shared<Widget>(arg1, arg2);

// Alternative: direct construction
std::shared_ptr<Widget> p2(new Widget(arg1, arg2));

// From unique_ptr (transfers ownership)
std::unique_ptr<Widget> up = std::make_unique<Widget>();
std::shared_ptr<Widget> sp = std::move(up);  // up is now null
```

### Why make_shared?
```cpp
// Two allocations: one for Widget, one for control block
std::shared_ptr<Widget> p1(new Widget());

// One allocation: Widget and control block together
auto p2 = std::make_shared<Widget>();  // More efficient!
```

### Reference Counting
```cpp
auto p = std::make_shared<Resource>();
std::cout << p.use_count();  // 1

auto copy1 = p;
auto copy2 = p;
std::cout << p.use_count();  // 3

{
    auto copy3 = p;
    std::cout << p.use_count();  // 4
}  // copy3 destroyed
std::cout << p.use_count();  // 3
```

### The Circular Reference Problem
```cpp
struct Node {
    std::shared_ptr<Node> next;
    ~Node() { std::cout << "Node destroyed\n"; }
};

void leakyFunction() {
    auto node1 = std::make_shared<Node>();
    auto node2 = std::make_shared<Node>();
    
    node1->next = node2;
    node2->next = node1;  // Circular reference!
}  // Memory leak! Neither node can be destroyed

// node1 ref count: 1 (node2->next) + 1 (local) = 2 -> 1 after scope
// node2 ref count: 1 (node1->next) + 1 (local) = 2 -> 1 after scope
// Neither reaches 0!
```

### std::weak_ptr - Breaking Cycles
weak_ptr observes but doesn't own:
```cpp
struct Node {
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // Doesn't contribute to ref count
    ~Node() { std::cout << "Node destroyed\n"; }
};

void noLeakFunction() {
    auto node1 = std::make_shared<Node>();
    auto node2 = std::make_shared<Node>();
    
    node1->next = node2;  // shared ownership
    node2->prev = node1;  // weak reference - no ownership
}  // Both nodes destroyed correctly!
```

### Using weak_ptr
```cpp
std::shared_ptr<int> sp = std::make_shared<int>(42);
std::weak_ptr<int> wp = sp;  // Create weak from shared

// Check if object still exists
if (!wp.expired()) {
    // Lock to get a temporary shared_ptr
    if (auto locked = wp.lock()) {
        std::cout << *locked << std::endl;  // Safe to use
    }
}

sp.reset();  // Object destroyed
// wp.lock() now returns nullptr
```

### enable_shared_from_this
Safely get shared_ptr from within a class:
```cpp
class Widget : public std::enable_shared_from_this<Widget> {
public:
    std::shared_ptr<Widget> getShared() {
        return shared_from_this();  // Safe
        // return std::shared_ptr<Widget>(this);  // DANGEROUS!
    }
};

auto w = std::make_shared<Widget>();
auto w2 = w->getShared();  // Same control block, safe
```

### When to Use Which?
| Scenario | Smart Pointer |
|----------|--------------|
| Single owner | `unique_ptr` |
| Shared ownership | `shared_ptr` |
| Breaking cycles | `weak_ptr` with `shared_ptr` |
| Observing without owning | `weak_ptr` |
| Cache with expiring entries | `weak_ptr` |

## Tasks

### Task 1: Basic shared_ptr
Practice creating and copying shared_ptr:
- Create and observe reference counts
- Copy, assign, and reset
- Pass to functions

### Task 2: Circular References
Demonstrate and solve circular references:
- Create a memory leak with circular shared_ptr
- Fix it using weak_ptr

### Task 3: weak_ptr Usage
Practice using weak_ptr:
- Create weak references
- Lock to access objects
- Handle expired weak_ptrs

### Task 4: Real-World Patterns
Implement practical patterns:
- Observer pattern with weak_ptr
- Cache with automatic cleanup

## Bonus Challenges

1. **Custom Deleter with shared_ptr**: Use a custom deleter with shared_ptr

2. **Aliasing Constructor**: Use shared_ptr's aliasing constructor to point to a member

3. **Thread-Safe Singleton**: Implement a thread-safe singleton using shared_ptr

## Common Mistakes

1. **Creating multiple shared_ptr from raw pointer**:
   ```cpp
   Widget* raw = new Widget();
   std::shared_ptr<Widget> p1(raw);
   std::shared_ptr<Widget> p2(raw);  // DISASTER! Double delete!
   ```

2. **Circular references without weak_ptr**:
   ```cpp
   struct A { std::shared_ptr<B> b; };
   struct B { std::shared_ptr<A> a; };  // Memory leak!
   // Fix: Use weak_ptr for at least one direction
   ```

3. **Using expired weak_ptr**:
   ```cpp
   std::weak_ptr<int> wp;
   {
       auto sp = std::make_shared<int>(42);
       wp = sp;
   }  // sp destroyed
   *wp.lock();  // Undefined! lock() returns nullptr
   // Fix: Always check: if (auto p = wp.lock()) { use *p; }
   ```

4. **shared_from_this on stack objects**:
   ```cpp
   Widget w;  // Stack allocated
   w.getShared();  // CRASH! No control block exists
   // Must use: auto w = std::make_shared<Widget>();
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day77_SharedPtr
```

## Additional Resources
- [cppreference: std::shared_ptr](https://en.cppreference.com/w/cpp/memory/shared_ptr)
- [cppreference: std::weak_ptr](https://en.cppreference.com/w/cpp/memory/weak_ptr)
