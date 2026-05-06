/**
 * Day 88: Design Pattern - Singleton
 * 
 * This program demonstrates the Singleton design pattern:
 * - Meyers' Singleton (thread-safe in C++11)
 * - Configuration manager
 * - Logger
 * - Connection pool
 * - Testable Singleton with dependency injection
 */

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "Singleton.hpp"

// ============================================================================
// Task 1: Configuration Singleton
// ============================================================================

namespace Task1 {
    /**
     * TODO: Demonstrate the Configuration singleton
     * 
     * 1. Set some configuration values
     * 2. Read them back
     * 3. Verify same instance from multiple calls
     */
    void run() {
        std::cout << "\n=== Task 1: Configuration Singleton ===\n";
        
        // First access creates the instance
        std::cout << "\nFirst access:\n";
        Configuration& config1 = Configuration::getInstance();
        
        // Set some values
        config1.set("app_name", "MyApplication");
        config1.set("version", "1.0.0");
        config1.set("max_connections", "10");
        
        // Second access returns same instance
        std::cout << "\nSecond access (same instance):\n";
        Configuration& config2 = Configuration::getInstance();
        
        // Verify it's the same instance
        std::cout << "\nReading values:\n";
        std::cout << "  app_name = " << config2.get("app_name") << "\n";
        std::cout << "  version = " << config2.get("version") << "\n";
        std::cout << "  missing_key = " << config2.get("missing_key", "default") << "\n";
        
        // Address comparison
        std::cout << "\nSame instance? " << std::boolalpha 
                  << (&config1 == &config2) << "\n";
    }
}

// ============================================================================
// Task 2: Thread-Safe Logger
// ============================================================================

namespace Task2 {
    /**
     * TODO: Test the Logger singleton with multiple threads
     */
    
