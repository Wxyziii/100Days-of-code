/**
 * Day 82: std::async & std::future
 * 
 * This program demonstrates asynchronous programming using:
 * - std::async for launching async tasks
 * - std::future for retrieving results
 * - std::promise for manual future control
 * - std::shared_future for multiple consumers
 */

#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <vector>
#include <string>
#include <numeric>
#include <random>
#include <stdexcept>

// Helper function for timing
class Timer {
public:
    Timer() : start_(std::chrono::high_resolution_clock::now()) {}
    
    long long elapsed_ms() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(end - start_).count();
    }
    
    void reset() { start_ = std::chrono::high_resolution_clock::now(); }

private:
    std::chrono::high_resolution_clock::time_point start_;
};

// ============================================================================
// Task 1: Basic Async Usage
// ============================================================================

namespace Task1 {
    /**
     * Simulates a slow computation (calculating sum of numbers)
     */
    long long slow_computation(int n) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        long long sum = 0;
        for (int i = 1; i <= n; ++i) {
            sum += i;
        }
        return sum;
    }

    /**
     * TODO: Implement this function to demonstrate std::async
     * 
     * 1. Start a timer
     * 2. Launch slow_computation asynchronously using std::async
     *    - Use std::launch::async to ensure it runs in a new thread
     * 3. While waiting, print "Main thread doing other work..."
     *    - Simulate work with sleep_for(200ms)
     * 4. Get the result from the future
     * 5. Print the result and elapsed time
     */
    void run() {
        std::cout << "\n=== Task 1: Basic Async Usage ===\n";
        
        Timer timer;
        
        // TODO: Launch slow_computation(1000000) asynchronously
        // Hint: auto fut = std::async(std::launch::async, slow_computation, 1000000);
        
        // TODO: Do other work while waiting
        std::cout << "Main thread doing other work...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        // TODO: Get the result
        // long long result = fut.get();
        long long result = 0;  // Placeholder
        
        std::cout << "Result: " << result << "\n";
        std::cout << "Total time: " << timer.elapsed_ms() << "ms\n";
    }
}

// ============================================================================
// Task 2: Parallel Downloads Simulation
// ============================================================================

namespace Task2 {
    /**
     * Simulates downloading a file (returns file size)
     */
    struct DownloadResult {
        std::string filename;
        size_t bytes;
        long long time_ms;
    };

    DownloadResult download_file(const std::string& filename, int delay_ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
        return {filename, static_cast<size_t>(delay_ms * 100), delay_ms};
    }

    /**
     * TODO: Implement parallel file downloads
     * 
     * 1. Define a vector of files with their simulated download times:
     *    - "file1.zip" -> 300ms
     *    - "file2.zip" -> 500ms
     *    - "file3.zip" -> 200ms
     *    - "file4.zip" -> 400ms
     * 
     * 2. Sequential version:
     *    - Download each file one after another
     *    - Record total time
     * 
     * 3. Parallel version:
     *    - Launch all downloads using std::async
     *    - Store futures in a vector
     *    - Wait for all to complete
     *    - Record total time
     * 
     * 4. Compare the times
     */
    void run() {
        std::cout << "\n=== Task 2: Parallel Downloads ===\n";
        
        std::vector<std::pair<std::string, int>> files = {
            {"file1.zip", 300},
            {"file2.zip", 500},
            {"file3.zip", 200},
            {"file4.zip", 400}
        };

        // Sequential downloads
        std::cout << "\nSequential downloads:\n";
        Timer seq_timer;
        
        // TODO: Download files sequentially
        for (const auto& [filename, delay] : files) {
            // auto result = download_file(filename, delay);
            // std::cout << "  Downloaded " << result.filename 
            //           << " (" << result.bytes << " bytes)\n";
        }
        
        long long seq_time = seq_timer.elapsed_ms();
        std::cout << "Sequential total time: " << seq_time << "ms\n";

        // Parallel downloads
        std::cout << "\nParallel downloads:\n";
        Timer par_timer;
        
        // TODO: Launch all downloads asynchronously
        // Hint: std::vector<std::future<DownloadResult>> futures;
        // for (const auto& [filename, delay] : files) {
        //     futures.push_back(std::async(std::launch::async, download_file, filename, delay));
        // }
        
        // TODO: Collect all results
        // for (auto& fut : futures) {
        //     auto result = fut.get();
        //     std::cout << "  Downloaded " << result.filename << "\n";
        // }
        
        long long par_time = par_timer.elapsed_ms();
        std::cout << "Parallel total time: " << par_time << "ms\n";
        
        std::cout << "\nSpeedup: " << static_cast<double>(seq_time) / par_time << "x\n";
    }
}

// ============================================================================
// Task 3: Promise and Future
// ============================================================================

namespace Task3 {
    /**
     * TODO: Implement producer-consumer using promise/future
     * 
     * Producer thread:
     * 1. Accept a std::promise<std::string> parameter
     * 2. Simulate work (sleep 500ms)
     * 3. Set the promise value to "Data from producer"
     * 
     * Consumer thread:
     * 1. Accept a std::future<std::string> parameter
     * 2. Wait for and get the value
     * 3. Print the received value
     */
    
    void producer(std::promise<std::string>& prom) {
        std::cout << "Producer: Working...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        // TODO: Set the promise value
        // prom.set_value("Data from producer thread!");
        
        std::cout << "Producer: Value set!\n";
    }

    void consumer(std::future<std::string> fut) {
        std::cout << "Consumer: Waiting for data...\n";
        
        // TODO: Get the value from the future
        // std::string data = fut.get();
        std::string data = "placeholder";  // Placeholder
        
        std::cout << "Consumer: Received - " << data << "\n";
    }

