#ifndef QUERY_PARSER_HPP
#define QUERY_PARSER_HPP

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <regex>
#include "Database.hpp"
#include "Record.hpp"

namespace minidb {

// ============================================
// Query Result
// ============================================

struct QueryResult {
    bool success = false;
    std::string message;
    std::vector<Record> records;
    std::vector<std::string> columns;
    int affectedRows = 0;
    
    static QueryResult error(const std::string& msg) {
        QueryResult r;
        r.success = false;
        r.message = msg;
        return r;
    }
    
    static QueryResult ok(const std::string& msg, int affected = 0) {
        QueryResult r;
        r.success = true;
        r.message = msg;
        r.affectedRows = affected;
        return r;
    }
    
    static QueryResult data(const std::vector<Record>& recs, 
                           const std::vector<std::string>& cols) {
        QueryResult r;
        r.success = true;
        r.records = recs;
        r.columns = cols;
        r.affectedRows = static_cast<int>(recs.size());
        return r;
    }
};

// ============================================
// Query Parser
// ============================================

class QueryParser {
private:
    Database& db;
    
    std::vector<std::string> tokenize(const std::string& query) {
        std::vector<std::string> tokens;
        std::string current;
        bool inQuotes = false;
        
        for (size_t i = 0; i < query.length(); ++i) {
            char c = query[i];
            
            if (c == '\'' || c == '"') {
                inQuotes = !inQuotes;
                continue;
            }
            
            if (inQuotes) {
                current += c;
            } else if (std::isspace(c) || c == ',' || c == '(' || c == ')') {
                if (!current.empty()) {
                    tokens.push_back(current);
                    current.clear();
                }
                if (c == '(' || c == ')' || c == ',') {
                    tokens.push_back(std::string(1, c));
                }
            } else {
                current += c;
            }
        }
        
        if (!current.empty()) {
            tokens.push_back(current);
        }
        
        return tokens;
    }
    
    std::string toUpper(const std::string& s) {
        std::string result = s;
        std::transform(result.begin(), result.end(), result.begin(), ::toupper);
        return result;
    }
    
public:
    explicit QueryParser(Database& database) : db(database) {}
    
    QueryResult execute(const std::string& query) {
        // TODO: Parse and execute query
        
        auto tokens = tokenize(query);
        if (tokens.empty()) {
            return QueryResult::error("Empty query");
        }
        
        std::string command = toUpper(tokens[0]);
        
        if (command == "CREATE") {
            return executeCreate(tokens);
        } else if (command == "DROP") {
            return executeDrop(tokens);
        } else if (command == "INSERT") {
            return executeInsert(tokens);
        } else if (command == "SELECT") {
            return executeSelect(tokens);
        } else if (command == "UPDATE") {
            return executeUpdate(tokens);
        } else if (command == "DELETE") {
            return executeDelete(tokens);
        } else if (command == "SHOW") {
            return executeShow(tokens);
        } else if (command == "SAVE") {
            return executeSave();
        } else if (command == "HELP") {
            return executeHelp();
        }
        
        return QueryResult::error("Unknown command: " + command);
    }
    
private:
    // CREATE TABLE name (col1, col2, ...)
    QueryResult executeCreate(const std::vector<std::string>& tokens) {
        // TODO: Implement CREATE TABLE
        if (tokens.size() < 4 || toUpper(tokens[1]) != "TABLE") {
            return QueryResult::error("Syntax: CREATE TABLE name (col1, col2, ...)");
        }
        
        std::string tableName = tokens[2];
        std::vector<std::string> columns;
        
        // Parse columns between ( and )
        bool inParens = false;
        for (size_t i = 3; i < tokens.size(); ++i) {
            if (tokens[i] == "(") {
                inParens = true;
            } else if (tokens[i] == ")") {
                inParens = false;
            } else if (tokens[i] != "," && inParens) {
                columns.push_back(tokens[i]);
            }
        }
        
        if (columns.empty()) {
            return QueryResult::error("No columns specified");
        }
        
        try {
            db.createTable(tableName, columns);
            return QueryResult::ok("Table '" + tableName + "' created.");
        } catch (const std::exception& e) {
            return QueryResult::error(e.what());
        }
    }
    
    // DROP TABLE name
    QueryResult executeDrop(const std::vector<std::string>& tokens) {
        // TODO: Implement DROP TABLE
        if (tokens.size() != 3 || toUpper(tokens[1]) != "TABLE") {
            return QueryResult::error("Syntax: DROP TABLE name");
        }
        
        try {
            db.dropTable(tokens[2]);
            return QueryResult::ok("Table dropped.");
        } catch (const std::exception& e) {
            return QueryResult::error(e.what());
        }
    }
    
