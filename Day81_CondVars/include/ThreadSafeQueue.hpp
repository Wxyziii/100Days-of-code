#ifndef THREAD_SAFE_QUEUE_HPP
#define THREAD_SAFE_QUEUE_HPP

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>
#include <chrono>

/**
 * @brief A thread-safe bounded queue using condition variables
 * 
 * This class demonstrates the producer-consumer pattern with:
 * - Blocking push when queue is full
 * - Blocking pop when queue is empty
 * - Proper use of condition variables for signaling
 * 
 * @tparam T The type of elements stored in the queue
 */
template <typename T>
class ThreadSafeQueue {
public:
    /**
     * @brief Construct a bounded thread-safe queue
     * @param max_size Maximum number of elements (0 = unbounded)
     */
    explicit ThreadSafeQueue(size_t max_size = 0) : max_size_(max_size) {}

    // Disable copy operations (mutex and condition_variable are not copyable)
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;

    /**
     * @brief Push an item to the queue, blocking if full
     * 
     * TODO: Implement this method
     * 1. Acquire a unique_lock on the mutex
     * 2. If bounded (max_size_ > 0), wait on cv_not_full_ until there's space
     *    - Use a predicate to check: queue_.size() < max_size_
     * 3. Push the item to queue_
     * 4. Notify one waiting consumer via cv_not_empty_
     * 
     * @param item The item to add to the queue
     */
    void push(T item) {
        // TODO: Implement blocking push
        // Hint: Use std::unique_lock and cv_not_full_.wait()
    }

    /**
     * @brief Pop an item from the queue, blocking if empty
     * 
     * TODO: Implement this method
     * 1. Acquire a unique_lock on the mutex
     * 2. Wait on cv_not_empty_ until there's an item
     *    - Use a predicate to check: !queue_.empty()
     * 3. Get and remove the front item
     * 4. Notify one waiting producer via cv_not_full_
     * 5. Return the item
     * 
     * @return The front item from the queue
     */
    T pop() {
        // TODO: Implement blocking pop
        // Hint: Use std::unique_lock and cv_not_empty_.wait()
        return T{};  // Placeholder
    }

    /**
     * @brief Try to pop with a timeout
     * 
     * TODO: Implement this method
     * 1. Acquire a unique_lock on the mutex
     * 2. Use cv_not_empty_.wait_for() with the timeout
     * 3. If timed out and queue still empty, return std::nullopt
     * 4. Otherwise, pop and return the item
     * 
     * @param timeout Maximum time to wait
     * @return The item if available, or std::nullopt if timeout
     */
    template <typename Rep, typename Period>
    std::optional<T> try_pop_for(const std::chrono::duration<Rep, Period>& timeout) {
        // TODO: Implement timed pop
        // Hint: Use cv_not_empty_.wait_for() which returns std::cv_status
        return std::nullopt;  // Placeholder
    }

    /**
     * @brief Check if the queue is empty (snapshot, may be stale)
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

    /**
     * @brief Get the current size (snapshot, may be stale)
     */
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

private:
    std::queue<T> queue_;
    size_t max_size_;  // 0 means unbounded

    mutable std::mutex mutex_;
    std::condition_variable cv_not_empty_;  // Signaled when queue becomes non-empty
    std::condition_variable cv_not_full_;   // Signaled when queue has space
};

#endif // THREAD_SAFE_QUEUE_HPP
