/**
 * Day 80: Mutexes & Thread Synchronization
 * 
 * Learn to protect shared data from race conditions using mutexes,
 * and coordinate threads using condition variables.
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <vector>
#include <queue>
#include <chrono>
#include <string>
#include <sstream>
#include <atomic>
#include <random>

// ============================================================
// TASK 1: Basic Mutex Usage
// ============================================================

// Global state for demonstrations
namespace Task1 {
    int unsafeCounter = 0;
    int safeCounter = 0;
    std::mutex counterMutex;
}

void unsafeIncrement(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        ++Task1::unsafeCounter;  // Race condition!
    }
}

void safeIncrementManual(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        Task1::counterMutex.lock();
        ++Task1::safeCounter;
        Task1::counterMutex.unlock();
    }
}

void safeIncrementRAII(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        std::lock_guard<std::mutex> lock(Task1::counterMutex);
        ++Task1::safeCounter;
    }
}

void task1_basic_mutex() {
    std::cout << "=== Task 1: Basic Mutex Usage ===" << std::endl;
    
    const int iterations = 100000;
    const int numThreads = 4;
    
    // --- Part A: Demonstrate race condition ---
    std::cout << "\nPart A: Without mutex (race condition)" << std::endl;
    {
        Task1::unsafeCounter = 0;
        std::vector<std::thread> threads;
        
        for (int i = 0; i < numThreads; ++i) {
            threads.emplace_back(unsafeIncrement, iterations);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        int expected = iterations * numThreads;
        std::cout << "Expected: " << expected << std::endl;
        std::cout << "Actual:   " << Task1::unsafeCounter << std::endl;
        std::cout << "Lost:     " << (expected - Task1::unsafeCounter) << std::endl;
    }
    
    // --- Part B: Fix with manual lock/unlock ---
    std::cout << "\nPart B: With manual lock/unlock" << std::endl;
    {
        Task1::safeCounter = 0;
        std::vector<std::thread> threads;
        
        for (int i = 0; i < numThreads; ++i) {
            threads.emplace_back(safeIncrementManual, iterations);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        int expected = iterations * numThreads;
        std::cout << "Expected: " << expected << std::endl;
        std::cout << "Actual:   " << Task1::safeCounter << std::endl;
    }
    
    // --- Part C: Fix with lock_guard (RAII) ---
    std::cout << "\nPart C: With lock_guard (RAII)" << std::endl;
    {
        Task1::safeCounter = 0;
        std::vector<std::thread> threads;
        
        for (int i = 0; i < numThreads; ++i) {
            threads.emplace_back(safeIncrementRAII, iterations);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        int expected = iterations * numThreads;
        std::cout << "Expected: " << expected << std::endl;
        std::cout << "Actual:   " << Task1::safeCounter << std::endl;
        std::cout << "lock_guard ensures the mutex is always released!" << std::endl;
    }
    
    // --- Part D: unique_lock flexibility ---
    std::cout << "\nPart D: unique_lock flexibility" << std::endl;
    {
        std::mutex mtx;
        int value = 0;
        
        auto worker = [&mtx, &value]() {
            std::unique_lock<std::mutex> lock(mtx);
            
            // Can check lock status
            std::cout << "  Owns lock: " << lock.owns_lock() << std::endl;
            
            // Can manually unlock
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            
            // And relock
            lock.lock();
            ++value;
        };
        
        std::thread t(worker);
        t.join();
        
        std::cout << "Value: " << value << std::endl;
    }
}

// ============================================================
// TASK 2: Producer-Consumer with Condition Variable
// ============================================================

namespace Task2 {
    std::queue<int> dataQueue;
    std::mutex queueMutex;
    std::condition_variable dataCondition;
    bool finished = false;
}

void producer(int numItems) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);
    
    for (int i = 0; i < numItems; ++i) {
        int item = dis(gen);
        
        {
            std::lock_guard<std::mutex> lock(Task2::queueMutex);
            Task2::dataQueue.push(item);
            std::cout << "  Produced: " << item 
                      << " (queue size: " << Task2::dataQueue.size() << ")" << std::endl;
        }
        
        Task2::dataCondition.notify_one();  // Wake one consumer
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    
    // Signal completion
    {
        std::lock_guard<std::mutex> lock(Task2::queueMutex);
        Task2::finished = true;
    }
    Task2::dataCondition.notify_all();  // Wake all consumers
}

void consumer(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(Task2::queueMutex);
        
        // Wait for data or finished signal
        Task2::dataCondition.wait(lock, []() {
            return !Task2::dataQueue.empty() || Task2::finished;
        });
        
        // Process all available items
        while (!Task2::dataQueue.empty()) {
            int item = Task2::dataQueue.front();
            Task2::dataQueue.pop();
            
            // Unlock while processing (don't hold lock longer than needed)
            lock.unlock();
            
            std::cout << "  Consumer " << id << " processed: " << item << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(75));
            
            lock.lock();
        }
        
        // Exit if finished and queue is empty
        if (Task2::finished && Task2::dataQueue.empty()) {
            break;
        }
    }
    
    std::cout << "  Consumer " << id << " finished" << std::endl;
}

void task2_producer_consumer() {
    std::cout << "\n=== Task 2: Producer-Consumer ===" << std::endl;
    
    // Reset state
    while (!Task2::dataQueue.empty()) Task2::dataQueue.pop();
    Task2::finished = false;
    
    std::thread prod(producer, 10);
    std::thread cons1(consumer, 1);
    std::thread cons2(consumer, 2);
    
    prod.join();
    cons1.join();
    cons2.join();
    
    std::cout << "All threads completed" << std::endl;
}

// ============================================================
// TASK 3: Reader-Writer with shared_mutex
// ============================================================

namespace Task3 {
    std::shared_mutex rwMutex;
    int sharedData = 0;
    std::atomic<int> readCount{0};
    std::atomic<int> writeCount{0};
}

void reader(int id, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        {
            // Shared lock - multiple readers allowed
            std::shared_lock<std::shared_mutex> lock(Task3::rwMutex);
            
            int value = Task3::sharedData;
            ++Task3::readCount;
            
            // Simulate reading time
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            
            (void)value;  // Suppress unused variable warning
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void writer(int id, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        {
            // Unique/exclusive lock - only one writer, no readers
            std::unique_lock<std::shared_mutex> lock(Task3::rwMutex);
            
            ++Task3::sharedData;
            ++Task3::writeCount;
            
            // Simulate writing time
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void task3_reader_writer() {
    std::cout << "\n=== Task 3: Reader-Writer with shared_mutex ===" << std::endl;
    
    // Reset state
    Task3::sharedData = 0;
    Task3::readCount = 0;
    Task3::writeCount = 0;
    
    const int numReaders = 4;
    const int numWriters = 2;
    const int iterations = 10;
    
    std::vector<std::thread> threads;
    
    // Start readers
    for (int i = 0; i < numReaders; ++i) {
        threads.emplace_back(reader, i, iterations);
    }
    
    // Start writers
    for (int i = 0; i < numWriters; ++i) {
        threads.emplace_back(writer, i, iterations);
    }
    
    // Wait for all
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "Final sharedData: " << Task3::sharedData << std::endl;
    std::cout << "Total reads: " << Task3::readCount << std::endl;
    std::cout << "Total writes: " << Task3::writeCount << std::endl;
    std::cout << "shared_mutex allows multiple concurrent readers!" << std::endl;
}

// ============================================================
// TASK 4: Avoiding Deadlock
// ============================================================

namespace Task4 {
    std::mutex mutex1;
    std::mutex mutex2;
    int resource1 = 0;
    int resource2 = 0;
}

// Deadlock-prone version (DO NOT USE)
void deadlockProne1() {
    std::lock_guard<std::mutex> lock1(Task4::mutex1);
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
    std::lock_guard<std::mutex> lock2(Task4::mutex2);
    
    ++Task4::resource1;
    ++Task4::resource2;
}

void deadlockProne2() {
    std::lock_guard<std::mutex> lock2(Task4::mutex2);  // Different order!
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
    std::lock_guard<std::mutex> lock1(Task4::mutex1);  // DEADLOCK!
    
    ++Task4::resource1;
    ++Task4::resource2;
}

// Safe version using std::lock
void safeLocking1() {
    // Lock both mutexes atomically (deadlock-free)
    std::lock(Task4::mutex1, Task4::mutex2);
    
    // Adopt the already-locked mutexes
    std::lock_guard<std::mutex> lock1(Task4::mutex1, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(Task4::mutex2, std::adopt_lock);
    
    ++Task4::resource1;
    ++Task4::resource2;
}

// C++17 scoped_lock - even simpler!
void safeLocking2() {
    std::scoped_lock lock(Task4::mutex1, Task4::mutex2);
    
    ++Task4::resource1;
    ++Task4::resource2;
}

void task4_avoiding_deadlock() {
    std::cout << "\n=== Task 4: Avoiding Deadlock ===" << std::endl;
    
    // Reset
    Task4::resource1 = 0;
    Task4::resource2 = 0;
    
    // --- Part A: Demonstrate deadlock risk (commented out) ---
    std::cout << "\nPart A: Deadlock demonstration (commented out for safety)" << std::endl;
    std::cout << "The pattern lock(A), lock(B) vs lock(B), lock(A) causes deadlock!" << std::endl;
    
    /*
    // DANGER: This will deadlock!
    std::thread t1(deadlockProne1);
    std::thread t2(deadlockProne2);
    t1.join();
    t2.join();
    */
    
    // --- Part B: Safe with std::lock ---
    std::cout << "\nPart B: Safe with std::lock" << std::endl;
    {
        Task4::resource1 = 0;
        Task4::resource2 = 0;
        
        std::vector<std::thread> threads;
        for (int i = 0; i < 10; ++i) {
            threads.emplace_back(safeLocking1);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "resource1: " << Task4::resource1 << std::endl;
        std::cout << "resource2: " << Task4::resource2 << std::endl;
    }
    
    // --- Part C: Safe with scoped_lock (C++17) ---
    std::cout << "\nPart C: Safe with scoped_lock (C++17)" << std::endl;
    {
        Task4::resource1 = 0;
        Task4::resource2 = 0;
        
        std::vector<std::thread> threads;
        for (int i = 0; i < 10; ++i) {
            threads.emplace_back(safeLocking2);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "resource1: " << Task4::resource1 << std::endl;
        std::cout << "resource2: " << Task4::resource2 << std::endl;
        std::cout << "scoped_lock is the easiest and safest for multiple mutexes!" << std::endl;
    }
}

// ============================================================
// BONUS: Thread-Safe Queue
// ============================================================

template<typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue;
    mutable std::mutex mutex;
    std::condition_variable notEmpty;
    
public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(mutex);
        queue.push(std::move(value));
        notEmpty.notify_one();
    }
    
    // Blocking pop - waits if queue is empty
    T pop() {
        std::unique_lock<std::mutex> lock(mutex);
        notEmpty.wait(lock, [this]() { return !queue.empty(); });
        
        T value = std::move(queue.front());
        queue.pop();
        return value;
    }
    
    // Non-blocking try_pop
    bool try_pop(T& value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (queue.empty()) {
            return false;
        }
        value = std::move(queue.front());
        queue.pop();
        return true;
    }
    
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.empty();
    }
    
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return queue.size();
    }
};

