#ifndef SINGLETON_HPP
#define SINGLETON_HPP

#include <iostream>
#include <string>
#include <map>
#include <mutex>
#include <fstream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <queue>
#include <memory>
#include <vector>

// ============================================================================
// Configuration Singleton
// ============================================================================

/**
 * @brief Configuration manager using Meyers' Singleton
 * 
 * Stores application configuration as key-value pairs.
 * Thread-safe access to configuration values.
 */
class Configuration {
public:
    /**
     * TODO: Implement getInstance using Meyers' Singleton pattern
     * 
     * Return a reference to the single instance.
     */
    static Configuration& getInstance() {
        static Configuration instance;  // Meyers' Singleton - thread-safe in C++11
        return instance;
    }
    
    // Delete copy and assignment
    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;
    
    /**
     * Set a configuration value
     */
    void set(const std::string& key, const std::string& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        settings_[key] = value;
        std::cout << "  Config set: " << key << " = " << value << "\n";
    }
    
    /**
     * Get a configuration value
     */
    std::string get(const std::string& key, const std::string& default_value = "") const {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = settings_.find(key);
        return (it != settings_.end()) ? it->second : default_value;
    }
    
    /**
     * Check if key exists
     */
    bool has(const std::string& key) const {
        std::lock_guard<std::mutex> lock(mutex_);
        return settings_.find(key) != settings_.end();
    }
    
    /**
     * Load configuration from file (simulated)
     */
    void loadFromFile(const std::string& filename) {
        std::cout << "  Loading config from: " << filename << "\n";
        // Simulated - in real implementation, would parse file
    }

private:
    Configuration() {
        std::cout << "  Configuration instance created\n";
    }
    
    ~Configuration() {
        std::cout << "  Configuration instance destroyed\n";
    }

    std::map<std::string, std::string> settings_;
    mutable std::mutex mutex_;
};


// ============================================================================
// Logger Singleton
// ============================================================================

/**
 * @brief Thread-safe Logger Singleton
 */
class Logger {
public:
    enum class Level { DEBUG, INFO, WARNING, ERROR };
    
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    /**
     * TODO: Implement log method
     * 
     * Format: [TIMESTAMP] [LEVEL] message
     */
    void log(Level level, const std::string& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (level < min_level_) return;
        
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        
        std::cout << "[" << std::put_time(std::localtime(&time), "%H:%M:%S") << "] "
                  << "[" << level_to_string(level) << "] "
                  << message << "\n";
    }
    
    void debug(const std::string& msg) { log(Level::DEBUG, msg); }
    void info(const std::string& msg) { log(Level::INFO, msg); }
    void warning(const std::string& msg) { log(Level::WARNING, msg); }
    void error(const std::string& msg) { log(Level::ERROR, msg); }
    
    void setMinLevel(Level level) {
        std::lock_guard<std::mutex> lock(mutex_);
        min_level_ = level;
    }

private:
    Logger() : min_level_(Level::DEBUG) {
        std::cout << "  Logger instance created\n";
    }
    
    ~Logger() {
        std::cout << "  Logger instance destroyed\n";
    }
    
    static const char* level_to_string(Level level) {
        switch (level) {
            case Level::DEBUG:   return "DEBUG";
            case Level::INFO:    return "INFO ";
            case Level::WARNING: return "WARN ";
            case Level::ERROR:   return "ERROR";
        }
        return "UNKNOWN";
    }
    
    Level min_level_;
    std::mutex mutex_;
};


// ============================================================================
// Connection Pool Singleton
// ============================================================================

/**
 * @brief Simulated database connection
 */
class Connection {
public:
    explicit Connection(int id) : id_(id), in_use_(false) {
        std::cout << "    Connection " << id_ << " created\n";
    }
    
    int id() const { return id_; }
    bool inUse() const { return in_use_; }
    void setInUse(bool in_use) { in_use_ = in_use; }
    
    void execute(const std::string& query) {
        std::cout << "    Connection " << id_ << " executing: " << query << "\n";
    }

private:
    int id_;
    bool in_use_;
};

/**
 * @brief Connection Pool Singleton
 * 
 * Manages a pool of database connections.
 */
class ConnectionPool {
public:
    static ConnectionPool& getInstance() {
        static ConnectionPool instance;
        return instance;
    }
    
    ConnectionPool(const ConnectionPool&) = delete;
    ConnectionPool& operator=(const ConnectionPool&) = delete;
    
