#ifndef ARG_PARSER_HPP
#define ARG_PARSER_HPP

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <variant>
#include <functional>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

// ============================================
// Argument Types
// ============================================

using ArgValue = std::variant<std::string, int, double, bool>;

struct Argument {
    std::string name;            // Long name (without --)
    char shortName = '\0';       // Short name (single char, without -)
    std::string description;
    bool required = false;
    bool isFlag = false;         // Boolean flag (no value)
    bool isPositional = false;   // Positional argument
    ArgValue defaultValue;
    std::optional<ArgValue> value;
    
    Argument() = default;
    
    // Helper to get value as specific type
    std::string asString() const {
        if (value.has_value()) {
            if (std::holds_alternative<std::string>(*value)) {
                return std::get<std::string>(*value);
            }
        }
        if (std::holds_alternative<std::string>(defaultValue)) {
            return std::get<std::string>(defaultValue);
        }
        return "";
    }
    
    int asInt() const {
        if (value.has_value()) {
            if (std::holds_alternative<int>(*value)) {
                return std::get<int>(*value);
            }
            if (std::holds_alternative<std::string>(*value)) {
                return std::stoi(std::get<std::string>(*value));
            }
        }
        if (std::holds_alternative<int>(defaultValue)) {
            return std::get<int>(defaultValue);
        }
        return 0;
    }
    
    bool asBool() const {
        if (value.has_value()) {
            if (std::holds_alternative<bool>(*value)) {
                return std::get<bool>(*value);
            }
        }
        if (std::holds_alternative<bool>(defaultValue)) {
            return std::get<bool>(defaultValue);
        }
        return false;
    }
    
    bool hasValue() const {
        return value.has_value();
    }
};

// ============================================
// Argument Parser Class
// ============================================

class ArgParser {
private:
    std::string programName;
    std::string description;
    std::vector<Argument> arguments;
    std::vector<std::string> positionalArgs;
    std::map<std::string, size_t> longNameIndex;
    std::map<char, size_t> shortNameIndex;
    std::vector<std::string> errors;
    
public:
    ArgParser(const std::string& name, const std::string& desc = "")
        : programName(name), description(desc) {}
    
    // Fluent API for adding arguments
    ArgParser& addPositional(const std::string& name, 
                             const std::string& desc,
                             bool required = true) {
        // TODO: Add positional argument
        Argument arg;
        arg.name = name;
        arg.description = desc;
        arg.required = required;
        arg.isPositional = true;
        arg.defaultValue = std::string("");
        
        arguments.push_back(arg);
        return *this;
    }
    
    ArgParser& addFlag(const std::string& longName,
                       char shortName,
                       const std::string& desc) {
        // TODO: Add boolean flag
        Argument arg;
        arg.name = longName;
        arg.shortName = shortName;
        arg.description = desc;
        arg.isFlag = true;
        arg.defaultValue = false;
        
        size_t index = arguments.size();
        arguments.push_back(arg);
        longNameIndex[longName] = index;
        if (shortName != '\0') {
            shortNameIndex[shortName] = index;
        }
        return *this;
    }
    
    ArgParser& addOption(const std::string& longName,
                         char shortName,
                         const std::string& desc,
                         const std::string& defaultVal = "") {
        // TODO: Add option with value
        Argument arg;
        arg.name = longName;
        arg.shortName = shortName;
        arg.description = desc;
        arg.defaultValue = defaultVal;
        
        size_t index = arguments.size();
        arguments.push_back(arg);
        longNameIndex[longName] = index;
        if (shortName != '\0') {
            shortNameIndex[shortName] = index;
        }
        return *this;
    }
    
    ArgParser& addIntOption(const std::string& longName,
                            char shortName,
                            const std::string& desc,
                            int defaultVal = 0) {
        // TODO: Add integer option
        Argument arg;
        arg.name = longName;
        arg.shortName = shortName;
        arg.description = desc;
        arg.defaultValue = defaultVal;
        
        size_t index = arguments.size();
        arguments.push_back(arg);
        longNameIndex[longName] = index;
        if (shortName != '\0') {
            shortNameIndex[shortName] = index;
        }
        return *this;
    }
    
