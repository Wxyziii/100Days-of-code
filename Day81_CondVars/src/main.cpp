/**
 * Day 81: Condition Variables for Thread Signaling
 * 
 * This program demonstrates the use of std::condition_variable for
 * thread synchronization and the producer-consumer pattern.
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <vector>
#include <atomic>
#include "ThreadSafeQueue.hpp"

// ============================================================================
// Task 1: Simple Signal Between Threads
// ============================================================================

namespace Task1 {
    std::mutex mtx;
    std::condition_variable cv;
    bool ready = false;
    std::string data;

    /**
     * TODO: Implement the worker thread function
     * 
     * This function should:
     * 1. Acquire a unique_lock on mtx
     * 2. Wait on cv until 'ready' is true
     *    - Use cv.wait(lock, predicate) form to handle spurious wakeups
     * 3. Once signaled, process the data by printing it
     */
    void worker_thread() {
        std::cout << "Worker: Waiting for data...\n";
        
        // TODO: Wait for the signal using condition variable
        // Hint:
        // std::unique_lock<std::mutex> lock(mtx);
        // cv.wait(lock, []{ return ready; });
        
        // TODO: Process the data
        std::cout << "Worker: Received data: " << data << "\n";
    }

    /**
     * TODO: Implement the main thread function that signals the worker
     * 
     * This function should:
     * 1. Prepare the data (already done)
     * 2. Acquire lock, set ready = true
     * 3. Release lock, then notify the worker
     */
    void signal_worker() {
        // Simulate some preparation work
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        // TODO: Prepare data and signal the worker
        // 1. Lock the mutex (use lock_guard or unique_lock)
        // 2. Set data = "Hello from main thread!"
        // 3. Set ready = true
        // 4. Unlock (by leaving scope or calling unlock())
        // 5. Call cv.notify_one()
        
        std::cout << "Main: Data prepared and worker notified.\n";
    }

    void run() {
        std::cout << "\n=== Task 1: Simple Signal ===\n";
        
        std::thread worker(worker_thread);
        signal_worker();
        worker.join();
    }
}

// ============================================================================
// Task 2: Producer-Consumer with Bounded Queue
// ============================================================================

namespace Task2 {
    std::mutex mtx;
    std::condition_variable cv_not_empty;
    std::condition_variable cv_not_full;
    std::queue<int> buffer;
    const size_t MAX_SIZE = 5;
    std::atomic<bool> done{false};

