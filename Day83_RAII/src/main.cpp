/**
 * Day 83: RAII Pattern Deep Dive
 * 
 * This program demonstrates the Resource Acquisition Is Initialization pattern:
 * - File handling with RAII
 * - Mutex locking with RAII
 * - ScopeGuard for generic cleanup
 * - Transaction management with RAII
 */

#include <iostream>
#include <string>
#include <memory>
#include <mutex>
#include <vector>
#include <fstream>
#include <stdexcept>
#include "RAIIWrappers.hpp"

// ============================================================================
// Task 1: File RAII Wrapper
// ============================================================================

namespace Task1 {
    /**
     * TODO: Demonstrate FileWrapper usage
     * 
     * 1. Create a FileWrapper to write to "test_output.txt"
     * 2. Write some data
     * 3. Let it go out of scope (auto-close)
     * 4. Create another FileWrapper to read it back
     * 5. Show that exceptions cause proper cleanup
     */
    void run() {
        std::cout << "\n=== Task 1: File RAII Wrapper ===\n";
        
        // Using standard library RAII (for comparison)
        {
            std::cout << "\nUsing std::ofstream (standard RAII):\n";
            std::ofstream file("test_raii.txt");
            if (file.is_open()) {
                file << "Hello from RAII file handling!\n";
                file << "Line 2 of test data.\n";
                std::cout << "  Written data to file\n";
            }
            // file automatically closed here
            std::cout << "  File closed automatically\n";
        }
        
        // Read it back
        {
            std::ifstream file("test_raii.txt");
            std::string line;
            std::cout << "\nReading back:\n";
            while (std::getline(file, line)) {
                std::cout << "  > " << line << "\n";
            }
        }
        
        // TODO: Test your FileWrapper class
        // {
        //     FileWrapper writer("custom_test.txt", FileWrapper::Mode::Write);
        //     writer.write("Test data from FileWrapper\n");
        // }
        // 
        // {
        //     FileWrapper reader("custom_test.txt", FileWrapper::Mode::Read);
        //     std::cout << "Read: " << reader.read() << "\n";
        // }
        
        // Demonstrate exception safety
        std::cout << "\nException safety test:\n";
        try {
            std::ofstream file("exception_test.txt");
            file << "Before exception\n";
            throw std::runtime_error("Simulated error!");
            file << "After exception\n";  // Never reached
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
            std::cout << "  File was properly closed due to RAII!\n";
        }
    }
}

// ============================================================================
// Task 2: Mutex Lock RAII
// ============================================================================

namespace Task2 {
    std::mutex global_mutex;
    int shared_counter = 0;

    /**
     * TODO: Demonstrate custom lock guard
     * 
     * 1. Use SimpleLockGuard to protect shared_counter
     * 2. Show that even with exceptions, mutex is released
     */
    void increment_counter(int times) {
        for (int i = 0; i < times; ++i) {
            // TODO: Use SimpleLockGuard instead of std::lock_guard
            std::lock_guard<std::mutex> lock(global_mutex);
            ++shared_counter;
        }
    }

    void risky_operation() {
        // TODO: Show exception safety with SimpleLockGuard
        std::lock_guard<std::mutex> lock(global_mutex);
        std::cout << "  Acquired lock\n";
        
        // Simulate some work
        shared_counter += 100;
        
        // This would normally leave mutex locked without RAII
        throw std::runtime_error("Operation failed!");
        
        shared_counter += 100;  // Never reached
    }

    void run() {
        std::cout << "\n=== Task 2: Mutex Lock RAII ===\n";
        
        shared_counter = 0;
        
        // Normal usage
        std::cout << "\nNormal lock usage:\n";
        {
            std::lock_guard<std::mutex> lock(global_mutex);
            std::cout << "  Inside locked section\n";
            shared_counter = 42;
        }
        std::cout << "  Lock released, counter = " << shared_counter << "\n";
        
        // Exception safety
        std::cout << "\nException safety test:\n";
        try {
            risky_operation();
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
        }
        
        // Verify mutex is not deadlocked
        {
            std::lock_guard<std::mutex> lock(global_mutex);
            std::cout << "  Successfully acquired mutex again (no deadlock)!\n";
            std::cout << "  Counter value: " << shared_counter << "\n";
        }
    }
}

// ============================================================================
// Task 3: ScopeGuard Implementation
// ============================================================================