    void run() {
        std::cout << "\n=== Task 3: Promise and Future ===\n";
        
        // TODO: Create promise and get its future
        std::promise<std::string> prom;
        std::future<std::string> fut = prom.get_future();
        
        // TODO: Launch producer and consumer threads
        // Note: future must be moved to consumer (it's move-only)
        std::thread prod_thread(producer, std::ref(prom));
        std::thread cons_thread(consumer, std::move(fut));
        
        prod_thread.join();
        cons_thread.join();
    }
}

// ============================================================================
// Task 4: Exception Propagation
// ============================================================================

namespace Task4 {
    /**
     * TODO: Demonstrate exception propagation through futures
     * 
     * 1. Create an async task that throws an exception
     * 2. Call get() in a try-catch block
     * 3. Show that the exception is rethrown in the calling thread
     */
    
    int risky_computation(bool should_fail) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        if (should_fail) {
            throw std::runtime_error("Computation failed!");
        }
        return 42;
    }

    void run() {
        std::cout << "\n=== Task 4: Exception Propagation ===\n";
        
        // Test 1: Successful computation
        std::cout << "\nTest 1: Successful async task\n";
        // TODO: Launch risky_computation(false) and get result
        // auto fut1 = std::async(std::launch::async, risky_computation, false);
        // try {
        //     int result = fut1.get();
        //     std::cout << "Result: " << result << "\n";
        // } catch (const std::exception& e) {
        //     std::cout << "Exception: " << e.what() << "\n";
        // }
        
        // Test 2: Failed computation
        std::cout << "\nTest 2: Failing async task\n";
        // TODO: Launch risky_computation(true) and handle exception
        // auto fut2 = std::async(std::launch::async, risky_computation, true);
        // try {
        //     int result = fut2.get();
        //     std::cout << "Result: " << result << "\n";
        // } catch (const std::exception& e) {
        //     std::cout << "Caught exception: " << e.what() << "\n";
        // }
        
        // Test 3: Exception with promise
        std::cout << "\nTest 3: Exception via promise\n";
        std::promise<int> prom;
        std::future<int> fut3 = prom.get_future();
        
        std::thread t([&prom] {
            try {
                // TODO: Simulate failure and set exception
                throw std::logic_error("Promise task failed!");
                // prom.set_value(100);  // Never reached
            } catch (...) {
                // TODO: Capture and set the exception
                // prom.set_exception(std::current_exception());
            }
        });
        
        // TODO: Try to get the value and handle exception
        // try {
        //     int val = fut3.get();
        // } catch (const std::exception& e) {
        //     std::cout << "Caught from promise: " << e.what() << "\n";
        // }
        
        t.join();
    }
}

// ============================================================================
// Task 5: Shared Future
// ============================================================================

namespace Task5 {
    /**
     * TODO: Use shared_future to broadcast results to multiple threads
     * 
     * 1. Launch an async computation that produces a result
     * 2. Convert the future to a shared_future
     * 3. Create multiple consumer threads that all wait on the shared_future
     * 4. All consumers should receive the same value
     */
    
    int expensive_computation() {
        std::cout << "Computing expensive result...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        return 42;
    }

    void consumer_thread(std::shared_future<int> shared_fut, int id) {
        std::cout << "Consumer " << id << ": Waiting for result...\n";
        
        // TODO: Get the value from shared_future
        // int value = shared_fut.get();
        int value = 0;  // Placeholder
        
        std::cout << "Consumer " << id << ": Got value " << value << "\n";
    }

    void run() {
        std::cout << "\n=== Task 5: Shared Future ===\n";
        
        // TODO: Launch computation and get shared_future
        // auto fut = std::async(std::launch::async, expensive_computation);
        // std::shared_future<int> shared_fut = fut.share();
        
        std::promise<int> prom;  // Placeholder
        std::shared_future<int> shared_fut = prom.get_future().share();
        
        // TODO: Create multiple consumer threads
        std::vector<std::thread> consumers;
        for (int i = 1; i <= 3; ++i) {
            consumers.emplace_back(consumer_thread, shared_fut, i);
        }
        
        // For placeholder - set value manually
        prom.set_value(42);
        
        for (auto& t : consumers) {
            t.join();
        }
        
        // shared_future can be called multiple times
        std::cout << "Main thread also gets: " << shared_fut.get() << "\n";
    }
}

// ============================================================================
// Bonus: Future Status and Timeouts
// ============================================================================

namespace Bonus {
    /**
     * TODO: Demonstrate wait_for() for timeout handling
     * 
     * std::future::wait_for() returns:
     * - std::future_status::ready     - Result is available
     * - std::future_status::timeout   - Timeout expired
     * - std::future_status::deferred  - Task is deferred (lazy)
     */
    
    void run() {
        std::cout << "\n=== Bonus: Future Status and Timeouts ===\n";
        
        auto slow_task = [] {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            return 100;
        };
        
        auto fut = std::async(std::launch::async, slow_task);
        
        // TODO: Poll with timeout
        // while (fut.wait_for(std::chrono::milliseconds(300)) != std::future_status::ready) {
        //     std::cout << "Still waiting...\n";
        // }
        // std::cout << "Result ready: " << fut.get() << "\n";
        
        std::cout << "Waiting for result with polling...\n";
        
        while (true) {
            auto status = fut.wait_for(std::chrono::milliseconds(300));
            
            if (status == std::future_status::ready) {
                std::cout << "Result ready: " << fut.get() << "\n";
                break;
            } else if (status == std::future_status::timeout) {
                std::cout << "  ...still computing\n";
            } else if (status == std::future_status::deferred) {
                std::cout << "  Task is deferred\n";
                break;
            }
        }
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 82: std::async & std::future              \n";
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
