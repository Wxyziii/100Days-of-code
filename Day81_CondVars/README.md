# Day 81: Condition Variables for Thread Signaling

## Learning Objectives
- Understand condition variables and their role in thread synchronization
- Learn the producer-consumer pattern using condition variables
- Master the use of `std::condition_variable` with `std::unique_lock`
- Understand spurious wakeups and how to handle them
- Implement thread-safe wait/notify patterns

## Concepts Covered

### What is a Condition Variable?
A condition variable is a synchronization primitive that allows threads to wait until a particular condition is met. Unlike mutexes which protect data, condition variables are used for **signaling** between threads.

### Key Components
1. **`std::condition_variable`** - The signaling mechanism
2. **`std::mutex`** - Protects the shared state
3. **`std::unique_lock`** - Required for condition variable operations
4. **Predicate** - The condition to check

### The Wait-Notify Pattern
```cpp
// Waiting thread
std::unique_lock<std::mutex> lock(mutex);
cv.wait(lock, []{ return condition; });  // Atomically releases lock and waits

// Notifying thread
{
    std::lock_guard<std::mutex> lock(mutex);
    condition = true;
}
cv.notify_one();  // or notify_all()
```

### Why Use a Predicate?
**Spurious wakeups** can occur - the thread wakes up even though no notification was sent. The predicate ensures the condition is actually true:
```cpp
// Bad - vulnerable to spurious wakeups
cv.wait(lock);

// Good - checks condition after each wakeup
cv.wait(lock, []{ return data_ready; });
```

### notify_one() vs notify_all()
- `notify_one()` - Wakes one waiting thread (more efficient)
- `notify_all()` - Wakes all waiting threads (use when multiple threads should proceed)

## Tasks

### Task 1: Simple Signal
Create a program where one thread waits for a signal from another thread before proceeding.

### Task 2: Producer-Consumer Queue
Implement a thread-safe bounded queue:
- Producer adds items (waits if full)
- Consumer removes items (waits if empty)
- Use condition variables for both wait conditions

### Task 3: Multiple Consumers
Extend Task 2 to support multiple consumer threads processing from the same queue.

### Task 4: Timed Wait
Implement a timeout mechanism using `wait_for()` that stops waiting after a specified duration.

## Bonus Challenges
1. Implement a thread-safe "barrier" that blocks threads until N threads arrive
2. Create a "semaphore" using condition variables and a counter
3. Implement a "future-like" class that allows one thread to wait for a result from another

## Common Mistakes

### 1. Forgetting the Predicate
```cpp
// WRONG - spurious wakeups cause bugs
cv.wait(lock);
process_data();

// CORRECT
cv.wait(lock, []{ return data_ready; });
process_data();
```

### 2. Notifying While Holding the Lock
```cpp
// Works but inefficient - notified thread immediately blocks on mutex
{
    std::lock_guard<std::mutex> lock(mutex);
    data_ready = true;
    cv.notify_one();  // Notified thread can't acquire lock yet
}

// Better - notify after releasing lock
{
    std::lock_guard<std::mutex> lock(mutex);
    data_ready = true;
}
cv.notify_one();  // Notified thread can immediately acquire lock
```

### 3. Using lock_guard Instead of unique_lock
```cpp
// WRONG - won't compile, cv.wait() needs unique_lock
std::lock_guard<std::mutex> lock(mutex);
cv.wait(lock, pred);

// CORRECT
std::unique_lock<std::mutex> lock(mutex);
cv.wait(lock, pred);
```

### 4. Lost Wakeup
```cpp
// If notify happens before wait, signal is lost!
// Always set the condition BEFORE notifying
```

## Expected Output
```
Producer: Adding item 1
Consumer: Processing item 1
Producer: Adding item 2
Consumer: Processing item 2
...
Producer: Queue full, waiting...
Consumer: Processing item 5
Producer: Added item after wait
```

## Key Takeaways
- Condition variables are for **signaling**, mutexes are for **protection**
- Always use a predicate with `wait()` to handle spurious wakeups
- The mutex protects the shared state that the condition depends on
- `unique_lock` is required because `wait()` needs to unlock/relock the mutex