namespace Task3 {
    // Simulated resource management
    void acquire_resource(const std::string& name) {
        std::cout << "  ACQUIRE: " << name << "\n";
    }
    
    void release_resource(const std::string& name) {
        std::cout << "  RELEASE: " << name << "\n";
    }

    /**
     * TODO: Demonstrate ScopeGuard usage
     * 
     * 1. Acquire resources
     * 2. Use ScopeGuard to ensure cleanup
     * 3. Show dismiss() functionality for commit patterns
     */
    void run() {
        std::cout << "\n=== Task 3: ScopeGuard Implementation ===\n";
        
        // Basic usage with lambda
        std::cout << "\nBasic ScopeGuard:\n";
        {
            acquire_resource("Database Connection");
            
            // Using the make_scope_guard helper
            auto guard = make_scope_guard([] {
                release_resource("Database Connection");
            });
            
            std::cout << "  Doing work...\n";
            // Guard destructor releases resource
        }
        
        // Exception safety
        std::cout << "\nScopeGuard with exception:\n";
        try {
            acquire_resource("Network Socket");
            auto guard = make_scope_guard([] {
                release_resource("Network Socket");
            });
            
            std::cout << "  Working...\n";
            throw std::runtime_error("Connection lost!");
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
            std::cout << "  Resource was still released!\n";
        }
        
        // Dismiss pattern (commit/rollback)
        std::cout << "\nScopeGuard with dismiss (success case):\n";
        {
            acquire_resource("Transaction");
            auto rollback = make_scope_guard([] {
                std::cout << "  ROLLBACK transaction\n";
            });
            
            std::cout << "  Executing SQL...\n";
            std::cout << "  Executing more SQL...\n";
            
            // Success - commit instead of rollback
            std::cout << "  COMMIT transaction\n";
            rollback.dismiss();  // Don't rollback
        }
        
        // Dismiss pattern (failure case)
        std::cout << "\nScopeGuard with dismiss (failure case):\n";
        try {
            acquire_resource("Transaction");
            auto rollback = make_scope_guard([] {
                std::cout << "  ROLLBACK transaction\n";
            });
            
            std::cout << "  Executing SQL...\n";
            throw std::runtime_error("Constraint violation!");
            
            // Never reached
            std::cout << "  COMMIT transaction\n";
            rollback.dismiss();
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
        }
    }
}

// ============================================================================
// Task 4: Database Transaction RAII
// ============================================================================

namespace Task4 {
    /**
     * TODO: Demonstrate Transaction RAII
     * 
     * 1. Create transaction, do work, commit -> no rollback
     * 2. Create transaction, do work, exception -> automatic rollback
     * 3. Create transaction, do work, forget commit -> automatic rollback
     */
    void run() {
        std::cout << "\n=== Task 4: Database Transaction RAII ===\n";
        
        // Successful transaction
        std::cout << "\nSuccessful transaction:\n";
        {
            Transaction txn("MainDB");
            txn.execute("INSERT INTO users VALUES (1, 'Alice')");
            txn.execute("INSERT INTO orders VALUES (1, 1, 99.99)");
            txn.commit();
            // No rollback in destructor
        }
        
        // Failed transaction (exception)
        std::cout << "\nFailed transaction (exception):\n";
        try {
            Transaction txn("MainDB");
            txn.execute("INSERT INTO users VALUES (2, 'Bob')");
            
            // Simulate error
            throw std::runtime_error("Duplicate key violation!");
            
            txn.execute("INSERT INTO orders VALUES (2, 2, 50.00)");
            txn.commit();
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
            // Transaction automatically rolled back
        }
        
        // Forgotten commit (programmer error)
        std::cout << "\nForgotten commit (safety net):\n";
        {
            Transaction txn("MainDB");
            txn.execute("UPDATE accounts SET balance = 0");
            // Oops, forgot to commit!
            // RAII rollback saves us
        }
    }
}

// ============================================================================
// Task 5: Resource Pool RAII
// ============================================================================

namespace Task5 {
    /**
     * A simple resource pool that loans out resources via RAII handles
     */
    template <typename T>
    class ResourcePool {
    public:
        /**
         * RAII handle that returns resource to pool when destroyed
         */
        class Handle {
        public:
            Handle(ResourcePool& pool, T* resource) 
                : pool_(&pool), resource_(resource) {}
            
            ~Handle() {
                if (resource_) {
                    pool_->return_resource(resource_);
                }
            }
            
