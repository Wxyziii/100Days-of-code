#ifndef JSON_HPP
#define JSON_HPP

#include <string>
#include <vector>
#include <map>
#include <variant>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <cctype>

// ============================================
// JSON Value Types
// ============================================

class JsonValue;

using JsonNull = std::nullptr_t;
using JsonBool = bool;
using JsonNumber = double;
using JsonString = std::string;
using JsonArray = std::vector<JsonValue>;
using JsonObject = std::map<std::string, JsonValue>;

// ============================================
// JSON Value Class
// ============================================

class JsonValue {
public:
    using ValueType = std::variant<JsonNull, JsonBool, JsonNumber, JsonString, JsonArray, JsonObject>;
    
private:
    ValueType value;
    
public:
    // Constructors
    JsonValue() : value(nullptr) {}
    JsonValue(std::nullptr_t) : value(nullptr) {}
    JsonValue(bool b) : value(b) {}
    JsonValue(int n) : value(static_cast<double>(n)) {}
    JsonValue(double n) : value(n) {}
    JsonValue(const char* s) : value(std::string(s)) {}
    JsonValue(const std::string& s) : value(s) {}
    JsonValue(const JsonArray& arr) : value(arr) {}
    JsonValue(const JsonObject& obj) : value(obj) {}
    
    // Type checking
    bool isNull() const { return std::holds_alternative<JsonNull>(value); }
    bool isBool() const { return std::holds_alternative<JsonBool>(value); }
    bool isNumber() const { return std::holds_alternative<JsonNumber>(value); }
    bool isString() const { return std::holds_alternative<JsonString>(value); }
    bool isArray() const { return std::holds_alternative<JsonArray>(value); }
    bool isObject() const { return std::holds_alternative<JsonObject>(value); }
    
    // Accessors (with type checking)
    bool asBool() const {
        // TODO: Return boolean value or throw if wrong type
        if (!isBool()) throw std::runtime_error("Not a boolean");
        return std::get<JsonBool>(value);
    }
    
    double asNumber() const {
        // TODO: Return number value or throw if wrong type
        if (!isNumber()) throw std::runtime_error("Not a number");
        return std::get<JsonNumber>(value);
    }
    
    const std::string& asString() const {
        // TODO: Return string value or throw if wrong type
        if (!isString()) throw std::runtime_error("Not a string");
        return std::get<JsonString>(value);
    }
    
    const JsonArray& asArray() const {
        // TODO: Return array value or throw if wrong type
        if (!isArray()) throw std::runtime_error("Not an array");
        return std::get<JsonArray>(value);
    }
    
    const JsonObject& asObject() const {
        // TODO: Return object value or throw if wrong type
        if (!isObject()) throw std::runtime_error("Not an object");
        return std::get<JsonObject>(value);
    }
    
    // Array access
    JsonValue& operator[](size_t index) {
        // TODO: Access array element by index
        if (!isArray()) throw std::runtime_error("Not an array");
        return std::get<JsonArray>(value).at(index);
    }
    
    const JsonValue& operator[](size_t index) const {
        if (!isArray()) throw std::runtime_error("Not an array");
        return std::get<JsonArray>(value).at(index);
    }
    
    // Object access
    JsonValue& operator[](const std::string& key) {
        // TODO: Access object member by key
        if (!isObject()) throw std::runtime_error("Not an object");
        return std::get<JsonObject>(value)[key];
    }
    
    const JsonValue& at(const std::string& key) const {
        if (!isObject()) throw std::runtime_error("Not an object");
        return std::get<JsonObject>(value).at(key);
    }
    
    // Check if object has key
    bool hasKey(const std::string& key) const {
        if (!isObject()) return false;
        const auto& obj = std::get<JsonObject>(value);
        return obj.find(key) != obj.end();
    }
    
    // Get type name
    std::string typeName() const {
        // TODO: Return string representation of type
        if (isNull()) return "null";
        if (isBool()) return "boolean";
        if (isNumber()) return "number";
        if (isString()) return "string";
        if (isArray()) return "array";
        if (isObject()) return "object";
        return "unknown";
    }
    
    // Size (for arrays and objects)
    size_t size() const {
        if (isArray()) return std::get<JsonArray>(value).size();
        if (isObject()) return std::get<JsonObject>(value).size();
        return 0;
    }
};