    /**
     * TODO: Implement getConnection
     * 
     * Return an available connection, or nullptr if pool exhausted.
     */
    Connection* getConnection() {
        std::lock_guard<std::mutex> lock(mutex_);
        
        for (auto& conn : connections_) {
            if (!conn->inUse()) {
                conn->setInUse(true);
                std::cout << "  Got connection " << conn->id() 
                          << " (available: " << availableCount() - 1 << ")\n";
                return conn.get();
            }
        }
        
        std::cout << "  No connections available!\n";
        return nullptr;
    }
    
    /**
     * TODO: Implement releaseConnection
     * 
     * Mark connection as available.
     */
    void releaseConnection(Connection* conn) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        for (auto& c : connections_) {
            if (c.get() == conn) {
                c->setInUse(false);
                std::cout << "  Released connection " << conn->id() 
                          << " (available: " << availableCount() << ")\n";
                return;
            }
        }
    }
    
    size_t poolSize() const { return connections_.size(); }
    
    size_t availableCount() const {
        size_t count = 0;
        for (const auto& conn : connections_) {
            if (!conn->inUse()) ++count;
        }
        return count;
    }

private:
    ConnectionPool(size_t pool_size = 5) {
        std::cout << "  ConnectionPool creating " << pool_size << " connections\n";
        for (size_t i = 0; i < pool_size; ++i) {
            connections_.push_back(std::make_unique<Connection>(static_cast<int>(i + 1)));
        }
    }
    
    ~ConnectionPool() {
        std::cout << "  ConnectionPool destroyed\n";
    }
    
    std::vector<std::unique_ptr<Connection>> connections_;
    std::mutex mutex_;
};


// ============================================================================
// RAII Connection Handle
// ============================================================================

/**
 * @brief RAII wrapper for connection pool connections
 * 
 * Automatically releases connection when handle goes out of scope.
 */
class ConnectionHandle {
public:
    ConnectionHandle() : conn_(ConnectionPool::getInstance().getConnection()) {}
    
    ~ConnectionHandle() {
        if (conn_) {
            ConnectionPool::getInstance().releaseConnection(conn_);
        }
    }
    
    ConnectionHandle(const ConnectionHandle&) = delete;
    ConnectionHandle& operator=(const ConnectionHandle&) = delete;
    
    ConnectionHandle(ConnectionHandle&& other) noexcept : conn_(other.conn_) {
        other.conn_ = nullptr;
    }
    
    Connection* get() { return conn_; }
    Connection* operator->() { return conn_; }
    explicit operator bool() const { return conn_ != nullptr; }

private:
    Connection* conn_;
};


// ============================================================================
// Singleton Template (Curiously Recurring Template Pattern)
// ============================================================================

/**
 * @brief Reusable Singleton base class using CRTP
 */
template <typename T>
class SingletonBase {
public:
    static T& getInstance() {
        static T instance;
        return instance;
    }
    
    SingletonBase(const SingletonBase&) = delete;
    SingletonBase& operator=(const SingletonBase&) = delete;

protected:
    SingletonBase() = default;
    ~SingletonBase() = default;
};

// Example usage:
// class MySingleton : public SingletonBase<MySingleton> {
//     friend class SingletonBase<MySingleton>;
// private:
//     MySingleton() = default;
// public:
//     void doStuff() { ... }
// };


// ============================================================================
// Testable Singleton (Dependency Injection friendly)
// ============================================================================

/**
 * @brief Interface for services (enables mocking)
 */
class IAuthService {
public:
    virtual ~IAuthService() = default;
    virtual bool authenticate(const std::string& user, const std::string& pass) = 0;
    virtual void logout(const std::string& user) = 0;
};

/**
 * @brief Real authentication service
 */
class AuthService : public IAuthService {
public:
    bool authenticate(const std::string& user, const std::string& pass) override {
        std::cout << "  Real auth: checking " << user << "\n";
        return pass == "secret";  // Simplified
    }
    
    void logout(const std::string& user) override {
        std::cout << "  Real auth: logged out " << user << "\n";
    }
};

/**
 * @brief Service locator that can be configured for testing
 */
class ServiceLocator {
public:
    static ServiceLocator& getInstance() {
        static ServiceLocator instance;
        return instance;
    }
    
    void setAuthService(std::unique_ptr<IAuthService> service) {
        auth_service_ = std::move(service);
    }
    
    IAuthService& getAuthService() {
        if (!auth_service_) {
            auth_service_ = std::make_unique<AuthService>();
        }
        return *auth_service_;
    }
    
    // For testing - reset all services
    void reset() {
        auth_service_.reset();
    }

private:
    ServiceLocator() = default;
    std::unique_ptr<IAuthService> auth_service_;
};

#endif // SINGLETON_HPP