    bool parse(int argc, char* argv[]) {
        // TODO: Parse command line arguments
        // 1. Process each argument
        // 2. Handle --, -short, --long, --long=value formats
        // 3. Collect positional arguments
        // 4. Validate required arguments
        
        errors.clear();
        positionalArgs.clear();
        
        bool endOfOptions = false;
        size_t positionalIndex = 0;
        
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            
            // End of options marker
            if (arg == "--") {
                endOfOptions = true;
                continue;
            }
            
            if (!endOfOptions && arg.length() > 1 && arg[0] == '-') {
                // Option argument
                if (arg[1] == '-') {
                    // Long option: --name or --name=value
                    // TODO: Parse long option
                    std::string longArg = arg.substr(2);
                    std::string value;
                    
                    auto eqPos = longArg.find('=');
                    if (eqPos != std::string::npos) {
                        value = longArg.substr(eqPos + 1);
                        longArg = longArg.substr(0, eqPos);
                    }
                    
                    // Find argument definition
                    // auto it = longNameIndex.find(longArg);
                    // if (it == longNameIndex.end()) {
                    //     errors.push_back("Unknown option: --" + longArg);
                    //     continue;
                    // }
                    // 
                    // Argument& argDef = arguments[it->second];
                    // if (argDef.isFlag) {
                    //     argDef.value = true;
                    // } else if (!value.empty()) {
                    //     argDef.value = value;
                    // } else if (i + 1 < argc) {
                    //     argDef.value = std::string(argv[++i]);
                    // }
                    
                } else {
                    // Short option: -v or -n value
                    // TODO: Parse short option
                    char shortOpt = arg[1];
                    
                    // auto it = shortNameIndex.find(shortOpt);
                    // if (it == shortNameIndex.end()) {
                    //     errors.push_back("Unknown option: -" + std::string(1, shortOpt));
                    //     continue;
                    // }
                    // 
                    // Argument& argDef = arguments[it->second];
                    // if (argDef.isFlag) {
                    //     argDef.value = true;
                    // } else if (arg.length() > 2) {
                    //     argDef.value = arg.substr(2);
                    // } else if (i + 1 < argc) {
                    //     argDef.value = std::string(argv[++i]);
                    // }
                    (void)shortOpt;
                }
            } else {
                // Positional argument
                positionalArgs.push_back(arg);
                
                // Assign to positional argument definitions
                for (auto& argDef : arguments) {
                    if (argDef.isPositional && !argDef.hasValue()) {
                        argDef.value = arg;
                        break;
                    }
                }
                ++positionalIndex;
            }
        }
        
        // Validate required arguments
        // for (const auto& arg : arguments) {
        //     if (arg.required && !arg.hasValue()) {
        //         errors.push_back("Missing required argument: " + arg.name);
        //     }
        // }
        
        return errors.empty();
    }
    
    // Access parsed values
    bool getFlag(const std::string& name) const {
        // TODO: Get flag value by name
        auto it = longNameIndex.find(name);
        if (it != longNameIndex.end()) {
            return arguments[it->second].asBool();
        }
        return false;
    }
    
    std::string getString(const std::string& name) const {
        // TODO: Get string value by name
        auto it = longNameIndex.find(name);
        if (it != longNameIndex.end()) {
            return arguments[it->second].asString();
        }
        return "";
    }
    
    int getInt(const std::string& name) const {
        // TODO: Get int value by name
        auto it = longNameIndex.find(name);
        if (it != longNameIndex.end()) {
            return arguments[it->second].asInt();
        }
        return 0;
    }
    
    const std::vector<std::string>& getPositionalArgs() const {
        return positionalArgs;
    }
    
    std::string getPositional(size_t index) const {
        if (index < positionalArgs.size()) {
            return positionalArgs[index];
        }
        return "";
    }
    
    bool hasErrors() const { return !errors.empty(); }
    const std::vector<std::string>& getErrors() const { return errors; }
    
    // Generate help text
    std::string getHelp() const {
        // TODO: Generate formatted help text
        std::ostringstream oss;
        
        // Usage line
        oss << "Usage: " << programName << " [OPTIONS]";
        for (const auto& arg : arguments) {
            if (arg.isPositional) {
                if (arg.required) {
                    oss << " <" << arg.name << ">";
                } else {
                    oss << " [" << arg.name << "]";
                }
            }
        }
        oss << "\n\n";
        
        // Description
        if (!description.empty()) {
            oss << description << "\n\n";
        }
        
        // Positional arguments
        bool hasPositional = false;
        for (const auto& arg : arguments) {
            if (arg.isPositional) {
                if (!hasPositional) {
                    oss << "Arguments:\n";
                    hasPositional = true;
                }
                oss << "  " << std::left << std::setw(20) << arg.name 
                    << arg.description << "\n";
            }
        }
        if (hasPositional) oss << "\n";
        
        // Options
        oss << "Options:\n";
        for (const auto& arg : arguments) {
            if (!arg.isPositional) {
                std::string optStr;
                if (arg.shortName != '\0') {
                    optStr = "-" + std::string(1, arg.shortName) + ", ";
                } else {
                    optStr = "    ";
                }
                optStr += "--" + arg.name;
                if (!arg.isFlag) {
                    optStr += " VALUE";
                }
                oss << "  " << std::left << std::setw(24) << optStr 
                    << arg.description << "\n";
            }
        }
        
        return oss.str();
    }
    
    void printHelp() const {
        std::cout << getHelp();
    }
    
    void printErrors() const {
        for (const auto& err : errors) {
            std::cerr << "Error: " << err << "\n";
        }
    }
};

#endif // ARG_PARSER_HPP