    void worker_thread(int id) {
        Logger& log = Logger::getInstance();
        
        for (int i = 0; i < 3; ++i) {
            log.info("Thread " + std::to_string(id) + " - iteration " + std::to_string(i));
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }

    void run() {
        std::cout << "\n=== Task 2: Thread-Safe Logger ===\n";
        
        Logger& log = Logger::getInstance();
        
        // Test different log levels
        std::cout << "\nLog levels test:\n";
        log.debug("This is a debug message");
        log.info("This is an info message");
        log.warning("This is a warning message");
        log.error("This is an error message");
        
        // Set minimum level
        std::cout << "\nSetting minimum level to WARNING:\n";
        log.setMinLevel(Logger::Level::WARNING);
        log.debug("Debug - should not appear");
        log.info("Info - should not appear");
        log.warning("Warning - should appear");
        log.error("Error - should appear");
        
        // Reset to debug
        log.setMinLevel(Logger::Level::DEBUG);
        
        // Test thread safety
        std::cout << "\nThread safety test (3 threads, 3 messages each):\n";
        std::vector<std::thread> threads;
        
        for (int i = 1; i <= 3; ++i) {
            threads.emplace_back(worker_thread, i);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        log.info("All threads completed");
    }
}

// ============================================================================
// Task 3: Connection Pool
// ============================================================================

namespace Task3 {
    /**
     * TODO: Test the Connection Pool singleton
     */
    
    void database_operation(int id) {
        // Get connection using RAII handle
        ConnectionHandle conn;
        
        if (conn) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            conn->execute("SELECT * FROM table" + std::to_string(id));
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        // Connection automatically released when handle goes out of scope
    }

    void run() {
        std::cout << "\n=== Task 3: Connection Pool ===\n";
        
        ConnectionPool& pool = ConnectionPool::getInstance();
        std::cout << "\nPool size: " << pool.poolSize() << "\n";
        std::cout << "Available: " << pool.availableCount() << "\n";
        
        // Manual connection management
        std::cout << "\nManual connection management:\n";
        {
            Connection* c1 = pool.getConnection();
            Connection* c2 = pool.getConnection();
            
            if (c1) c1->execute("Query 1");
            if (c2) c2->execute("Query 2");
            
            pool.releaseConnection(c1);
            pool.releaseConnection(c2);
        }
        
        // RAII-based management
        std::cout << "\nRAII-based management:\n";
        {
            ConnectionHandle h1;
            ConnectionHandle h2;
            
            if (h1) h1->execute("RAII Query 1");
            if (h2) h2->execute("RAII Query 2");
            
            // Connections released automatically
        }
        std::cout << "After scope: Available = " << pool.availableCount() << "\n";
        
        // Concurrent access
        std::cout << "\nConcurrent access (7 threads, 5 connections):\n";
        std::vector<std::thread> threads;
        
        for (int i = 0; i < 7; ++i) {
            threads.emplace_back(database_operation, i + 1);
        }
        
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "Final available: " << pool.availableCount() << "\n";
    }
}

// ============================================================================
// Task 4: Singleton with CRTP Base
// ============================================================================

namespace Task4 {
    /**
     * Example of using SingletonBase template
     */
    class AudioManager : public SingletonBase<AudioManager> {
        friend class SingletonBase<AudioManager>;
    
    private:
        AudioManager() {
            std::cout << "  AudioManager created\n";
        }
        
    public:
        void playSound(const std::string& name) {
            std::cout << "  Playing sound: " << name << "\n";
        }
        
        void setVolume(int level) {
            volume_ = level;
            std::cout << "  Volume set to: " << volume_ << "\n";
        }
        
    private:
        int volume_ = 50;
    };

    void run() {
        std::cout << "\n=== Task 4: Singleton with CRTP ===\n";
        
        std::cout << "\nFirst access:\n";
        AudioManager::getInstance().setVolume(75);
        
        std::cout << "\nSecond access:\n";
        AudioManager::getInstance().playSound("explosion.wav");
        AudioManager::getInstance().playSound("music.mp3");
        
        // Verify same instance
        auto& a1 = AudioManager::getInstance();
        auto& a2 = AudioManager::getInstance();
        std::cout << "\nSame instance? " << (&a1 == &a2) << "\n";
    }
}

// ============================================================================
// Task 5: Testable Singleton (Service Locator)
// ============================================================================

namespace Task5 {
    /**
     * Mock authentication service for testing
     */
    class MockAuthService : public IAuthService {
    public:
        bool authenticate(const std::string& user, const std::string& pass) override {
            std::cout << "  Mock auth: always returns true for " << user << "\n";
            return true;
        }
        
        void logout(const std::string& user) override {
            std::cout << "  Mock auth: mock logout for " << user << "\n";
        }
    };
    
    void perform_login(const std::string& user, const std::string& pass) {
        IAuthService& auth = ServiceLocator::getInstance().getAuthService();
        
        if (auth.authenticate(user, pass)) {
            std::cout << "  Login successful for " << user << "\n";
        } else {
            std::cout << "  Login failed for " << user << "\n";
        }
    }

    void run() {
        std::cout << "\n=== Task 5: Testable Singleton ===\n";
        
        // Production usage (real service)
        std::cout << "\nWith real auth service:\n";
        ServiceLocator::getInstance().reset();  // Ensure fresh start
        perform_login("alice", "wrong");
        perform_login("bob", "secret");
        
        // Test usage (mock service)
        std::cout << "\nWith mock auth service (for testing):\n";
        ServiceLocator::getInstance().setAuthService(
            std::make_unique<MockAuthService>()
        );
        perform_login("test_user", "any_password");
        
        // Reset to production
        std::cout << "\nReset to real service:\n";
        ServiceLocator::getInstance().reset();
        perform_login("charlie", "secret");
    }
}

// ============================================================================
// Bonus: Multiton (Multiple Named Instances)
// ============================================================================

namespace Bonus {
    /**
     * Multiton - maintains a map of named instances
     */
    class NamedLogger {
    public:
        static NamedLogger& getInstance(const std::string& name) {
            static std::map<std::string, std::unique_ptr<NamedLogger>> instances;
            static std::mutex mutex;
            
            std::lock_guard<std::mutex> lock(mutex);
            
            auto it = instances.find(name);
            if (it == instances.end()) {
                instances[name] = std::unique_ptr<NamedLogger>(new NamedLogger(name));
            }
            return *instances[name];
        }
        
        void log(const std::string& message) {
            std::cout << "[" << name_ << "] " << message << "\n";
        }
        
    private:
        explicit NamedLogger(const std::string& name) : name_(name) {
            std::cout << "  Created logger: " << name_ << "\n";
        }
        
        std::string name_;
    };

    void run() {
        std::cout << "\n=== Bonus: Multiton Pattern ===\n";
        
        std::cout << "\nCreating named loggers:\n";
        NamedLogger::getInstance("Database").log("Connection established");
        NamedLogger::getInstance("Network").log("Server started");
        NamedLogger::getInstance("Database").log("Query executed");  // Same instance
        NamedLogger::getInstance("UI").log("Window opened");
        NamedLogger::getInstance("Network").log("Client connected");  // Same instance
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 88: Design Pattern - Singleton            \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== Program ending - Singletons will be destroyed ===\n";
    return 0;
}