    // INSERT INTO table VALUES (v1, v2, ...)
    QueryResult executeInsert(const std::vector<std::string>& tokens) {
        // TODO: Implement INSERT
        if (tokens.size() < 5 || toUpper(tokens[1]) != "INTO") {
            return QueryResult::error("Syntax: INSERT INTO table VALUES (v1, v2, ...)");
        }
        
        std::string tableName = tokens[2];
        Table* table = db.getTable(tableName);
        
        if (!table) {
            return QueryResult::error("Table not found: " + tableName);
        }
        
        // Find VALUES keyword
        size_t valuesIdx = 3;
        for (; valuesIdx < tokens.size() && toUpper(tokens[valuesIdx]) != "VALUES"; ++valuesIdx);
        
        if (valuesIdx >= tokens.size()) {
            return QueryResult::error("Missing VALUES keyword");
        }
        
        // Parse values
        std::vector<Value> values;
        for (size_t i = valuesIdx + 1; i < tokens.size(); ++i) {
            if (tokens[i] != "(" && tokens[i] != ")" && tokens[i] != ",") {
                values.push_back(stringToValue(tokens[i]));
            }
        }
        
        try {
            table->insert(values);
            db.markModified();
            return QueryResult::ok("Inserted 1 row.", 1);
        } catch (const std::exception& e) {
            return QueryResult::error(e.what());
        }
    }
    
    // SELECT * FROM table [WHERE condition]
    QueryResult executeSelect(const std::vector<std::string>& tokens) {
        // TODO: Implement SELECT
        if (tokens.size() < 4) {
            return QueryResult::error("Syntax: SELECT * FROM table [WHERE ...]");
        }
        
        // Find FROM
        size_t fromIdx = 1;
        for (; fromIdx < tokens.size() && toUpper(tokens[fromIdx]) != "FROM"; ++fromIdx);
        
        if (fromIdx + 1 >= tokens.size()) {
            return QueryResult::error("Missing table name");
        }
        
        std::string tableName = tokens[fromIdx + 1];
        Table* table = db.getTable(tableName);
        
        if (!table) {
            return QueryResult::error("Table not found: " + tableName);
        }
        
        // Get column names
        std::vector<std::string> colNames;
        for (const auto& col : table->getColumns()) {
            colNames.push_back(col.name);
        }
        
        // Check for WHERE clause
        size_t whereIdx = fromIdx + 2;
        for (; whereIdx < tokens.size() && toUpper(tokens[whereIdx]) != "WHERE"; ++whereIdx);
        
        std::vector<Record> results;
        
        if (whereIdx < tokens.size() && tokens.size() >= whereIdx + 4) {
            // Parse WHERE condition
            std::string colName = tokens[whereIdx + 1];
            std::string op = tokens[whereIdx + 2];
            std::string valueStr = tokens[whereIdx + 3];
            
            int colIdx = table->getColumnIndex(colName);
            if (colIdx < 0) {
                return QueryResult::error("Unknown column: " + colName);
            }
            
            Value compareValue = stringToValue(valueStr);
            
            results = table->selectWhere([colIdx, op, compareValue](const Record& r) {
                Value val = r.getValue(static_cast<size_t>(colIdx));
                
                if (op == "=") {
                    return val == compareValue;
                } else if (op == "!=" || op == "<>") {
                    return val != compareValue;
                } else if (op == ">") {
                    // Simplified: only works for numbers
                    if (std::holds_alternative<int>(val) && std::holds_alternative<int>(compareValue)) {
                        return std::get<int>(val) > std::get<int>(compareValue);
                    }
                    return false;
                } else if (op == "<") {
                    if (std::holds_alternative<int>(val) && std::holds_alternative<int>(compareValue)) {
                        return std::get<int>(val) < std::get<int>(compareValue);
                    }
                    return false;
                }
                return false;
            });
        } else {
            results = table->selectAll();
        }
        
        return QueryResult::data(results, colNames);
    }
    
