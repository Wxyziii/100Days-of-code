/**
 * Day 95: JSON Parsing (Simple Implementation)
 * 
 * This program implements a simple JSON parser from scratch.
 * JSON (JavaScript Object Notation) is a lightweight data
 * interchange format that's easy for humans and machines.
 * 
 * JSON types: null, boolean, number, string, array, object
 */

#include <iostream>
#include <string>
#include "Json.hpp"

// ============================================
// Demo: JSON Value Creation
// ============================================
void demoJsonValues() {
    std::cout << "\n=== JSON Value Creation Demo ===\n\n";
    
    // Create different JSON value types
    JsonValue nullVal = nullptr;
    JsonValue boolVal = true;
    JsonValue numVal = 42.5;
    JsonValue strVal = "Hello, JSON!";
    
    // Create array
    JsonArray arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    JsonValue arrVal = arr;
    
    // Create object
    JsonObject obj;
    obj["name"] = "Alice";
    obj["age"] = 30;
    obj["active"] = true;
    JsonValue objVal = obj;
    
    // Display types
    std::cout << "Value types:\n";
    std::cout << "  null:    " << nullVal.typeName() << "\n";
    std::cout << "  true:    " << boolVal.typeName() << "\n";
    std::cout << "  42.5:    " << numVal.typeName() << "\n";
    std::cout << "  string:  " << strVal.typeName() << "\n";
    std::cout << "  [1,2,3]: " << arrVal.typeName() << " (size: " << arrVal.size() << ")\n";
    std::cout << "  object:  " << objVal.typeName() << " (size: " << objVal.size() << ")\n";
    
    // Access values
    std::cout << "\nAccessing values:\n";
    std::cout << "  bool value: " << (boolVal.asBool() ? "true" : "false") << "\n";
    std::cout << "  number value: " << numVal.asNumber() << "\n";
    std::cout << "  string value: " << strVal.asString() << "\n";
}

// ============================================
// Demo: JSON Parsing
// ============================================
void demoJsonParsing() {
    std::cout << "\n=== JSON Parsing Demo ===\n\n";
    
    // Simple values
    std::cout << "Parsing simple values:\n";
    
    // TODO: Parse and display simple JSON values
    // JsonParser parser;
    // 
    // auto null = parser.parse("null");
    // std::cout << "  null -> " << null.typeName() << "\n";
    // 
    // auto boolean = parser.parse("true");
    // std::cout << "  true -> " << boolean.typeName() << ": " << boolean.asBool() << "\n";
    // 
    // auto number = parser.parse("3.14159");
    // std::cout << "  3.14159 -> " << number.typeName() << ": " << number.asNumber() << "\n";
    // 
    // auto str = parser.parse("\"hello\"");
    // std::cout << "  \"hello\" -> " << str.typeName() << ": " << str.asString() << "\n";
    
    std::cout << "  TODO: Implement simple value parsing\n";
    
    // Complex JSON
    std::cout << "\nParsing complex JSON:\n";
    
    std::string jsonStr = R"({
        "name": "John Doe",
        "age": 30,
        "email": "john@example.com",
        "active": true,
        "scores": [95, 87, 92],
        "address": {
            "street": "123 Main St",
            "city": "Anytown"
        }
    })";
    
    std::cout << "Input JSON:\n" << jsonStr << "\n\n";
    
    // TODO: Parse and access nested values
    // auto data = parser.parse(jsonStr);
    // std::cout << "Parsed successfully!\n";
    // std::cout << "  name: " << data.at("name").asString() << "\n";
    // std::cout << "  age: " << data.at("age").asNumber() << "\n";
    // std::cout << "  first score: " << data.at("scores")[0].asNumber() << "\n";
    // std::cout << "  city: " << data.at("address").at("city").asString() << "\n";
    
    std::cout << "TODO: Implement complex JSON parsing\n";
}