// ============================================
// JSON Parser
// ============================================

class JsonParser {
private:
    std::string input;
    size_t pos = 0;
    
    char peek() const {
        // TODO: Return current character without advancing
        if (pos >= input.length()) return '\0';
        return input[pos];
    }
    
    char get() {
        // TODO: Return current character and advance
        if (pos >= input.length()) return '\0';
        return input[pos++];
    }
    
    void skipWhitespace() {
        // TODO: Skip spaces, tabs, newlines
        while (pos < input.length() && std::isspace(input[pos])) {
            ++pos;
        }
    }
    
    void expect(char c) {
        // TODO: Consume expected character or throw error
        skipWhitespace();
        if (get() != c) {
            throw std::runtime_error(std::string("Expected '") + c + "' at position " + std::to_string(pos));
        }
    }
    
    JsonValue parseValue() {
        // TODO: Parse any JSON value
        skipWhitespace();
        char c = peek();
        
        if (c == 'n') return parseNull();
        if (c == 't' || c == 'f') return parseBool();
        if (c == '"') return parseString();
        if (c == '[') return parseArray();
        if (c == '{') return parseObject();
        if (c == '-' || std::isdigit(c)) return parseNumber();
        
        throw std::runtime_error("Unexpected character at position " + std::to_string(pos));
    }
    
    JsonValue parseNull() {
        // TODO: Parse "null" literal
        // if (input.substr(pos, 4) == "null") {
        //     pos += 4;
        //     return JsonValue(nullptr);
        // }
        // throw std::runtime_error("Invalid null value");
        
        return nullptr; // Placeholder
    }
    
    JsonValue parseBool() {
        // TODO: Parse "true" or "false"
        // if (input.substr(pos, 4) == "true") {
        //     pos += 4;
        //     return JsonValue(true);
        // }
        // if (input.substr(pos, 5) == "false") {
        //     pos += 5;
        //     return JsonValue(false);
        // }
        // throw std::runtime_error("Invalid boolean value");
        
        return false; // Placeholder
    }
    
    JsonValue parseNumber() {
        // TODO: Parse number (integer or floating point)
        // Handle negative numbers, decimals, exponents
        
        size_t start = pos;
        
        // Optional minus
        if (peek() == '-') get();
        
        // Integer part
        while (std::isdigit(peek())) get();
        
        // Decimal part
        if (peek() == '.') {
            get();
            while (std::isdigit(peek())) get();
        }
        
        // Exponent part
        if (peek() == 'e' || peek() == 'E') {
            get();
            if (peek() == '+' || peek() == '-') get();
            while (std::isdigit(peek())) get();
        }
        
        std::string numStr = input.substr(start, pos - start);
        return JsonValue(std::stod(numStr));
    }
    
    JsonValue parseString() {
        // TODO: Parse quoted string with escape sequences
        expect('"');
        std::string result;
        
        while (peek() != '"' && peek() != '\0') {
            char c = get();
            if (c == '\\') {
                // Handle escape sequences
                char escaped = get();
                switch (escaped) {
                    case '"': result += '"'; break;
                    case '\\': result += '\\'; break;
                    case '/': result += '/'; break;
                    case 'b': result += '\b'; break;
                    case 'f': result += '\f'; break;
                    case 'n': result += '\n'; break;
                    case 'r': result += '\r'; break;
                    case 't': result += '\t'; break;
                    // TODO: Handle \uXXXX Unicode escapes
                    default:
                        throw std::runtime_error("Invalid escape sequence");
                }
            } else {
                result += c;
            }
        }
        
        expect('"');
        return JsonValue(result);
    }
    
    JsonValue parseArray() {
        // TODO: Parse array [value, value, ...]
        expect('[');
        JsonArray arr;
        
        skipWhitespace();
        if (peek() == ']') {
            get();
            return JsonValue(arr);
        }
        
        // Parse elements
        // while (true) {
        //     arr.push_back(parseValue());
        //     skipWhitespace();
        //     if (peek() == ']') {
        //         get();
        //         break;
        //     }
        //     expect(',');
        // }
        
        return JsonValue(arr);
    }
    