            // Move only
            Handle(const Handle&) = delete;
            Handle& operator=(const Handle&) = delete;
            
            Handle(Handle&& other) noexcept 
                : pool_(other.pool_), resource_(other.resource_) {
                other.resource_ = nullptr;
            }
            
            Handle& operator=(Handle&& other) noexcept {
                if (this != &other) {
                    if (resource_) pool_->return_resource(resource_);
                    pool_ = other.pool_;
                    resource_ = other.resource_;
                    other.resource_ = nullptr;
                }
                return *this;
            }
            
            T* get() { return resource_; }
            T& operator*() { return *resource_; }
            T* operator->() { return resource_; }

        private:
            ResourcePool* pool_;
            T* resource_;
        };

        explicit ResourcePool(size_t size) {
            for (size_t i = 0; i < size; ++i) {
                pool_.push_back(std::make_unique<T>());
            }
            std::cout << "Pool created with " << size << " resources\n";
        }

        /**
         * TODO: Implement acquire method
         * 
         * 1. If pool is empty, throw or wait
         * 2. Remove a resource from pool
         * 3. Return a Handle that will return the resource
         */
        Handle acquire() {
            if (pool_.empty()) {
                throw std::runtime_error("Pool exhausted");
            }
            
            T* resource = pool_.back().release();
            pool_.pop_back();
            std::cout << "  Resource acquired (available: " << pool_.size() << ")\n";
            
            return Handle(*this, resource);
        }

        size_t available() const { return pool_.size(); }

    private:
        friend class Handle;
        
        void return_resource(T* resource) {
            pool_.push_back(std::unique_ptr<T>(resource));
            std::cout << "  Resource returned (available: " << pool_.size() << ")\n";
        }
        
        std::vector<std::unique_ptr<T>> pool_;
    };

    // Sample resource
    struct Connection {
        int id = 0;
        void query(const std::string& sql) {
            std::cout << "    Connection " << id << " executing: " << sql << "\n";
        }
    };

    void run() {
        std::cout << "\n=== Task 5: Resource Pool RAII ===\n";
        
        ResourcePool<Connection> pool(3);
        
        std::cout << "\nAcquire and auto-release:\n";
        {
            auto conn1 = pool.acquire();
            conn1->id = 1;
            conn1->query("SELECT * FROM users");
            
            {
                auto conn2 = pool.acquire();
                conn2->id = 2;
                conn2->query("SELECT * FROM orders");
                // conn2 returned here
            }
            
            std::cout << "  Available: " << pool.available() << "\n";
            // conn1 returned here
        }
        
        std::cout << "  Final available: " << pool.available() << "\n";
        
        // Exception safety
        std::cout << "\nException during use:\n";
        try {
            auto conn = pool.acquire();
            conn->query("BEGIN TRANSACTION");
            throw std::runtime_error("Error during transaction!");
            conn->query("COMMIT");
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
        }
        std::cout << "  Available after exception: " << pool.available() << "\n";
    }
}

// ============================================================================
// Bonus: Scoped Timer
// ============================================================================

namespace Bonus {
    #include <chrono>
    
    /**
     * RAII timer that logs duration when destroyed
     */
    class ScopedTimer {
    public:
        explicit ScopedTimer(std::string name)
            : name_(std::move(name))
            , start_(std::chrono::high_resolution_clock::now()) {
            std::cout << "[TIMER] " << name_ << " started\n";
        }
        
        ~ScopedTimer() {
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
                end - start_).count();
            std::cout << "[TIMER] " << name_ << " completed in " 
                      << duration << " µs\n";
        }
        
        // Non-copyable
        ScopedTimer(const ScopedTimer&) = delete;
        ScopedTimer& operator=(const ScopedTimer&) = delete;

    private:
        std::string name_;
        std::chrono::high_resolution_clock::time_point start_;
    };

    void run() {
        std::cout << "\n=== Bonus: Scoped Timer ===\n";
        
        {
            ScopedTimer timer("Vector allocation");
            std::vector<int> v(1000000);
            for (int i = 0; i < 1000000; ++i) {
                v[i] = i;
            }
        }
        
        {
            ScopedTimer timer("String concatenation");
            std::string s;
            for (int i = 0; i < 10000; ++i) {
                s += "x";
            }
        }
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 83: RAII Pattern Deep Dive                \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    return 0;
}
