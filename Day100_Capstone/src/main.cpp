/**
 * Day 100: Capstone Project - Mini Database Engine
 * 
 * 🎉 CONGRATULATIONS on completing 100 Days of C++! 🎉
 * 
 * This capstone project combines concepts from throughout the challenge:
 * - File I/O for persistence
 * - Data structures for storage and indexing
 * - OOP for abstraction (Database, Table, Record classes)
 * - Exception handling for robustness
 * - Command-line interface for user interaction
 * 
 * Usage:
 *   ./minidb              - Start interactive mode
 *   ./minidb --demo       - Run demonstration
 */

#include <iostream>
#include <string>
#include "Database.hpp"
#include "QueryParser.hpp"
#include "CLI.hpp"

using namespace minidb;

void runDemo(Database& db) {
    std::cout << "\n=== MiniDB Demonstration ===\n\n";
    
    QueryParser parser(db);
    
    // Demo queries
    std::vector<std::string> queries = {
        "HELP",
        "CREATE TABLE users (name, email, age)",
        "INSERT INTO users VALUES (Alice, alice@email.com, 25)",
        "INSERT INTO users VALUES (Bob, bob@email.com, 30)",
        "INSERT INTO users VALUES (Charlie, charlie@email.com, 22)",
        "SELECT * FROM users",
        "SELECT * FROM users WHERE age > 24",
        "UPDATE users SET age = 26 WHERE name = Alice",
        "SELECT * FROM users",
        "DELETE FROM users WHERE name = Charlie",
        "SELECT * FROM users",
        "SHOW TABLES",
        "SAVE"
    };
    
    for (const auto& query : queries) {
        std::cout << "MiniDB> " << query << "\n";
        QueryResult result = parser.execute(query);
        
        if (!result.success) {
            std::cout << "Error: " << result.message << "\n";
        } else if (!result.records.empty()) {
            // Simple output for demo
            std::cout << "(" << result.records.size() << " rows)\n";
            for (const auto& record : result.records) {
                std::cout << "  [" << record.getId() << "] ";
                for (size_t i = 0; i < record.columnCount(); ++i) {
                    std::cout << valueToString(record.getValue(i)) << " | ";
                }
                std::cout << "\n";
            }
        } else {
            std::cout << result.message << "\n";
        }
        std::cout << "\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << "   Day 100: Mini Database Engine\n";
    std::cout << "   🎉 100 Days of C++ Capstone 🎉\n";
    std::cout << "========================================\n";
    
    try {
        // Create database
        Database db("minidb", "./minidb_data");
        
        // Check for demo mode
        if (argc > 1 && std::string(argv[1]) == "--demo") {
            runDemo(db);
            return 0;
        }
        
        // Interactive mode
        CLI cli(db);
        cli.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "   🏆 Congratulations! 🏆\n";
    std::cout << "   You've completed 100 Days of C++!\n";
    std::cout << "========================================\n";
    
    return 0;
}
