#ifndef RECORD_HPP
#define RECORD_HPP

#include <string>
#include <vector>
#include <variant>
#include <map>
#include <stdexcept>
#include <sstream>

namespace minidb {

// ============================================
// Value Type (supports multiple types)
// ============================================

using Value = std::variant<std::monostate, int, double, std::string>;

inline std::string valueToString(const Value& v) {
    if (std::holds_alternative<std::monostate>(v)) {
        return "NULL";
    } else if (std::holds_alternative<int>(v)) {
        return std::to_string(std::get<int>(v));
    } else if (std::holds_alternative<double>(v)) {
        std::ostringstream oss;
        oss << std::get<double>(v);
        return oss.str();
    } else if (std::holds_alternative<std::string>(v)) {
        return std::get<std::string>(v);
    }
    return "";
}

inline Value stringToValue(const std::string& s) {
    // Try to parse as int
    try {
        size_t pos;
        int intVal = std::stoi(s, &pos);
        if (pos == s.length()) {
            return intVal;
        }
    } catch (...) {}
    
    // Try to parse as double
    try {
        size_t pos;
        double dblVal = std::stod(s, &pos);
        if (pos == s.length()) {
            return dblVal;
        }
    } catch (...) {}
    
    // Return as string
    return s;
}

// ============================================
// Record Class
// ============================================

class Record {
private:
    int id;
    std::vector<Value> values;
    
public:
    Record() : id(-1) {}
    
    explicit Record(int recordId) : id(recordId) {}
    
    Record(int recordId, const std::vector<Value>& vals)
        : id(recordId), values(vals) {}
    
    // Getters
    int getId() const { return id; }
    
    const std::vector<Value>& getValues() const { return values; }
    
    Value getValue(size_t index) const {
        if (index >= values.size()) {
            throw std::out_of_range("Column index out of range");
        }
        return values[index];
    }
    
    size_t columnCount() const { return values.size(); }
    
    // Setters
    void setId(int newId) { id = newId; }
    
    void setValue(size_t index, const Value& val) {
        if (index >= values.size()) {
            throw std::out_of_range("Column index out of range");
        }
        values[index] = val;
    }
    
    void addValue(const Value& val) {
        values.push_back(val);
    }
    
    // Serialization
    std::string serialize() const {
        // TODO: Implement serialization for file storage
        // Format: id|value1|value2|value3|...
        std::ostringstream oss;
        oss << id;
        for (const auto& v : values) {
            oss << "|" << valueToString(v);
        }
        return oss.str();
    }
    
    static Record deserialize(const std::string& line) {
        // TODO: Implement deserialization
        // Parse: id|value1|value2|...
        Record record;
        
        std::istringstream iss(line);
        std::string token;
        
        // Parse ID
        if (std::getline(iss, token, '|')) {
            record.id = std::stoi(token);
        }
        
        // Parse values
        while (std::getline(iss, token, '|')) {
            if (token == "NULL") {
                record.values.push_back(std::monostate{});
            } else {
                record.values.push_back(stringToValue(token));
            }
        }
        
        return record;
    }
};

} // namespace minidb

#endif // RECORD_HPP
