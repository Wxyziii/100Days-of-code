#ifndef TABLE_HPP
#define TABLE_HPP

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include "Record.hpp"

namespace minidb {

// ============================================
// Column Definition
// ============================================

struct Column {
    std::string name;
    size_t index;
    
    Column(const std::string& n = "", size_t idx = 0) 
        : name(n), index(idx) {}
};

// ============================================
// Table Class
// ============================================

class Table {
private:
    std::string name;
    std::vector<Column> columns;
    std::map<std::string, size_t> columnIndex;
    std::vector<Record> records;
    int nextId = 1;
    
    // Primary key index for fast lookup
    std::map<int, size_t> primaryIndex;
    
public:
    Table() = default;
    
    explicit Table(const std::string& tableName) : name(tableName) {}
    
    Table(const std::string& tableName, const std::vector<std::string>& colNames)
        : name(tableName) {
        for (size_t i = 0; i < colNames.size(); ++i) {
            columns.push_back(Column(colNames[i], i));
            columnIndex[colNames[i]] = i;
        }
    }
    
    // Getters
    const std::string& getName() const { return name; }
    
    const std::vector<Column>& getColumns() const { return columns; }
    
    size_t columnCount() const { return columns.size(); }
    
    size_t rowCount() const { return records.size(); }
    
    int getColumnIndex(const std::string& colName) const {
        auto it = columnIndex.find(colName);
        if (it == columnIndex.end()) {
            return -1;
        }
        return static_cast<int>(it->second);
    }
    
    // Insert record
    int insert(const std::vector<Value>& values) {
        // TODO: Validate column count
        if (values.size() != columns.size()) {
            throw std::runtime_error("Column count mismatch");
        }
        
        Record record(nextId++, values);
        size_t idx = records.size();
        records.push_back(record);
        
        // Update primary index
        primaryIndex[record.getId()] = idx;
        
        return record.getId();
    }
    
    // Select all records
    std::vector<Record> selectAll() const {
        return records;
    }
    
    // Select with predicate
    std::vector<Record> selectWhere(
            std::function<bool(const Record&)> predicate) const {
        // TODO: Implement filtered select
        std::vector<Record> result;
        
        for (const auto& record : records) {
            if (predicate(record)) {
                result.push_back(record);
            }
        }
        
        return result;
    }
    
    // Find record by ID
    Record* findById(int id) {
        auto it = primaryIndex.find(id);
        if (it == primaryIndex.end()) {
            return nullptr;
        }
        return &records[it->second];
    }
    
    // Update records
    int updateWhere(
            std::function<bool(const Record&)> predicate,
            const std::string& column,
            const Value& newValue) {
        // TODO: Implement update
        int colIdx = getColumnIndex(column);
        if (colIdx < 0) {
            throw std::runtime_error("Unknown column: " + column);
        }
        
        int count = 0;
        for (auto& record : records) {
            if (predicate(record)) {
                record.setValue(static_cast<size_t>(colIdx), newValue);
                ++count;
            }
        }
        
        return count;
    }
    
    // Delete records
    int deleteWhere(std::function<bool(const Record&)> predicate) {
        // TODO: Implement delete
        int count = 0;
        
        auto it = records.begin();
        while (it != records.end()) {
            if (predicate(*it)) {
                primaryIndex.erase(it->getId());
                it = records.erase(it);
                ++count;
            } else {
                ++it;
            }
        }
        
        // Rebuild primary index
        rebuildIndex();
        
        return count;
    }
    
    // Rebuild primary index
    void rebuildIndex() {
        primaryIndex.clear();
        for (size_t i = 0; i < records.size(); ++i) {
            primaryIndex[records[i].getId()] = i;
        }
    }
    
    // Save to file
    void save(const std::string& directory) const {
        // TODO: Implement file persistence
        std::string filename = directory + "/" + name + ".tbl";
        std::ofstream file(filename);
        
        if (!file) {
            throw std::runtime_error("Cannot open file for writing: " + filename);
        }
        
        // Write header: table name and columns
        file << name << "\n";
        file << columns.size() << "\n";
        for (const auto& col : columns) {
            file << col.name << "\n";
        }
        
        // Write records
        file << records.size() << "\n";
        for (const auto& record : records) {
            file << record.serialize() << "\n";
        }
        
        // Write next ID
        file << nextId << "\n";
    }
    
    // Load from file
    static Table load(const std::string& filepath) {
        // TODO: Implement loading from file
        std::ifstream file(filepath);
        
        if (!file) {
            throw std::runtime_error("Cannot open file: " + filepath);
        }
        
        Table table;
        
        // Read header
        std::getline(file, table.name);
        
        size_t numColumns;
        file >> numColumns;
        file.ignore();
        
        for (size_t i = 0; i < numColumns; ++i) {
            std::string colName;
            std::getline(file, colName);
            table.columns.push_back(Column(colName, i));
            table.columnIndex[colName] = i;
        }
        
        // Read records
        size_t numRecords;
        file >> numRecords;
        file.ignore();
        
        for (size_t i = 0; i < numRecords; ++i) {
            std::string line;
            std::getline(file, line);
            table.records.push_back(Record::deserialize(line));
        }
        
        // Read next ID
        file >> table.nextId;
        
        table.rebuildIndex();
        
        return table;
    }
};

} // namespace minidb

#endif // TABLE_HPP
