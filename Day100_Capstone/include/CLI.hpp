#ifndef CLI_HPP
#define CLI_HPP

#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include "Database.hpp"
#include "QueryParser.hpp"

namespace minidb {

// ============================================
// Command Line Interface
// ============================================

class CLI {
private:
    Database& db;
    QueryParser parser;
    bool running = true;
    
    void printBanner() {
        std::cout << R"(
  __  __ _       _ ____  ____  
 |  \/  (_)_ __ (_)  _ \| __ ) 
 | |\/| | | '_ \| | | | |  _ \ 
 | |  | | | | | | | |_| | |_) |
 |_|  |_|_|_| |_|_|____/|____/ 
                               
)" << "\n";
        std::cout << "Welcome to MiniDB - A Simple Database Engine\n";
        std::cout << "Day 100 Capstone Project - 100 Days of C++\n";
        std::cout << "Type 'HELP' for available commands.\n\n";
    }
    
    void printResult(const QueryResult& result) {
        if (!result.success) {
            std::cout << "Error: " << result.message << "\n";
            return;
        }
        
        if (!result.records.empty()) {
            // Print table format
            printTable(result.records, result.columns);
            std::cout << result.affectedRows << " row(s) returned.\n";
        } else if (!result.message.empty()) {
            std::cout << result.message << "\n";
        }
    }
    
    void printTable(const std::vector<Record>& records, 
                    const std::vector<std::string>& columns) {
        if (records.empty()) {
            std::cout << "Empty result set.\n";
            return;
        }
        
        // Calculate column widths
        std::vector<size_t> widths(columns.size() + 1);
        widths[0] = 4;  // id column
        
        for (size_t i = 0; i < columns.size(); ++i) {
            widths[i + 1] = columns[i].length();
        }
        
        for (const auto& record : records) {
            widths[0] = std::max(widths[0], std::to_string(record.getId()).length());
            for (size_t i = 0; i < record.columnCount() && i < columns.size(); ++i) {
                widths[i + 1] = std::max(widths[i + 1], 
                    valueToString(record.getValue(i)).length());
            }
        }
        
        // Print header separator
        auto printSeparator = [&]() {
            std::cout << "+";
            for (size_t w : widths) {
                std::cout << std::string(w + 2, '-') << "+";
            }
            std::cout << "\n";
        };
        
        // Print header
        printSeparator();
        std::cout << "| " << std::left << std::setw(widths[0]) << "id" << " |";
        for (size_t i = 0; i < columns.size(); ++i) {
            std::cout << " " << std::left << std::setw(widths[i + 1]) 
                      << columns[i] << " |";
        }
        std::cout << "\n";
        printSeparator();
        
        // Print rows
        for (const auto& record : records) {
            std::cout << "| " << std::left << std::setw(widths[0]) 
                      << record.getId() << " |";
            for (size_t i = 0; i < record.columnCount() && i < columns.size(); ++i) {
                std::cout << " " << std::left << std::setw(widths[i + 1]) 
                          << valueToString(record.getValue(i)) << " |";
            }
            std::cout << "\n";
        }
        
        printSeparator();
    }
    
    std::string trim(const std::string& s) {
        auto start = s.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        auto end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }
    
public:
    explicit CLI(Database& database) : db(database), parser(database) {}
    
    void run() {
        printBanner();
        
        std::string line;
        while (running) {
            std::cout << "MiniDB> ";
            
            if (!std::getline(std::cin, line)) {
                break;  // EOF
            }
            
            line = trim(line);
            if (line.empty()) {
                continue;
            }
            
            // Check for EXIT command
            std::string upperLine = line;
            std::transform(upperLine.begin(), upperLine.end(), 
                          upperLine.begin(), ::toupper);
            
            if (upperLine == "EXIT" || upperLine == "QUIT") {
                std::cout << "Saving database...\n";
                db.save();
                std::cout << "Goodbye!\n";
                break;
            }
            
            // Execute query
            QueryResult result = parser.execute(line);
            printResult(result);
            std::cout << "\n";
        }
    }
    
    void stop() {
        running = false;
    }
};

} // namespace minidb

#endif // CLI_HPP
