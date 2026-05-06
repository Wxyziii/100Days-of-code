# Day 88: Design Pattern - Singleton

## Learning Objectives
- Understand the Singleton design pattern
- Learn thread-safe Singleton implementations
- Understand when to use (and avoid) Singleton
- Implement Meyer's Singleton
- Explore alternatives to Singleton

## Concepts Covered

### What is Singleton?
Singleton ensures a class has only ONE instance and provides global access to it.

### Classic Problem Singleton Solves
- **Global state with controlled access** (configuration, logging)
- **Expensive resource sharing** (database connections, hardware interfaces)
- **Coordinated access to shared resource**

### Basic Singleton Structure
```cpp
class Singleton {
public:
    // Get the single instance
    static Singleton& getInstance() {
        static Singleton instance;  // Meyers' Singleton
        return instance;
    }
    
    // Prevent copy and assignment
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    
    void doSomething() { /* ... */ }

private:
    // Private constructor
    Singleton() = default;
};

// Usage
Singleton::getInstance().doSomething();
```

### Meyers' Singleton (C++11+)
The simplest thread-safe implementation:
```cpp
static Singleton& getInstance() {
    static Singleton instance;  // Thread-safe in C++11
    return instance;
}
```
- Lazy initialization (created on first use)
- Guaranteed destruction at program end
- Thread-safe (C++11 guarantees)

### Double-Checked Locking (Pre-C++11)
Before C++11, thread-safe singletons were complex:
```cpp
class Singleton {
    static std::atomic<Singleton*> instance;
    static std::mutex mutex;
public:
    static Singleton* getInstance() {
        Singleton* p = instance.load(std::memory_order_acquire);
        if (p == nullptr) {
            std::lock_guard<std::mutex> lock(mutex);
            p = instance.load(std::memory_order_relaxed);
            if (p == nullptr) {
                p = new Singleton();
                instance.store(p, std::memory_order_release);
            }
        }
        return p;
    }
};
```
*Note: Meyers' Singleton is preferred in modern C++*

### When to Use Singleton
✅ **Good use cases:**
- Logger
- Configuration manager
- Connection pool
- Hardware interface manager
- Cache manager

❌ **Avoid when:**
- You need more than one instance later
- Testing is important (Singletons are hard to mock)
- You're using it just for convenience (global variable in disguise)

### Problems with Singleton
1. **Hidden dependencies** - Code depends on global state
2. **Testing difficulty** - Hard to mock or replace
3. **Thread safety complexity** (before C++11)
4. **Destruction order** - Issues with multiple singletons
5. **Violates Single Responsibility** - Manages lifetime AND business logic

### Singleton vs Static Class
| Singleton | Static Class |
|-----------|--------------|
| Has instance | No instance |
| Can implement interfaces | Cannot |
| Lazy initialization | Eager initialization |
| Can be passed around (reference) | Cannot |
| State persists | State persists |

### Alternatives to Singleton
1. **Dependency Injection** - Pass dependencies explicitly
2. **Service Locator** - Centralized registry
3. **Factory** - Create instances as needed
4. **Static methods** - For truly stateless operations

## Tasks

### Task 1: Basic Singleton
Implement a Configuration singleton that stores key-value settings.

### Task 2: Thread-Safe Logger
Create a thread-safe Logger singleton with different log levels.

### Task 3: Connection Pool
Implement a database connection pool as a Singleton.

### Task 4: Singleton with Parameters
Create a Singleton that accepts initialization parameters.

### Task 5: Testable Singleton
Implement a Singleton that can be mocked for testing.

## Bonus Challenges
1. Implement a Multiton (multiple named instances)
2. Create a Singleton registry for managing multiple Singleton types
3. Implement a scoped Singleton that can be reset

## Common Mistakes

### 1. Non-Thread-Safe Implementation
```cpp
// BAD - Not thread-safe!
class Singleton {
    static Singleton* instance;
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {      // Race condition!
            instance = new Singleton();
        }
        return instance;
    }
};

// GOOD - Meyers' Singleton
static Singleton& getInstance() {
    static Singleton instance;  // Thread-safe in C++11
    return instance;
}
```

### 2. Returning Pointer Instead of Reference
```cpp
// BAD - Caller might delete it
static Singleton* getInstance() { ... }
delete Singleton::getInstance();  // Disaster!

// GOOD - Return reference
static Singleton& getInstance() { ... }
```

### 3. Not Deleting Copy Operations
```cpp
// BAD - Can be copied!
class Singleton {
public:
    static Singleton& getInstance();
    // Missing: delete copy constructor and assignment
};

Singleton copy = Singleton::getInstance();  // Oops, now we have two!

// GOOD
Singleton(const Singleton&) = delete;
Singleton& operator=(const Singleton&) = delete;
```

### 4. Using Singleton When Not Needed
```cpp
// BAD - Just use a regular object!
class UserPreferences {
public:
    static UserPreferences& getInstance();
    void setTheme(Theme t) { theme_ = t; }
};

// GOOD - Pass it around
class UserPreferences {
public:
    void setTheme(Theme t) { theme_ = t; }
};
// Create one instance and inject where needed
```

### 5. Destruction Order Issues
```cpp
class Logger : public Singleton<Logger> { ... };
class Database : public Singleton<Database> {
    ~Database() {
        Logger::getInstance().log("DB shutdown");  // Logger might be destroyed!
    }
};
```

## Expected Output
```
=== Configuration Singleton ===
Setting: app_name = MyApp
Setting: version = 1.0
Reading: app_name = MyApp

=== Thread-Safe Logger ===
[INFO] Application started
[DEBUG] Processing item 1
[ERROR] Connection failed
[INFO] Application stopped

=== Connection Pool ===
Getting connection 1 of 5
Getting connection 2 of 5
Returning connection 1
```

## Key Takeaways
- Singleton ensures only one instance exists globally
- Use Meyers' Singleton for simple, thread-safe implementation
- Delete copy constructor and assignment operator
- Consider if you really need Singleton (often you don't)
- Dependency injection is usually a better alternative
- Singletons make testing difficult
