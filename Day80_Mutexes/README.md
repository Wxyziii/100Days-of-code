# Day 80: Mutexes & Thread Synchronization

## Learning Objectives
By the end of this lesson, you will:
- Understand race conditions and data races
- Use `std::mutex` to protect shared data
- Apply RAII with `std::lock_guard` and `std::unique_lock`
- Avoid deadlocks with proper locking strategies
- Use condition variables for thread coordination

## Concepts

### The Problem: Race Conditions
When multiple threads access shared data without synchronization:
```cpp
int counter = 0;

void increment() {
    for (int i = 0; i < 1000; ++i) {
        ++counter;  // NOT thread-safe!
        // This is actually: read counter, add 1, write counter
        // Another thread can interleave!
    }
}

// Two threads running increment() might result in counter < 2000
```

### std::mutex
A mutex (mutual exclusion) ensures only one thread can access protected code:
```cpp
#include <mutex>

std::mutex mtx;
int counter = 0;

void safeIncrement() {
    for (int i = 0; i < 1000; ++i) {
        mtx.lock();    // Acquire lock
        ++counter;     // Only one thread here at a time
        mtx.unlock();  // Release lock
    }
}
```

### RAII: std::lock_guard
Automatically releases lock when going out of scope:
```cpp
void safeIncrement() {
    for (int i = 0; i < 1000; ++i) {
        std::lock_guard<std::mutex> lock(mtx);  // Acquires lock
        ++counter;
    }  // lock_guard destructor releases lock
}

// C++17: Template argument deduction
std::lock_guard lock(mtx);
```

### std::unique_lock
More flexible than lock_guard:
```cpp
std::mutex mtx;

void flexible() {
    std::unique_lock<std::mutex> lock(mtx);  // Locks immediately
    
    // Can manually unlock/lock
    lock.unlock();
    // Do work that doesn't need lock
    lock.lock();
    
    // Can check if locked
    if (lock.owns_lock()) { /* ... */ }
    
    // Can defer locking
    std::unique_lock<std::mutex> deferred(mtx, std::defer_lock);
    // ...
    deferred.lock();  // Lock when needed
}
```

### Deadlock
Occurs when threads wait for each other indefinitely:
```cpp
// DEADLOCK SCENARIO
std::mutex m1, m2;

void thread1() {
    std::lock_guard lock1(m1);
    std::this_thread::sleep_for(1ms);
    std::lock_guard lock2(m2);  // Waits for m2
}

void thread2() {
    std::lock_guard lock2(m2);
    std::this_thread::sleep_for(1ms);
    std::lock_guard lock1(m1);  // Waits for m1
}
// Both threads wait forever!
```

### Avoiding Deadlock: std::lock
Lock multiple mutexes atomically:
```cpp
std::mutex m1, m2;

void safe() {
    // Lock both without deadlock
    std::lock(m1, m2);
    
    // Adopt the locks (don't lock again)
    std::lock_guard lg1(m1, std::adopt_lock);
    std::lock_guard lg2(m2, std::adopt_lock);
    
    // Or with C++17 scoped_lock:
    std::scoped_lock lock(m1, m2);  // Locks all, releases all
}
```

### std::recursive_mutex
Allows same thread to lock multiple times:
```cpp
std::recursive_mutex rmtx;

void outer() {
    std::lock_guard lock(rmtx);
    inner();  // Can acquire same mutex again
}

void inner() {
    std::lock_guard lock(rmtx);  // OK - same thread
    // Do work
}
```

### Condition Variables
For waiting until a condition is true:
```cpp
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
bool ready = false;

void worker() {
    std::unique_lock lock(mtx);
    cv.wait(lock, []{ return ready; });  // Wait until ready
    // Continue when ready == true
}

void notifier() {
    {
        std::lock_guard lock(mtx);
        ready = true;
    }
    cv.notify_one();  // Wake one waiting thread
    // cv.notify_all();  // Wake all waiting threads
}
```

### std::shared_mutex (C++17)
Multiple readers OR single writer:
```cpp
#include <shared_mutex>

std::shared_mutex rw_mtx;

void reader() {
    std::shared_lock lock(rw_mtx);  // Multiple readers OK
    // Read shared data
}

void writer() {
    std::unique_lock lock(rw_mtx);  // Exclusive access
    // Modify shared data
}
```

## Tasks

### Task 1: Basic Mutex Usage
Protect shared counter:
- Create race condition
- Fix with mutex
- Compare lock_guard vs manual lock/unlock

### Task 2: Producer-Consumer
Implement with condition variable:
- Producer adds items to queue
- Consumer waits for items
- Proper synchronization

### Task 3: Reader-Writer Problem
Use shared_mutex:
- Multiple readers allowed
- Writers need exclusive access

### Task 4: Avoiding Deadlock
Practice safe multi-mutex locking:
- Demonstrate deadlock
- Fix with std::lock or scoped_lock

## Bonus Challenges

1. **Thread-Safe Queue**: Implement a fully thread-safe queue class

2. **Read-Write Lock**: Create a reader-writer lock from scratch

3. **Semaphore**: Implement a counting semaphore using mutex and condition_variable

## Common Mistakes

1. **Forgetting to unlock**:
   ```cpp
   mtx.lock();
   if (error) return;  // DEADLOCK: mutex never unlocked!
   mtx.unlock();
   // Fix: Always use lock_guard
   ```

2. **Locking in wrong order**:
   ```cpp
   // Thread 1: lock(A), lock(B)
   // Thread 2: lock(B), lock(A)
   // DEADLOCK!
   // Fix: Always lock in same order, or use std::lock
   ```

3. **Too coarse locking**:
   ```cpp
   void bad() {
       std::lock_guard lock(mtx);
       doWork();       // Long operation
       heavyCompute(); // Still holding lock!
   }
   // Fix: Only lock during shared data access
   ```

4. **Too fine locking**:
   ```cpp
   void inefficient() {
       for (int i = 0; i < 1000; ++i) {
           std::lock_guard lock(mtx);  // Lock/unlock 1000 times!
           counter++;
       }
   }
   // Consider: one lock for entire loop if appropriate
   ```

5. **Condition variable spurious wake**:
   ```cpp
   cv.wait(lock);  // Might wake without notify!
   // Fix: Always use predicate version
   cv.wait(lock, []{ return condition; });
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day80_Mutexes
```

## Additional Resources
- [cppreference: std::mutex](https://en.cppreference.com/w/cpp/thread/mutex)
- [cppreference: std::condition_variable](https://en.cppreference.com/w/cpp/thread/condition_variable)
- [C++ Core Guidelines: CP](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-concurrency)