    // UPDATE table SET col = val [WHERE ...]
    QueryResult executeUpdate(const std::vector<std::string>& tokens) {
        // TODO: Implement UPDATE
        if (tokens.size() < 6) {
            return QueryResult::error("Syntax: UPDATE table SET col = val [WHERE ...]");
        }
        
        std::string tableName = tokens[1];
        Table* table = db.getTable(tableName);
        
        if (!table) {
            return QueryResult::error("Table not found: " + tableName);
        }
        
        // Find SET
        if (toUpper(tokens[2]) != "SET") {
            return QueryResult::error("Missing SET keyword");
        }
        
        std::string setCol = tokens[3];
        if (tokens[4] != "=") {
            return QueryResult::error("Missing = in SET clause");
        }
        std::string setValue = tokens[5];
        
        // Check for WHERE
        auto predicate = [](const Record&) { return true; }; // Default: update all
        
        size_t whereIdx = 6;
        for (; whereIdx < tokens.size() && toUpper(tokens[whereIdx]) != "WHERE"; ++whereIdx);
        
        if (whereIdx < tokens.size() && tokens.size() >= whereIdx + 4) {
            std::string whereCol = tokens[whereIdx + 1];
            std::string op = tokens[whereIdx + 2];
            std::string whereVal = tokens[whereIdx + 3];
            
            int colIdx = table->getColumnIndex(whereCol);
            if (colIdx < 0) {
                return QueryResult::error("Unknown column: " + whereCol);
            }
            
            Value compareValue = stringToValue(whereVal);
            
            try {
                int count = table->updateWhere(
                    [colIdx, compareValue](const Record& r) {
                        return r.getValue(static_cast<size_t>(colIdx)) == compareValue;
                    },
                    setCol,
                    stringToValue(setValue)
                );
                db.markModified();
                return QueryResult::ok("Updated " + std::to_string(count) + " row(s).", count);
            } catch (const std::exception& e) {
                return QueryResult::error(e.what());
            }
        } else {
            try {
                int count = table->updateWhere(predicate, setCol, stringToValue(setValue));
                db.markModified();
                return QueryResult::ok("Updated " + std::to_string(count) + " row(s).", count);
            } catch (const std::exception& e) {
                return QueryResult::error(e.what());
            }
        }
    }
    
    // DELETE FROM table [WHERE ...]
    QueryResult executeDelete(const std::vector<std::string>& tokens) {
        // TODO: Implement DELETE
        if (tokens.size() < 3 || toUpper(tokens[1]) != "FROM") {
            return QueryResult::error("Syntax: DELETE FROM table [WHERE ...]");
        }
        
        std::string tableName = tokens[2];
        Table* table = db.getTable(tableName);
        
        if (!table) {
            return QueryResult::error("Table not found: " + tableName);
        }
        
        // Check for WHERE
        size_t whereIdx = 3;
        for (; whereIdx < tokens.size() && toUpper(tokens[whereIdx]) != "WHERE"; ++whereIdx);
        
        int count;
        if (whereIdx < tokens.size() && tokens.size() >= whereIdx + 4) {
            std::string whereCol = tokens[whereIdx + 1];
            std::string op = tokens[whereIdx + 2];
            std::string whereVal = tokens[whereIdx + 3];
            
            int colIdx = table->getColumnIndex(whereCol);
            if (colIdx < 0) {
                return QueryResult::error("Unknown column: " + whereCol);
            }
            
            Value compareValue = stringToValue(whereVal);
            
            count = table->deleteWhere([colIdx, compareValue](const Record& r) {
                return r.getValue(static_cast<size_t>(colIdx)) == compareValue;
            });
        } else {
            // Delete all
            count = table->deleteWhere([](const Record&) { return true; });
        }
        
        db.markModified();
        return QueryResult::ok("Deleted " + std::to_string(count) + " row(s).", count);
    }
    
    // SHOW TABLES
    QueryResult executeShow(const std::vector<std::string>& tokens) {
        if (tokens.size() < 2) {
            return QueryResult::error("Syntax: SHOW TABLES");
        }
        
        if (toUpper(tokens[1]) == "TABLES") {
            auto tables = db.listTables();
            std::string msg = "Tables:\n";
            for (const auto& t : tables) {
                msg += "  - " + t + "\n";
            }
            if (tables.empty()) {
                msg = "No tables found.";
            }
            return QueryResult::ok(msg);
        }
        
        return QueryResult::error("Unknown SHOW command");
    }
    
    // SAVE
    QueryResult executeSave() {
        try {
            db.save();
            return QueryResult::ok("Database saved.");
        } catch (const std::exception& e) {
            return QueryResult::error(std::string("Save failed: ") + e.what());
        }
    }
    
    // HELP
    QueryResult executeHelp() {
        std::string help = R"(
Available commands:
  CREATE TABLE name (col1, col2, ...)  - Create a new table
  DROP TABLE name                       - Delete a table
  INSERT INTO table VALUES (v1, v2, ...) - Insert a row
  SELECT * FROM table [WHERE col = val]  - Query data
  UPDATE table SET col = val [WHERE ...] - Update rows
  DELETE FROM table [WHERE col = val]    - Delete rows
  SHOW TABLES                            - List all tables
  SAVE                                   - Save to disk
  HELP                                   - Show this help
  EXIT                                   - Exit the program
)";
        return QueryResult::ok(help);
    }
};

} // namespace minidb

#endif // QUERY_PARSER_HPP
