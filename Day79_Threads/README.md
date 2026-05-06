# Day 79: std::thread Basics

## Learning Objectives
By the end of this lesson, you will:
- Create and manage threads with `std::thread`
- Pass arguments to thread functions
- Use `join()` and `detach()` correctly
- Handle thread lifetime and exceptions
- Understand hardware concurrency

## Concepts

### What is a Thread?
A thread is a unit of execution within a process. Multiple threads can run concurrently, potentially on different CPU cores.

```cpp
#include <thread>

void task() {
    std::cout << "Hello from thread!" << std::endl;
}

int main() {
    std::thread t(task);  // Create and start thread
    t.join();             // Wait for thread to finish
    return 0;
}
```

### Creating Threads
```cpp
#include <thread>

// From function pointer
void function() { /* ... */ }
std::thread t1(function);

// From lambda
std::thread t2([]() {
    std::cout << "Lambda thread" << std::endl;
});

// From functor
struct Functor {
    void operator()() { /* ... */ }
};
std::thread t3(Functor{});

// From member function
class MyClass {
public:
    void method() { /* ... */ }
};
MyClass obj;
std::thread t4(&MyClass::method, &obj);
```

### Passing Arguments
```cpp
void greet(const std::string& name, int times) {
    for (int i = 0; i < times; ++i) {
        std::cout << "Hello, " << name << "!" << std::endl;
    }
}

// Arguments are copied by default
std::thread t(greet, "Alice", 3);

// For references, use std::ref or std::cref
void modify(int& value) { value = 42; }

int x = 0;
std::thread t2(modify, std::ref(x));  // x will be modified
t2.join();
// Now x == 42
```

### join() vs detach()
```cpp
std::thread t(someFunction);

// Option 1: Wait for completion
t.join();  // Blocks until thread finishes
// Thread resources released after join

// Option 2: Let thread run independently
t.detach();  // Thread runs in background
// Thread resources released when it finishes
// Cannot join a detached thread

// Must call either join() or detach() before destructor!
// Otherwise: std::terminate() is called
```

### Checking Thread State
```cpp
std::thread t(task);

if (t.joinable()) {
    t.join();  // Safe to call
}

// After join() or detach(), thread is not joinable
std::cout << t.joinable();  // false
```

### Thread ID
```cpp
std::thread t(task);

// Get thread ID
std::thread::id tid = t.get_id();
std::cout << "Thread ID: " << tid << std::endl;

// Get current thread's ID
std::cout << "Main thread: " << std::this_thread::get_id() << std::endl;
```

### Hardware Concurrency
```cpp
unsigned int cores = std::thread::hardware_concurrency();
std::cout << "Available cores: " << cores << std::endl;
// Returns 0 if unable to detect
```

### Sleeping
```cpp
#include <thread>
#include <chrono>

// Sleep for duration
std::this_thread::sleep_for(std::chrono::milliseconds(100));
std::this_thread::sleep_for(std::chrono::seconds(1));

// Sleep until time point
auto wake_time = std::chrono::system_clock::now() + std::chrono::seconds(5);
std::this_thread::sleep_until(wake_time);
```

### Exception Safety with RAII
```cpp
// Dangerous: if exception thrown before join()
std::thread t(task);
riskyOperation();  // Might throw!
t.join();  // Never reached if exception thrown -> terminate()!

// Safe: use RAII wrapper
class ThreadGuard {
    std::thread& t;
public:
    explicit ThreadGuard(std::thread& t_) : t(t_) {}
    ~ThreadGuard() {
        if (t.joinable()) {
            t.join();
        }
    }
    ThreadGuard(const ThreadGuard&) = delete;
    ThreadGuard& operator=(const ThreadGuard&) = delete;
};

std::thread t(task);
ThreadGuard guard(t);  // Will join in destructor
riskyOperation();      // Even if this throws, thread is joined
```

## Tasks

### Task 1: Basic Thread Creation
Create threads using:
- Function pointers
- Lambda expressions
- Functors
- Member functions

### Task 2: Passing Arguments
Practice passing:
- Values to threads
- References with std::ref
- Multiple arguments

### Task 3: Thread Management
Implement proper thread lifecycle:
- join() and detach()
- Checking joinable()
- Exception-safe management

### Task 4: Concurrent Computation
Create multiple threads to:
- Process data in parallel
- Demonstrate speedup on multi-core

## Bonus Challenges

1. **Thread Pool Basics**: Create a simple thread pool that reuses threads

2. **Parallel Sum**: Compute sum of array using multiple threads

3. **Producer-Consumer**: Implement basic producer-consumer pattern

## Common Mistakes

1. **Forgetting to join or detach**:
   ```cpp
   void bad() {
       std::thread t(task);
   }  // CRASH: t destroyed while joinable
   ```

2. **Dangling references**:
   ```cpp
   void bad() {
       int local = 42;
       std::thread t([&local]() {
           sleep(1);
           std::cout << local;  // local might be gone!
       });
       t.detach();
   }  // local destroyed, thread still running!
   ```

3. **Race conditions** (covered more in Day 80):
   ```cpp
   int counter = 0;
   void increment() { ++counter; }  // Not thread-safe!
   
   std::thread t1(increment);
   std::thread t2(increment);  // Race condition!
   ```

4. **Double join/detach**:
   ```cpp
   std::thread t(task);
   t.join();
   t.join();  // Undefined behavior!
   ```

5. **Passing temporaries that get destroyed**:
   ```cpp
   std::thread t(processString, std::string("temp"));  // OK
   
   char buffer[] = "temp";
   std::thread t(processString, buffer);  // DANGER!
   // buffer might be converted to string after destruction
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day79_Threads
```

**Note**: On some systems, you need to link pthread:
```cmake
target_link_libraries(${PROJECT_NAME} pthread)
```

## Additional Resources
- [cppreference: std::thread](https://en.cppreference.com/w/cpp/thread/thread)
- [C++ Concurrency in Action (Book)](https://www.manning.com/books/c-plus-plus-concurrency-in-action)
