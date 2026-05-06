/**
 * Day 79: std::thread Basics
 * 
 * Learn to create and manage threads in C++. Threads allow
 * concurrent execution, utilizing multiple CPU cores.
 */

#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <chrono>
#include <numeric>
#include <functional>
#include <sstream>

// Thread-safe output helper
void safePrint(const std::string& msg) {
    static std::mutex printMutex;
    std::lock_guard<std::mutex> lock(printMutex);
    std::cout << msg << std::endl;
}

// ============================================================
// TASK 1: Basic Thread Creation
// ============================================================

// A simple function to run in a thread
void simpleTask() {
    std::ostringstream oss;
    oss << "  [Thread " << std::this_thread::get_id() << "] simpleTask running";
    safePrint(oss.str());
}

// Function with loop
void countTask(int count) {
    for (int i = 1; i <= count; ++i) {
        std::ostringstream oss;
        oss << "  [Thread " << std::this_thread::get_id() << "] Count: " << i;
        safePrint(oss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// Functor class
class TaskFunctor {
private:
    std::string name;
    
public:
    TaskFunctor(const std::string& n) : name(n) {}
    
    void operator()() const {
        std::ostringstream oss;
        oss << "  [Thread " << std::this_thread::get_id() << "] Functor '" 
            << name << "' executing";
        safePrint(oss.str());
    }
};

// Class with member function
class Worker {
private:
    int id;
    
public:
    Worker(int i) : id(i) {}
    
    void doWork() {
        std::ostringstream oss;
        oss << "  [Thread " << std::this_thread::get_id() << "] Worker " 
            << id << " doing work";
        safePrint(oss.str());
    }
    
    void doWorkWithArg(const std::string& task) {
        std::ostringstream oss;
        oss << "  [Thread " << std::this_thread::get_id() << "] Worker " 
            << id << " doing: " << task;
        safePrint(oss.str());
    }
};

void task1_thread_creation() {
    std::cout << "=== Task 1: Basic Thread Creation ===" << std::endl;
    std::cout << "Main thread ID: " << std::this_thread::get_id() << std::endl;
    
    // --- Part A: From function pointer ---
    std::cout << "\nPart A: Thread from function" << std::endl;
    {
        std::thread t(simpleTask);
        t.join();  // Wait for thread to finish
    }
    
    // --- Part B: From lambda ---
    std::cout << "\nPart B: Thread from lambda" << std::endl;
    {
        std::thread t([]() {
            std::ostringstream oss;
            oss << "  [Thread " << std::this_thread::get_id() << "] Lambda executing";
            safePrint(oss.str());
        });
        t.join();
    }
    
    // --- Part C: From functor ---
    std::cout << "\nPart C: Thread from functor" << std::endl;
    {
        TaskFunctor functor("MyFunctor");
        std::thread t(functor);
        t.join();
    }
    
    // --- Part D: From member function ---
    std::cout << "\nPart D: Thread from member function" << std::endl;
    {
        Worker worker(42);
        
        // Pass member function pointer and object pointer
        std::thread t(&Worker::doWork, &worker);
        t.join();
    }
    
    // --- Part E: Multiple threads ---
    std::cout << "\nPart E: Multiple threads" << std::endl;
    {
        // TODO: Create 3 threads, each running simpleTask
        std::vector<std::thread> threads;
        
        for (int i = 0; i < 3; ++i) {
            threads.emplace_back(simpleTask);
        }
        
        // Join all threads
        for (auto& t : threads) {
            t.join();
        }
    }
}

// ============================================================
// TASK 2: Passing Arguments to Threads
// ============================================================

void printMessage(const std::string& msg, int times) {
    for (int i = 0; i < times; ++i) {
        std::ostringstream oss;
        oss << "  [" << std::this_thread::get_id() << "] " << msg;
        safePrint(oss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void modifyValue(int& value) {
    value = 42;
    std::ostringstream oss;
    oss << "  [Thread] Modified value to " << value;
    safePrint(oss.str());
}

void processData(std::vector<int>& data, int multiplier) {
    for (auto& val : data) {
        val *= multiplier;
    }
}

void task2_passing_arguments() {
    std::cout << "\n=== Task 2: Passing Arguments ===" << std::endl;
    
    // --- Part A: Passing by value ---
    std::cout << "\nPart A: Pass by value" << std::endl;
    {
        std::string message = "Hello from thread!";
        int count = 3;
        
        std::thread t(printMessage, message, count);
        t.join();
    }
    
    // --- Part B: Passing by reference with std::ref ---
    std::cout << "\nPart B: Pass by reference" << std::endl;
    {
        int value = 0;
        std::cout << "Before thread: value = " << value << std::endl;
        
        // Must use std::ref for references!
        std::thread t(modifyValue, std::ref(value));
        t.join();
        
        std::cout << "After thread: value = " << value << std::endl;
    }
    
    // --- Part C: Passing multiple arguments ---
    std::cout << "\nPart C: Multiple arguments" << std::endl;
    {
        std::vector<int> data = {1, 2, 3, 4, 5};
        int multiplier = 10;
        
        std::cout << "Before: ";
        for (int v : data) std::cout << v << " ";
        std::cout << std::endl;
        
        std::thread t(processData, std::ref(data), multiplier);
        t.join();
        
        std::cout << "After:  ";
        for (int v : data) std::cout << v << " ";
        std::cout << std::endl;
    }
    
    // --- Part D: Member function with arguments ---
    std::cout << "\nPart D: Member function with arguments" << std::endl;
    {
        Worker worker(1);
        
        // TODO: Create thread calling worker.doWorkWithArg("Important Task")
        std::thread t(&Worker::doWorkWithArg, &worker, "Important Task");
        t.join();
    }
    
    // --- Part E: Lambda with capture ---
    std::cout << "\nPart E: Lambda with captures" << std::endl;
    {
        int local = 100;
        std::string name = "Lambda";
        
        // TODO: Create a thread with a lambda that captures local and name
        // and prints them
        std::thread t([local, &name]() {
            std::ostringstream oss;
            oss << "  Lambda captured: local=" << local << ", name=" << name;
            safePrint(oss.str());
        });
        t.join();
    }
}

// ============================================================
// TASK 3: Thread Management
// ============================================================

// RAII wrapper for exception safety
class ThreadGuard {
private:
    std::thread& thread;
    
public:
    explicit ThreadGuard(std::thread& t) : thread(t) {}
    
    ~ThreadGuard() {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    // Prevent copying
    ThreadGuard(const ThreadGuard&) = delete;
    ThreadGuard& operator=(const ThreadGuard&) = delete;
};

void longRunningTask() {
    for (int i = 0; i < 5; ++i) {
        std::ostringstream oss;
        oss << "  Long task iteration " << (i + 1);
        safePrint(oss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void task3_thread_management() {
    std::cout << "\n=== Task 3: Thread Management ===" << std::endl;
    
    // --- Part A: join() vs joinable() ---
    std::cout << "\nPart A: join() and joinable()" << std::endl;
    {
        std::thread t(simpleTask);
        
        std::cout << "Before join - joinable: " << (t.joinable() ? "yes" : "no") << std::endl;
        t.join();
        std::cout << "After join - joinable: " << (t.joinable() ? "yes" : "no") << std::endl;
    }
    
    // --- Part B: detach() ---
    std::cout << "\nPart B: detach() - fire and forget" << std::endl;
    {
        std::thread t([]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            safePrint("  Detached thread finishing");
        });
        
        std::cout << "Before detach - joinable: " << (t.joinable() ? "yes" : "no") << std::endl;
        t.detach();
        std::cout << "After detach - joinable: " << (t.joinable() ? "yes" : "no") << std::endl;
        
        // Wait a bit to let detached thread finish (in real code, don't rely on this!)
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    
    // --- Part C: Thread ID ---
    std::cout << "\nPart C: Thread IDs" << std::endl;
    {
        std::cout << "Main thread ID: " << std::this_thread::get_id() << std::endl;
        
        std::thread t([]() {
            std::ostringstream oss;
            oss << "  Worker thread ID: " << std::this_thread::get_id();
            safePrint(oss.str());
        });
        
        std::cout << "Thread object ID: " << t.get_id() << std::endl;
        t.join();
    }
    
    // --- Part D: Hardware concurrency ---
    std::cout << "\nPart D: Hardware concurrency" << std::endl;
    {
        unsigned int cores = std::thread::hardware_concurrency();
        std::cout << "Hardware threads available: " << cores << std::endl;
    }
    
    // --- Part E: Exception-safe with RAII ---
    std::cout << "\nPart E: Exception-safe thread management" << std::endl;
    {
        std::thread t(simpleTask);
        ThreadGuard guard(t);  // Will join in destructor
        
        // Even if exception occurs here, thread will be properly joined
        std::cout << "Thread will be joined by guard destructor" << std::endl;
    }
}

// ============================================================
// TASK 4: Concurrent Computation
// ============================================================

// Sequential sum
long long sequentialSum(const std::vector<int>& data) {
    return std::accumulate(data.begin(), data.end(), 0LL);
}

// Parallel sum - each thread sums a portion
void partialSum(const std::vector<int>& data, size_t start, size_t end, long long& result) {
    result = 0;
    for (size_t i = start; i < end; ++i) {
        result += data[i];
    }
}

long long parallelSum(const std::vector<int>& data, int numThreads) {
    std::vector<std::thread> threads;
    std::vector<long long> results(numThreads, 0);
    
    size_t chunkSize = data.size() / numThreads;
    
    // TODO: Create threads, each computing partial sum
    for (int i = 0; i < numThreads; ++i) {
        size_t start = i * chunkSize;
        size_t end = (i == numThreads - 1) ? data.size() : start + chunkSize;
        
        threads.emplace_back(partialSum, std::cref(data), start, end, std::ref(results[i]));
    }
    
    // Wait for all threads
    for (auto& t : threads) {
        t.join();
    }
    
    // Combine results
    return std::accumulate(results.begin(), results.end(), 0LL);
}

void task4_concurrent_computation() {
    std::cout << "\n=== Task 4: Concurrent Computation ===" << std::endl;
    
    // Create test data
    const size_t SIZE = 10000000;  // 10 million
    std::vector<int> data(SIZE);
    for (size_t i = 0; i < SIZE; ++i) {
        data[i] = static_cast<int>(i % 100);  // Values 0-99
    }
    
    std::cout << "Data size: " << SIZE << " elements" << std::endl;
    
    // Sequential
    auto startSeq = std::chrono::high_resolution_clock::now();
    long long seqResult = sequentialSum(data);
    auto endSeq = std::chrono::high_resolution_clock::now();
    auto seqTime = std::chrono::duration_cast<std::chrono::milliseconds>(endSeq - startSeq).count();
    
    std::cout << "\nSequential sum: " << seqResult << std::endl;
    std::cout << "Sequential time: " << seqTime << " ms" << std::endl;
    
    // Parallel with different thread counts
    int maxThreads = static_cast<int>(std::thread::hardware_concurrency());
    if (maxThreads == 0) maxThreads = 4;
    
    for (int numThreads : {2, 4, maxThreads}) {
        auto startPar = std::chrono::high_resolution_clock::now();
        long long parResult = parallelSum(data, numThreads);
        auto endPar = std::chrono::high_resolution_clock::now();
        auto parTime = std::chrono::duration_cast<std::chrono::milliseconds>(endPar - startPar).count();
        
        std::cout << "\nParallel sum (" << numThreads << " threads): " << parResult << std::endl;
        std::cout << "Parallel time: " << parTime << " ms" << std::endl;
        
        if (seqTime > 0 && parTime > 0) {
            std::cout << "Speedup: " << static_cast<double>(seqTime) / parTime << "x" << std::endl;
        }
    }
}

// ============================================================
// BONUS: Sleep and Yield
// ============================================================

void bonus_sleep_yield() {
    std::cout << "\n=== Bonus: Sleep and Yield ===" << std::endl;
    
    // sleep_for
    std::cout << "\nSleeping for 500ms..." << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Slept for " << elapsed << " ms" << std::endl;
    
    // yield - hint to reschedule
    std::cout << "\nYield demonstration:" << std::endl;
    std::atomic<bool> ready{false};
    
    std::thread worker([&ready]() {
        // Busy wait with yield (more efficient than pure busy wait)
        while (!ready) {
            std::this_thread::yield();  // Give other threads a chance
        }
        safePrint("  Worker noticed ready flag!");
    });
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ready = true;
    worker.join();
}

// ============================================================
// DEMONSTRATION: Dangers of Shared Data
// ============================================================

void demo_race_condition() {
    std::cout << "\n=== Demo: Race Condition (Preview of Day 80) ===" << std::endl;
    std::cout << "This demonstrates why we need mutexes (covered tomorrow)." << std::endl;
    
    int counter = 0;
    const int iterations = 100000;
    
    // WARNING: This has a race condition!
    auto increment = [&counter, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            ++counter;  // Not thread-safe!
        }
    };
    
    std::thread t1(increment);
    std::thread t2(increment);
    
    t1.join();
    t2.join();
    
    int expected = iterations * 2;
    std::cout << "Expected: " << expected << std::endl;
    std::cout << "Actual:   " << counter << std::endl;
    std::cout << "Lost updates: " << (expected - counter) << std::endl;
    std::cout << "\nNote: Results vary due to race condition!" << std::endl;
    std::cout << "Tomorrow we'll learn to fix this with mutexes." << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 79: std::thread Basics                ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_thread_creation();
    task2_passing_arguments();
    task3_thread_management();
    task4_concurrent_computation();
    
    bonus_sleep_yield();
    demo_race_condition();
    
    std::cout << "\n=== All tasks completed ===" << std::endl;
    return 0;
}
