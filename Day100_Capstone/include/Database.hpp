#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>
#include <map>
#include <memory>
#include <filesystem>
#include <stdexcept>
#include "Table.hpp"

namespace minidb {

namespace fs = std::filesystem;

// ============================================
// Database Class
// ============================================

class Database {
private:
    std::string name;
    std::string dataDirectory;
    std::map<std::string, std::unique_ptr<Table>> tables;
    bool modified = false;
    
public:
    explicit Database(const std::string& dbName, const std::string& dataDir = "./data")
        : name(dbName), dataDirectory(dataDir) {
        
        // Create data directory if it doesn't exist
        if (!fs::exists(dataDirectory)) {
            fs::create_directories(dataDirectory);
        }
        
        // Load existing tables
        loadTables();
    }
    
    ~Database() {
        // Auto-save on destruction
        if (modified) {
            save();
        }
    }
    
    // Create a new table
    void createTable(const std::string& tableName, 
                     const std::vector<std::string>& columns) {
        // TODO: Implement table creation
        if (tables.find(tableName) != tables.end()) {
            throw std::runtime_error("Table already exists: " + tableName);
        }
        
        tables[tableName] = std::make_unique<Table>(tableName, columns);
        modified = true;
    }
    
    // Drop a table
    void dropTable(const std::string& tableName) {
        // TODO: Implement table deletion
        auto it = tables.find(tableName);
        if (it == tables.end()) {
            throw std::runtime_error("Table not found: " + tableName);
        }
        
        // Delete file
        std::string filepath = dataDirectory + "/" + tableName + ".tbl";
        if (fs::exists(filepath)) {
            fs::remove(filepath);
        }
        
        tables.erase(it);
        modified = true;
    }
    
    // Get table by name
    Table* getTable(const std::string& tableName) {
        auto it = tables.find(tableName);
        if (it == tables.end()) {
            return nullptr;
        }
        return it->second.get();
    }
    
    // List all tables
    std::vector<std::string> listTables() const {
        std::vector<std::string> result;
        for (const auto& [name, _] : tables) {
            result.push_back(name);
        }
        return result;
    }
    
    // Check if table exists
    bool tableExists(const std::string& tableName) const {
        return tables.find(tableName) != tables.end();
    }
    
    // Save all tables
    void save() {
        for (const auto& [name, table] : tables) {
            table->save(dataDirectory);
        }
        modified = false;
    }
    
    // Load tables from disk
    void loadTables() {
        // TODO: Implement loading all tables
        if (!fs::exists(dataDirectory)) {
            return;
        }
        
        for (const auto& entry : fs::directory_iterator(dataDirectory)) {
            if (entry.path().extension() == ".tbl") {
                try {
                    Table table = Table::load(entry.path().string());
                    tables[table.getName()] = std::make_unique<Table>(std::move(table));
                } catch (const std::exception& e) {
                    // Log error but continue loading other tables
                    std::cerr << "Warning: Failed to load " 
                              << entry.path() << ": " << e.what() << "\n";
                }
            }
        }
    }
    
    void markModified() { modified = true; }
    bool isModified() const { return modified; }
    
    const std::string& getName() const { return name; }
};

} // namespace minidb

#endif // DATABASE_HPP
