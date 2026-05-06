#ifndef RAII_WRAPPERS_HPP
#define RAII_WRAPPERS_HPP

#include <cstdio>
#include <string>
#include <stdexcept>
#include <utility>
#include <functional>
#include <mutex>
#include <iostream>

/**
 * @brief RAII wrapper for C-style FILE*
 * 
 * Demonstrates basic RAII principles:
 * - Resource acquired in constructor
 * - Resource released in destructor
 * - Copy disabled, move enabled
 */
class FileWrapper {
public:
    enum class Mode { Read, Write, Append };

    /**
     * TODO: Implement constructor
     * 
     * 1. Convert Mode to C-style mode string ("r", "w", "a")
     * 2. Open file using fopen()
     * 3. If file fails to open, throw std::runtime_error
     * 4. Print message: "FileWrapper: Opened '{filename}'"
     */
    explicit FileWrapper(const std::string& filename, Mode mode = Mode::Read)
        : file_(nullptr), filename_(filename) {
        // TODO: Implement file opening logic
    }

    /**
     * TODO: Implement destructor
     * 
     * 1. If file_ is not null, close it with fclose()
     * 2. Print message: "FileWrapper: Closed '{filename}'"
     */
    ~FileWrapper() {
        // TODO: Implement cleanup
    }

    // Disable copy operations
    FileWrapper(const FileWrapper&) = delete;
    FileWrapper& operator=(const FileWrapper&) = delete;

    /**
     * TODO: Implement move constructor
     * 
     * 1. Take ownership of other's file handle
     * 2. Set other's file handle to nullptr
     */
    FileWrapper(FileWrapper&& other) noexcept
        : file_(nullptr), filename_(std::move(other.filename_)) {
        // TODO: Implement move construction
    }

    /**
     * TODO: Implement move assignment
     * 
     * 1. Close current file if open
     * 2. Take ownership of other's file handle
     * 3. Set other's file handle to nullptr
     */
    FileWrapper& operator=(FileWrapper&& other) noexcept {
        // TODO: Implement move assignment
        return *this;
    }

    /**
     * TODO: Implement write method
     */
    void write(const std::string& data) {
        if (!file_) throw std::runtime_error("File not open");
        // TODO: Use fwrite or fputs to write data
    }

    /**
     * TODO: Implement read method
     */
    std::string read(size_t max_bytes = 1024) {
        if (!file_) throw std::runtime_error("File not open");
        // TODO: Use fread to read data
        return "";
    }

    bool is_open() const { return file_ != nullptr; }

private:
    FILE* file_;
    std::string filename_;
};


/**
 * @brief Simple lock_guard implementation
 * 
 * Demonstrates RAII for mutex locking
 */
template <typename Mutex>
class SimpleLockGuard {
public:
    /**
     * TODO: Implement constructor
     * 
     * 1. Store reference to mutex
     * 2. Lock the mutex
     */
    explicit SimpleLockGuard(Mutex& mtx) : mutex_(mtx) {
        // TODO: Lock the mutex
    }

    /**
     * TODO: Implement destructor
     * 
     * Unlock the mutex
     */
    ~SimpleLockGuard() {
        // TODO: Unlock the mutex
    }

    // Non-copyable, non-movable
    SimpleLockGuard(const SimpleLockGuard&) = delete;
    SimpleLockGuard& operator=(const SimpleLockGuard&) = delete;
    SimpleLockGuard(SimpleLockGuard&&) = delete;
    SimpleLockGuard& operator=(SimpleLockGuard&&) = delete;

private:
    Mutex& mutex_;
};


/**
 * @brief ScopeGuard for arbitrary cleanup actions
 * 
 * Calls a function when the guard goes out of scope,
 * unless dismiss() is called.
 */
template <typename Func>
class ScopeGuard {
public:
    /**
     * TODO: Implement constructor
     * 
     * Store the cleanup function and set active to true
     */
    explicit ScopeGuard(Func func) : func_(std::move(func)), active_(true) {
        // Constructor initializes members
    }

    /**
     * TODO: Implement destructor
     * 
     * If active, call the cleanup function
     */
    ~ScopeGuard() {
        // TODO: Call func_ if active_
    }

    // Move-only
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    ScopeGuard(ScopeGuard&& other) noexcept 
        : func_(std::move(other.func_)), active_(other.active_) {
        other.active_ = false;
    }

    ScopeGuard& operator=(ScopeGuard&&) = delete;

    /**
     * Dismiss the guard - cleanup will NOT be called
     */
    void dismiss() { active_ = false; }

private:
    Func func_;
    bool active_;
};

// Helper function to create ScopeGuard with type deduction
template <typename Func>
ScopeGuard<Func> make_scope_guard(Func&& func) {
    return ScopeGuard<Func>(std::forward<Func>(func));
}


/**
 * @brief RAII Database Transaction
 * 
 * Automatically rolls back transaction if not committed
 */
class Transaction {
public:
    /**
     * TODO: Implement constructor
     * 
     * 1. Store the connection name
     * 2. Start transaction (print "BEGIN TRANSACTION")
     * 3. Set committed_ to false
     */
    explicit Transaction(const std::string& connection_name)
        : connection_(connection_name), committed_(false) {
        // TODO: Begin transaction
        std::cout << "[" << connection_ << "] BEGIN TRANSACTION\n";
    }

    /**
     * TODO: Implement destructor
     * 
     * If not committed, roll back (print "ROLLBACK")
     */
    ~Transaction() {
        // TODO: Rollback if not committed
    }

    // Non-copyable, non-movable (transactions have identity)
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;
    Transaction(Transaction&&) = delete;
    Transaction& operator=(Transaction&&) = delete;

    /**
     * Execute a SQL statement (simulated)
     */
    void execute(const std::string& sql) {
        if (committed_) {
            throw std::runtime_error("Transaction already committed");
        }
        std::cout << "[" << connection_ << "] EXECUTE: " << sql << "\n";
    }

    /**
     * TODO: Implement commit
     * 
     * 1. Print "COMMIT"
     * 2. Set committed_ to true
     */
    void commit() {
        // TODO: Commit the transaction
    }

private:
    std::string connection_;
    bool committed_;
};

#endif // RAII_WRAPPERS_HPP
