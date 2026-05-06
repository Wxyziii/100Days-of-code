# Day 82: std::async & std::future

## Learning Objectives
- Understand asynchronous programming with `std::async`
- Master `std::future` and `std::promise` for inter-thread communication
- Learn different launch policies (`std::launch::async` vs `std::launch::deferred`)
- Handle exceptions across thread boundaries
- Use `std::shared_future` for multiple waiters

## Concepts Covered

### The Problem with Raw Threads
Raw `std::thread` has limitations:
- No direct way to return values from threads
- No built-in exception propagation
- Manual synchronization for results

### std::future - A Handle to Future Results
A `std::future<T>` represents a value that will be available in the future:
```cpp
std::future<int> fut = std::async(compute_value);
// ... do other work ...
int result = fut.get();  // Blocks until result is ready
```

### std::async - High-Level Async Tasks
`std::async` launches a task and returns a future:
```cpp
// Automatically chooses async or deferred
auto fut = std::async(std::launch::async, expensive_computation, arg1, arg2);

// Explicitly run in new thread
auto fut = std::async(std::launch::async, func);

// Lazily evaluate when get() is called
auto fut = std::async(std::launch::deferred, func);
```

### Launch Policies
| Policy | Behavior |
|--------|----------|
| `std::launch::async` | Runs in a new thread immediately |
| `std::launch::deferred` | Runs lazily in calling thread when `get()` is called |
| `async \| deferred` | Implementation chooses (default) |

### std::promise - Manual Future Control
When you need more control than `std::async` provides:
```cpp
std::promise<int> prom;
std::future<int> fut = prom.get_future();

std::thread t([&prom] {
    try {
        int result = compute();
        prom.set_value(result);
    } catch (...) {
        prom.set_exception(std::current_exception());
    }
});

int value = fut.get();  // Gets value or rethrows exception
```

### std::shared_future - Multiple Consumers
Unlike `std::future`, `std::shared_future` can be copied and waited on by multiple threads:
```cpp
std::shared_future<int> shared = fut.share();
// Now multiple threads can call shared.get()
```

### Exception Handling
Exceptions thrown in async tasks are captured and rethrown when `get()` is called:
```cpp
auto fut = std::async([] {
    throw std::runtime_error("Oops!");
    return 42;
});

try {
    int val = fut.get();  // Rethrows the exception!
} catch (const std::exception& e) {
    std::cout << "Caught: " << e.what() << "\n";
}
```

## Tasks

### Task 1: Basic async Usage
Create a function that performs a slow computation. Use `std::async` to run it asynchronously while the main thread does other work.

### Task 2: Parallel Downloads Simulation
Simulate downloading multiple files in parallel using `std::async`. Compare total time with sequential downloads.

### Task 3: Promise and Future
Implement a producer-consumer scenario using `std::promise` and `std::future` where one thread produces a value and another consumes it.

### Task 4: Exception Propagation
Demonstrate how exceptions thrown in async tasks are propagated to the calling thread.

### Task 5: Shared Future
Use `std::shared_future` to broadcast a computed result to multiple waiting threads.

## Bonus Challenges
1. Implement a simple "map-reduce" pattern using async tasks
2. Create a task scheduler that limits concurrent async operations
3. Implement a timeout mechanism for futures using `wait_for()`

## Common Mistakes

### 1. Ignoring the Returned Future
```cpp
// BAD - future destructor blocks until task completes!
std::async(std::launch::async, long_running_task);
// This line waits for the task to complete

// GOOD - store the future
auto fut = std::async(std::launch::async, long_running_task);
// ... do other work ...
fut.get();
```

### 2. Calling get() Multiple Times on std::future
```cpp
std::future<int> fut = std::async(compute);
int a = fut.get();  // OK
int b = fut.get();  // UNDEFINED BEHAVIOR - future is no longer valid!

// Use shared_future if you need multiple gets
std::shared_future<int> sf = fut.share();
int a = sf.get();  // OK
int b = sf.get();  // OK
```

### 3. Forgetting Launch Policy
```cpp
// May run deferred (lazily) on some implementations
auto fut = std::async(func);  // Policy not specified

// Explicitly require async execution
auto fut = std::async(std::launch::async, func);
```

### 4. Not Handling Exceptions
```cpp
// If task throws and you never call get(), exception is lost
auto fut = std::async([]{ throw std::runtime_error("error"); });
// fut goes out of scope - exception may or may not be thrown

// Always call get() or handle exceptions
try {
    fut.get();
} catch (...) {
    // Handle or log
}
```

## Expected Output
```
Starting async downloads...
Main thread doing other work...
Download 1 completed: 450ms
Download 2 completed: 320ms
Download 3 completed: 280ms
All downloads finished!
Sequential time: 1050ms
Parallel time: 450ms
```

## Key Takeaways
- `std::async` is the simplest way to run tasks asynchronously
- `std::future::get()` blocks until the result is ready
- Always store the future returned by `std::async`
- Use `std::launch::async` when you need guaranteed parallel execution
- Exceptions propagate through futures to the calling thread
- Use `std::shared_future` when multiple threads need the same result
