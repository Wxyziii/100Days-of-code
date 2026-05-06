# Day 83: RAII Pattern Deep Dive

## Learning Objectives
- Deeply understand Resource Acquisition Is Initialization (RAII)
- Implement RAII wrappers for various resource types
- Learn the relationship between RAII and smart pointers
- Apply RAII to handle files, mutexes, memory, and custom resources
- Understand exception safety through RAII

## Concepts Covered

### What is RAII?
**Resource Acquisition Is Initialization** is a C++ idiom where:
- Resources are acquired in a constructor
- Resources are released in the destructor
- The object's lifetime manages the resource's lifetime

```cpp
class FileHandle {
public:
    FileHandle(const char* path) : file_(fopen(path, "r")) {
        if (!file_) throw std::runtime_error("Failed to open file");
    }
    ~FileHandle() { if (file_) fclose(file_); }
    
    // No copy (file handles shouldn't be duplicated)
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
    
    // Move is OK
    FileHandle(FileHandle&& other) noexcept : file_(other.file_) {
        other.file_ = nullptr;
    }
    
private:
    FILE* file_;
};
```

### Why RAII Matters

#### 1. Exception Safety
Without RAII:
```cpp
void risky() {
    FILE* f = fopen("data.txt", "r");
    process();  // If this throws, file is leaked!
    fclose(f);
}
```

With RAII:
```cpp
void safe() {
    FileHandle f("data.txt");
    process();  // Even if this throws, ~FileHandle() runs
}  // File automatically closed
```

#### 2. No "Forget to Release" Bugs
The destructor runs automatically when the object goes out of scope.

#### 3. Clear Ownership Semantics
The RAII object owns the resource. When ownership transfers (via move), it's explicit.

### RAII in the Standard Library
| Class | Resource Managed |
|-------|-----------------|
| `std::unique_ptr` | Heap memory (single owner) |
| `std::shared_ptr` | Heap memory (shared ownership) |
| `std::lock_guard` | Mutex lock |
| `std::unique_lock` | Mutex lock (with flexibility) |
| `std::fstream` | File handle |
| `std::thread` | Thread (must join/detach) |

### Custom Deleters with Smart Pointers
For C-style resources, use custom deleters:
```cpp
// FILE* with smart pointer
auto file = std::unique_ptr<FILE, decltype(&fclose)>(
    fopen("data.txt", "r"),
    fclose
);

// Windows HANDLE
auto handle = std::unique_ptr<void, decltype(&CloseHandle)>(
    CreateFile(...),
    CloseHandle
);
```

### ScopeGuard Pattern
A generic RAII wrapper for any cleanup action:
```cpp
template <typename F>
class ScopeGuard {
public:
    explicit ScopeGuard(F&& func) : func_(std::move(func)), active_(true) {}
    ~ScopeGuard() { if (active_) func_(); }
    
    void dismiss() { active_ = false; }
    
    ScopeGuard(ScopeGuard&& other) noexcept 
        : func_(std::move(other.func_)), active_(other.active_) {
        other.active_ = false;
    }
    
private:
    F func_;
    bool active_;
};

// Usage
void process() {
    acquire_resource();
    ScopeGuard guard([]{ release_resource(); });
    
    // ... operations that might throw ...
    
    // release_resource() called automatically
}
```

## Tasks

### Task 1: File RAII Wrapper
Create a complete RAII wrapper for C-style file operations with read/write capabilities.

### Task 2: Mutex Lock RAII
Implement your own version of `lock_guard` and `unique_lock`.

### Task 3: ScopeGuard Implementation
Create a flexible ScopeGuard that can wrap any cleanup action.

### Task 4: Database Connection
Implement an RAII wrapper for a simulated database connection with transaction support.

### Task 5: Resource Pool
Create an RAII-based resource pool where resources are automatically returned when the handle goes out of scope.

## Bonus Challenges
1. Implement a "scoped timer" that logs duration when destroyed
2. Create an RAII wrapper for OpenGL resources (simulated)
3. Implement nested transactions with RAII savepoints

## Common Mistakes

### 1. Forgetting to Handle Copy/Move
```cpp
class BadRAII {
    int* ptr;
public:
    BadRAII() : ptr(new int(42)) {}
    ~BadRAII() { delete ptr; }
    // Missing copy/move operations = double delete!
};

// Rule of 3/5 applies - either:
// - Delete copy operations (like unique_ptr)
// - Implement proper copy (like shared_ptr)
// - Implement move semantics
```

### 2. Releasing Resources Manually
```cpp
class FileWrapper {
public:
    void close() { fclose(file_); }  // BAD API!
    ~FileWrapper() { fclose(file_); }  // Double close!
};

// Better: Don't expose manual release, or track state
```

### 3. Resource Release in Wrong Order
```cpp
class Connection {
    Socket socket_;
    Logger logger_;  // Destroyed first!
public:
    ~Connection() {
        logger_.log("Closing");  // Using already-destroyed logger!
        socket_.close();
    }
};
// Solution: Member destruction order is reverse of declaration
// Declare logger_ before socket_ if logger is needed during cleanup
```

### 4. Exception in Constructor After Partial Acquisition
```cpp
class Multi {
public:
    Multi() {
        res1_ = acquire1();  // Succeeds
        res2_ = acquire2();  // Throws! res1_ is leaked
    }
};

// Solution: Use RAII members, not raw resources
class BetterMulti {
    std::unique_ptr<Res1> res1_;  // Automatically cleaned up
    std::unique_ptr<Res2> res2_;
public:
    BetterMulti() 
        : res1_(acquire1())
        , res2_(acquire2()) {}  // If this throws, res1_ is properly destroyed
};
```

## Expected Output
```
FileWrapper: Opening 'test.txt'
FileWrapper: Writing data...
FileWrapper: Closing file (RAII destructor)

ScopeGuard: Setting up resource
ScopeGuard: Processing...
ScopeGuard: Exception caught, cleanup still runs!

Transaction: BEGIN
Transaction: INSERT INTO users...
Transaction: ROLLBACK (scope exit without commit)
```

## Key Takeaways
- RAII = Constructor acquires, Destructor releases
- RAII provides automatic, exception-safe resource management
- The standard library is full of RAII: smart pointers, locks, streams
- Always handle copy/move when implementing RAII classes
- ScopeGuard is useful for ad-hoc cleanup actions
- RAII makes code both safer and cleaner