    JsonValue parseObject() {
        // TODO: Parse object {"key": value, ...}
        expect('{');
        JsonObject obj;
        
        skipWhitespace();
        if (peek() == '}') {
            get();
            return JsonValue(obj);
        }
        
        // Parse key-value pairs
        // while (true) {
        //     skipWhitespace();
        //     std::string key = parseString().asString();
        //     expect(':');
        //     obj[key] = parseValue();
        //     skipWhitespace();
        //     if (peek() == '}') {
        //         get();
        //         break;
        //     }
        //     expect(',');
        // }
        
        return JsonValue(obj);
    }
    
public:
    JsonValue parse(const std::string& json) {
        // TODO: Parse JSON string and return value
        input = json;
        pos = 0;
        
        JsonValue result = parseValue();
        skipWhitespace();
        
        if (pos != input.length()) {
            throw std::runtime_error("Unexpected content after JSON value");
        }
        
        return result;
    }
};

// ============================================
// JSON Serializer
// ============================================

class JsonSerializer {
private:
    int indentLevel = 0;
    int indentSize = 2;
    bool prettyPrint = false;
    
    std::string indent() const {
        return prettyPrint ? std::string(indentLevel * indentSize, ' ') : "";
    }
    
    std::string newline() const {
        return prettyPrint ? "\n" : "";
    }
    
    std::string escapeString(const std::string& s) const {
        // TODO: Escape special characters in string
        std::ostringstream oss;
        oss << '"';
        for (char c : s) {
            switch (c) {
                case '"': oss << "\\\""; break;
                case '\\': oss << "\\\\"; break;
                case '\b': oss << "\\b"; break;
                case '\f': oss << "\\f"; break;
                case '\n': oss << "\\n"; break;
                case '\r': oss << "\\r"; break;
                case '\t': oss << "\\t"; break;
                default:
                    if (static_cast<unsigned char>(c) < 0x20) {
                        oss << "\\u" << std::hex << std::setfill('0') 
                            << std::setw(4) << static_cast<int>(c);
                    } else {
                        oss << c;
                    }
            }
        }
        oss << '"';
        return oss.str();
    }
    
public:
    std::string serialize(const JsonValue& value, bool pretty = false) {
        // TODO: Convert JsonValue to string
        prettyPrint = pretty;
        indentLevel = 0;
        return serializeValue(value);
    }
    
    std::string serializeValue(const JsonValue& value) {
        // TODO: Serialize based on type
        if (value.isNull()) {
            return "null";
        }
        if (value.isBool()) {
            return value.asBool() ? "true" : "false";
        }
        if (value.isNumber()) {
            std::ostringstream oss;
            oss << value.asNumber();
            return oss.str();
        }
        if (value.isString()) {
            return escapeString(value.asString());
        }
        if (value.isArray()) {
            return serializeArray(value.asArray());
        }
        if (value.isObject()) {
            return serializeObject(value.asObject());
        }
        return "null";
    }
    
    std::string serializeArray(const JsonArray& arr) {
        // TODO: Serialize array
        if (arr.empty()) return "[]";
        
        std::ostringstream oss;
        oss << "[" << newline();
        ++indentLevel;
        
        for (size_t i = 0; i < arr.size(); ++i) {
            oss << indent() << serializeValue(arr[i]);
            if (i < arr.size() - 1) oss << ",";
            oss << newline();
        }
        
        --indentLevel;
        oss << indent() << "]";
        return oss.str();
    }
    
    std::string serializeObject(const JsonObject& obj) {
        // TODO: Serialize object
        if (obj.empty()) return "{}";
        
        std::ostringstream oss;
        oss << "{" << newline();
        ++indentLevel;
        
        size_t i = 0;
        for (const auto& [key, val] : obj) {
            oss << indent() << escapeString(key) << ": " << serializeValue(val);
            if (i < obj.size() - 1) oss << ",";
            oss << newline();
            ++i;
        }
        
        --indentLevel;
        oss << indent() << "}";
        return oss.str();
    }
};

// Convenience functions
inline JsonValue parseJson(const std::string& json) {
    JsonParser parser;
    return parser.parse(json);
}

inline std::string stringifyJson(const JsonValue& value, bool pretty = false) {
    JsonSerializer serializer;
    return serializer.serialize(value, pretty);
}

#endif // JSON_HPP