void bonus_thread_safe_queue() {
    std::cout << "\n=== Bonus: Thread-Safe Queue ===" << std::endl;
    
    ThreadSafeQueue<int> queue;
    std::atomic<int> sum{0};
    std::atomic<bool> producerDone{false};
    
    // Producer
    std::thread producer([&queue, &producerDone]() {
        for (int i = 1; i <= 20; ++i) {
            queue.push(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        producerDone = true;
    });
    
    // Consumers
    auto consumerFunc = [&queue, &sum, &producerDone](int id) {
        while (true) {
            int value;
            if (queue.try_pop(value)) {
                sum += value;
                std::cout << "  Consumer " << id << " got: " << value << std::endl;
            } else if (producerDone && queue.empty()) {
                break;
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }
    };
    
    std::thread consumer1(consumerFunc, 1);
    std::thread consumer2(consumerFunc, 2);
    
    producer.join();
    consumer1.join();
    consumer2.join();
    
    std::cout << "Total sum: " << sum << " (expected: 210)" << std::endl;
}

// ============================================================
// DEMONSTRATION: Atomic vs Mutex
// ============================================================

void demo_atomic_vs_mutex() {
    std::cout << "\n=== Demo: Atomic vs Mutex ===" << std::endl;
    
    const int iterations = 1000000;
    
    // Using mutex
    {
        int counter = 0;
        std::mutex mtx;
        
        auto start = std::chrono::high_resolution_clock::now();
        
        auto worker = [&]() {
            for (int i = 0; i < iterations; ++i) {
                std::lock_guard<std::mutex> lock(mtx);
                ++counter;
            }
        };
        
        std::thread t1(worker);
        std::thread t2(worker);
        t1.join();
        t2.join();
        
        auto end = std::chrono::high_resolution_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        std::cout << "Mutex: counter=" << counter << ", time=" << ms << "ms" << std::endl;
    }
    
    // Using atomic
    {
        std::atomic<int> counter{0};
        
        auto start = std::chrono::high_resolution_clock::now();
        
        auto worker = [&]() {
            for (int i = 0; i < iterations; ++i) {
                ++counter;  // Atomic increment
            }
        };
        
        std::thread t1(worker);
        std::thread t2(worker);
        t1.join();
        t2.join();
        
        auto end = std::chrono::high_resolution_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        
        std::cout << "Atomic: counter=" << counter << ", time=" << ms << "ms" << std::endl;
    }
    
    std::cout << "Atomics are faster for simple operations!" << std::endl;
    std::cout << "Use mutexes for complex critical sections." << std::endl;
}

// ============================================================
// Summary
// ============================================================

void printSummary() {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "SUMMARY: Synchronization Primitives" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    std::cout << R"(
┌────────────────────┬─────────────────────────────────────┐
│ Primitive          │ Use Case                            │
├────────────────────┼─────────────────────────────────────┤
│ std::mutex         │ Basic mutual exclusion              │
│ std::lock_guard    │ RAII mutex lock (simple)            │
│ std::unique_lock   │ Flexible mutex lock (can unlock)    │
│ std::scoped_lock   │ Lock multiple mutexes (C++17)       │
│ std::shared_mutex  │ Multiple readers OR single writer   │
│ std::condition_var │ Wait for condition                  │
│ std::atomic        │ Lock-free simple operations         │
└────────────────────┴─────────────────────────────────────┘

Key Rules:
1. Always use RAII (lock_guard/unique_lock/scoped_lock)
2. Keep critical sections short
3. Avoid nested locks or use scoped_lock
4. Use condition_variable with predicate
5. Prefer atomic for simple counters/flags
)" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 80: Mutexes & Thread Synchronization  ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_basic_mutex();
    task2_producer_consumer();
    task3_reader_writer();
    task4_avoiding_deadlock();
    
    bonus_thread_safe_queue();
    demo_atomic_vs_mutex();
    printSummary();
    
    std::cout << "\nCongratulations! You've completed Days 71-80!" << std::endl;
    std::cout << "You now understand Modern C++ and Concurrency fundamentals." << std::endl;
    
    return 0;
}