    /**
     * TODO: Implement the producer function
     * 
     * The producer should:
     * 1. For each item (1 to num_items):
     *    a. Acquire unique_lock on mtx
     *    b. Wait on cv_not_full until buffer.size() < MAX_SIZE
     *    c. Push the item to buffer
     *    d. Print what was added
     *    e. Notify consumer via cv_not_empty
     * 2. After all items, set done = true and notify_all on cv_not_empty
     */
    void producer(int num_items) {
        for (int i = 1; i <= num_items; ++i) {
            // TODO: Implement bounded producer
            // Step 1: Lock
            // Step 2: Wait while buffer is full
            // Step 3: Add item
            // Step 4: Notify consumer
            
            std::cout << "Producer: Added item " << i 
                      << " (buffer size: " << buffer.size() << ")\n";
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
        // Signal completion
        done = true;
        cv_not_empty.notify_all();
    }

    /**
     * TODO: Implement the consumer function
     * 
     * The consumer should:
     * 1. Loop while not done or buffer not empty:
     *    a. Acquire unique_lock on mtx
     *    b. Wait on cv_not_empty until buffer not empty OR done
     *    c. If buffer empty and done, break
     *    d. Pop item from buffer
     *    e. Notify producer via cv_not_full
     *    f. Process the item (print it)
     */
    void consumer() {
        while (true) {
            int item;
            
            // TODO: Implement consumer logic
            // Step 1: Lock
            // Step 2: Wait while buffer is empty (but check 'done' too)
            // Step 3: Check if we should exit
            // Step 4: Get item and notify producer
            
            // Placeholder - remove when implementing
            if (done && buffer.empty()) break;
            
            std::cout << "Consumer: Processing item " << item << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
        
        std::cout << "Consumer: Done processing.\n";
    }

    void run() {
        std::cout << "\n=== Task 2: Producer-Consumer ===\n";
        
        // Reset state
        done = false;
        while (!buffer.empty()) buffer.pop();
        
        std::thread prod(producer, 10);
        std::thread cons(consumer);
        
        prod.join();
        cons.join();
    }
}

// ============================================================================
// Task 3: Multiple Consumers
// ============================================================================

namespace Task3 {
    /**
     * TODO: Modify the producer-consumer pattern to support multiple consumers
     * 
     * Use ThreadSafeQueue from the header file for this task.
     * 
     * Requirements:
     * 1. Create a ThreadSafeQueue<int> with max size 5
     * 2. One producer thread adds 20 items
     * 3. Three consumer threads process items
     * 4. Use a "poison pill" (special value like -1) to signal consumers to stop
     */
    
    void producer(ThreadSafeQueue<int>& queue, int num_items, int num_consumers) {
        for (int i = 1; i <= num_items; ++i) {
            // TODO: Push item to queue
            std::cout << "Producer: Adding item " << i << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        
        // TODO: Send poison pills to all consumers
        // Push -1 for each consumer to signal them to stop
        for (int i = 0; i < num_consumers; ++i) {
            // queue.push(-1);  // Poison pill
        }
    }
    
    void consumer(ThreadSafeQueue<int>& queue, int id) {
        while (true) {
            // TODO: Pop item from queue
            int item = 0;  // = queue.pop();
            
            // Check for poison pill
            if (item == -1) {
                std::cout << "Consumer " << id << ": Received stop signal\n";
                break;
            }
            
            std::cout << "Consumer " << id << ": Processing item " << item << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void run() {
        std::cout << "\n=== Task 3: Multiple Consumers ===\n";
        
        ThreadSafeQueue<int> queue(5);  // Bounded queue with max 5 items
        const int NUM_CONSUMERS = 3;
        
        std::thread prod(producer, std::ref(queue), 20, NUM_CONSUMERS);
        
        std::vector<std::thread> consumers;
        for (int i = 0; i < NUM_CONSUMERS; ++i) {
            consumers.emplace_back(consumer, std::ref(queue), i + 1);
        }
        
        prod.join();
        for (auto& c : consumers) {
            c.join();
        }
    }
}

// ============================================================================
// Task 4: Timed Wait
// ============================================================================

namespace Task4 {
    std::mutex mtx;
    std::condition_variable cv;
    bool data_ready = false;

    /**
     * TODO: Implement a function that waits with a timeout
     * 
     * Use cv.wait_for() to wait for a maximum duration.
     * Return true if the condition was met, false if timeout occurred.
     */
    bool wait_for_data(std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mtx);
        
        // TODO: Use wait_for with predicate
        // Returns true if predicate is true, false if timeout
        // bool result = cv.wait_for(lock, timeout, []{ return data_ready; });
        
        // Placeholder
        return false;
    }

    void delayed_signal(std::chrono::milliseconds delay) {
        std::this_thread::sleep_for(delay);
        {
            std::lock_guard<std::mutex> lock(mtx);
            data_ready = true;
        }
        cv.notify_one();
        std::cout << "Signal sent after " << delay.count() << "ms\n";
    }

    void run() {
        std::cout << "\n=== Task 4: Timed Wait ===\n";
        
        // Test 1: Signal arrives before timeout
        std::cout << "\nTest 1: Waiting 1000ms for signal that arrives in 500ms\n";
        data_ready = false;
        std::thread t1(delayed_signal, std::chrono::milliseconds(500));
        
        if (wait_for_data(std::chrono::milliseconds(1000))) {
            std::cout << "Success: Data received within timeout!\n";
        } else {
            std::cout << "Timeout: Data not received in time.\n";
        }
        t1.join();
        
        // Test 2: Timeout occurs before signal
        std::cout << "\nTest 2: Waiting 500ms for signal that arrives in 1000ms\n";
        data_ready = false;
        std::thread t2(delayed_signal, std::chrono::milliseconds(1000));
        
        if (wait_for_data(std::chrono::milliseconds(500))) {
            std::cout << "Success: Data received within timeout!\n";
        } else {
            std::cout << "Timeout: Data not received in time.\n";
        }
        t2.join();
    }
}

// ============================================================================
// Bonus: Barrier Implementation
// ============================================================================

namespace Bonus {
    /**
     * A barrier that blocks threads until N threads have arrived
     */
    class Barrier {
    public:
        explicit Barrier(size_t count) 
            : threshold_(count), count_(count), generation_(0) {}
        
        /**
         * TODO: Implement the wait function
         * 
         * Each thread calls wait(). The function should:
         * 1. Lock the mutex
         * 2. Save the current generation
         * 3. Decrement count_
         * 4. If count_ reaches 0:
         *    - Reset count_ to threshold_
         *    - Increment generation_
         *    - notify_all
         * 5. Otherwise, wait until generation changes
         */
        void wait() {
            std::unique_lock<std::mutex> lock(mutex_);
            
            // TODO: Implement barrier wait logic
            // Hint: Use generation_ to handle the "reusable barrier" problem
        }

    private:
        std::mutex mutex_;
        std::condition_variable cv_;
        size_t threshold_;
        size_t count_;
        size_t generation_;
    };

    void worker(Barrier& barrier, int id) {
        std::cout << "Thread " << id << ": Phase 1\n";
        barrier.wait();
        
        std::cout << "Thread " << id << ": Phase 2\n";
        barrier.wait();
        
        std::cout << "Thread " << id << ": Phase 3 (Done)\n";
    }

    void run() {
        std::cout << "\n=== Bonus: Barrier ===\n";
        
        const int NUM_THREADS = 4;
        Barrier barrier(NUM_THREADS);
        
        std::vector<std::thread> threads;
        for (int i = 0; i < NUM_THREADS; ++i) {
            threads.emplace_back(worker, std::ref(barrier), i + 1);
        }
        
        for (auto& t : threads) {
            t.join();
        }
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 81: Condition Variables                   \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    return 0;
}