// ============================================
// Demo: JSON Serialization
// ============================================
void demoJsonSerialization() {
    std::cout << "\n=== JSON Serialization Demo ===\n\n";
    
    // Create a complex JSON structure
    JsonObject person;
    person["name"] = "Jane Smith";
    person["age"] = 28;
    person["developer"] = true;
    
    JsonArray skills;
    skills.push_back("C++");
    skills.push_back("Python");
    skills.push_back("JavaScript");
    person["skills"] = skills;
    
    JsonObject contact;
    contact["email"] = "jane@example.com";
    contact["phone"] = "555-1234";
    person["contact"] = contact;
    
    JsonValue data = person;
    
    // Serialize to string
    JsonSerializer serializer;
    
    std::cout << "Compact format:\n";
    std::cout << serializer.serialize(data, false) << "\n\n";
    
    std::cout << "Pretty format:\n";
    std::cout << serializer.serialize(data, true) << "\n";
}

// ============================================
// Demo: Error Handling
// ============================================
void demoErrorHandling() {
    std::cout << "\n=== Error Handling Demo ===\n\n";
    
    JsonParser parser;
    
    // Test invalid JSON strings
    std::vector<std::string> invalidJson = {
        "{missing: quotes}",
        "[1, 2, 3,]",           // Trailing comma
        "{'single': 'quotes'}", // Single quotes
        "{\"unclosed\": ",      // Unclosed
        "undefined",            // Invalid literal
    };
    
    for (const auto& json : invalidJson) {
        std::cout << "Parsing: " << json << "\n";
        try {
            parser.parse(json);
            std::cout << "  Result: Parsed (unexpected!)\n";
        } catch (const std::exception& e) {
            std::cout << "  Error: " << e.what() << "\n";
        }
    }
    
    // Test type access errors
    std::cout << "\nType access errors:\n";
    JsonValue num = 42;
    try {
        num.asString();  // Wrong type
    } catch (const std::exception& e) {
        std::cout << "  Accessing number as string: " << e.what() << "\n";
    }
    
    JsonValue str = "hello";
    try {
        str[0];  // Array access on string
    } catch (const std::exception& e) {
        std::cout << "  Array access on string: " << e.what() << "\n";
    }
}

// ============================================
// Demo: Building JSON Programmatically
// ============================================
void demoBuildingJson() {
    std::cout << "\n=== Building JSON Demo ===\n\n";
    
    std::cout << "Building a configuration object:\n\n";
    
    // TODO: Build a complex JSON structure
    JsonObject config;
    config["app_name"] = "MyApp";
    config["version"] = "1.0.0";
    config["debug"] = false;
    
    JsonObject database;
    database["host"] = "localhost";
    database["port"] = 5432;
    database["name"] = "mydb";
    config["database"] = database;
    
    JsonArray plugins;
    plugins.push_back("auth");
    plugins.push_back("logging");
    plugins.push_back("cache");
    config["plugins"] = plugins;
    
    JsonValue configValue = config;
    
    // Serialize and display
    std::cout << stringifyJson(configValue, true) << "\n";
}

// ============================================
// Demo: JSON Path Query (Bonus)
// ============================================
void demoJsonPath() {
    std::cout << "\n=== JSON Path Query Demo (Bonus) ===\n\n";
    
    std::cout << "JSON Path syntax examples:\n";
    std::cout << "  $.store.book[0].title  - Get first book's title\n";
    std::cout << "  $.users[*].name        - Get all user names\n";
    std::cout << "  $..price               - Get all prices recursively\n\n";
    
    std::cout << "TODO: Implement JSON path query parser\n";
    
    // Example implementation outline:
    // JsonValue query(const JsonValue& root, const std::string& path) {
    //     // Parse path into segments
    //     // Navigate through JSON tree
    //     // Return matching value(s)
    // }
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 95: JSON Parsing\n";
    std::cout << "========================================\n";
    
    try {
        demoJsonValues();
        demoJsonSerialization();
        demoJsonParsing();
        demoErrorHandling();
        demoBuildingJson();
        demoJsonPath();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "   JSON Parser Components:\n";
    std::cout << "   - JsonValue: Type-safe value storage\n";
    std::cout << "   - JsonParser: Recursive descent parser\n";
    std::cout << "   - JsonSerializer: Value to string\n";
    std::cout << "========================================\n";
    
    return 0;
}
