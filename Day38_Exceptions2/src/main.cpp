/**
 * Day 38: Custom Exception Classes
 * 
 * This program demonstrates creating custom exception classes,
 * exception hierarchies, and advanced error handling techniques.
 */

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <sstream>

// ============================================================================
// TASK 1: Create Custom ValidationException Class
// ============================================================================
// TODO: Create a ValidationException class that:
// - Inherits from std::exception
// - Stores: field name, invalid value, and error message
// - Overrides what() to return a detailed error message
// - Provides getters for field name and value

class ValidationException : public std::exception {
private:
    std::string fieldName;
    std::string value;
    std::string message;
    mutable std::string fullMessage;  // For what() - mutable because what() is const
    
public:
    // TODO: Implement constructor
    // ValidationException(const std::string& field, const std::string& val, 
    //                    const std::string& msg)
    //     : fieldName(field), value(val), message(msg) {
    //     fullMessage = "Validation error in '" + fieldName + "': " + message +
    //                   " (value: '" + value + "')";
    // }
    
    // TODO: Override what() method
    // const char* what() const noexcept override {
    //     return fullMessage.c_str();
    // }
    
    // TODO: Add getters
    // const std::string& getFieldName() const { return fieldName; }
    // const std::string& getValue() const { return value; }
    // const std::string& getMessage() const { return message; }
    
    ValidationException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// ============================================================================
// TASK 2: Build Exception Hierarchy for File System
// ============================================================================
// TODO: Create base FileException class
// - Stores filename and error message
// - Provides what() override

class FileException : public std::exception {
protected:
    std::string filename;
    std::string message;
    mutable std::string fullMessage;
    
public:
    // TODO: Implement constructor and what()
    // FileException(const std::string& file, const std::string& msg)
    //     : filename(file), message(msg) {
    //     fullMessage = "File error [" + filename + "]: " + message;
    // }
    // 
    // const char* what() const noexcept override {
    //     return fullMessage.c_str();
    // }
    // 
    // const std::string& getFilename() const { return filename; }
    
    FileException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// TODO: Create FileNotFoundException that inherits from FileException
class FileNotFoundException : public FileException {
public:
    // FileNotFoundException(const std::string& file)
    //     : FileException(file, "File not found") {}
    
    FileNotFoundException(const std::string& file) : FileException("File not found: " + file) {}
};

// TODO: Create FileReadException that inherits from FileException
class FileReadException : public FileException {
public:
    // TODO: Store position where read failed
    // size_t position;
    // 
    // FileReadException(const std::string& file, size_t pos)
    //     : FileException(file, "Read error at position " + std::to_string(pos)),
    //       position(pos) {}
    
    FileReadException(const std::string& file) : FileException("Read error: " + file) {}
};

// TODO: Create FileWriteException that inherits from FileException
class FileWriteException : public FileException {
public:
    // TODO: Store bytes written before failure
    // size_t bytesWritten;
    // 
    // FileWriteException(const std::string& file, size_t written)
    //     : FileException(file, "Write error after " + std::to_string(written) + " bytes"),
    //       bytesWritten(written) {}
    
    FileWriteException(const std::string& file) : FileException("Write error: " + file) {}
};

// TODO: Create PermissionException that inherits from FileException
class PermissionException : public FileException {
public:
    // TODO: Store the operation that was denied
    // std::string operation;
    // 
    // PermissionException(const std::string& file, const std::string& op)
    //     : FileException(file, "Permission denied for " + op), operation(op) {}
    
    PermissionException(const std::string& file) : FileException("Permission denied: " + file) {}
};

// ============================================================================
// TASK 3: Exception with Error Code and Context
// ============================================================================
// TODO: Create a SystemException class that stores:
// - Error code (int)
// - Error message
// - Source file and line number
// - Timestamp

class SystemException : public std::exception {
private:
    int errorCode;
    std::string errorMessage;
    std::string sourceFile;
    int sourceLine;
    mutable std::string fullMessage;
    
public:
    // TODO: Implement constructor
    // SystemException(int code, const std::string& msg,
    //                const std::string& file = "", int line = 0)
    //     : errorCode(code), errorMessage(msg),
    //       sourceFile(file), sourceLine(line) {
    //     std::ostringstream oss;
    //     oss << "System error " << errorCode << ": " << errorMessage;
    //     if (!sourceFile.empty()) {
    //         oss << " (at " << sourceFile << ":" << sourceLine << ")";
    //     }
    //     fullMessage = oss.str();
    // }
    
    // TODO: Override what()
    // const char* what() const noexcept override {
    //     return fullMessage.c_str();
    // }
    
    // TODO: Add getters
    // int getErrorCode() const { return errorCode; }
    // const std::string& getSourceFile() const { return sourceFile; }
    // int getSourceLine() const { return sourceLine; }
    
    SystemException(int code, const std::string& msg) 
        : errorCode(code), errorMessage(msg) {
        fullMessage = "Error " + std::to_string(code) + ": " + msg;
    }
    const char* what() const noexcept override { return fullMessage.c_str(); }
    int getErrorCode() const { return errorCode; }
};

// Macro to automatically capture file and line
#define THROW_SYSTEM_ERROR(code, msg) \
    throw SystemException(code, msg, __FILE__, __LINE__)

// ============================================================================
// TASK 4: Exception that Stores Multiple Errors
// ============================================================================
// TODO: Create a MultiValidationException class that:
// - Stores multiple validation errors
// - Can add errors one at a time
// - Reports all errors in what()
// - Has a method to check if any errors exist

class MultiValidationException : public std::exception {
private:
    std::vector<std::string> errors;
    mutable std::string fullMessage;
    
public:
    // TODO: Add method to add an error
    // void addError(const std::string& field, const std::string& error) {
    //     errors.push_back(field + ": " + error);
    // }
    
    // TODO: Check if there are any errors
    // bool hasErrors() const { return !errors.empty(); }
    // size_t errorCount() const { return errors.size(); }
    
    // TODO: Override what() to show all errors
    // const char* what() const noexcept override {
    //     if (errors.empty()) {
    //         fullMessage = "No validation errors";
    //     } else {
    //         std::ostringstream oss;
    //         oss << errors.size() << " validation error(s):\n";
    //         for (size_t i = 0; i < errors.size(); i++) {
    //             oss << "  " << (i + 1) << ". " << errors[i] << "\n";
    //         }
    //         fullMessage = oss.str();
    //     }
    //     return fullMessage.c_str();
    // }
    
    // TODO: Throw only if there are errors
    // void throwIfErrors() const {
    //     if (hasErrors()) {
    //         throw *this;
    //     }
    // }
    
    void addError(const std::string& error) { errors.push_back(error); }
    bool hasErrors() const { return !errors.empty(); }
    const char* what() const noexcept override { 
        fullMessage = "Multiple errors: " + std::to_string(errors.size());
        return fullMessage.c_str(); 
    }
};

// ============================================================================
// TASK 5: Nested Exceptions (Exception Chaining)
// ============================================================================
// TODO: Create a DataProcessingException that wraps another exception
// Uses std::nested_exception for chaining

class DataProcessingException : public std::exception {
private:
    std::string message;
    std::exception_ptr nested;
    mutable std::string fullMessage;
    
public:
    // TODO: Implement constructor that captures nested exception
    // DataProcessingException(const std::string& msg)
    //     : message(msg), nested(std::current_exception()) {}
    // 
    // const char* what() const noexcept override {
    //     return message.c_str();
    // }
    // 
    // bool hasNested() const { return nested != nullptr; }
    // 
    // void rethrowNested() const {
    //     if (nested) {
    //         std::rethrow_exception(nested);
    //     }
    // }
    
    DataProcessingException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// Helper function to print nested exceptions
void printException(const std::exception& e, int level = 0) {
    std::string indent(level * 2, ' ');
    std::cerr << indent << "Exception: " << e.what() << "\n";
    
    try {
        std::rethrow_if_nested(e);
    } catch (const std::exception& nested) {
        printException(nested, level + 1);
    } catch (...) {
        std::cerr << indent << "  Unknown nested exception\n";
    }
}

// ============================================================================
// Demonstration Functions
// ============================================================================
void demonstrateValidation() {
    std::cout << "\n--- Task 1: ValidationException Demo ---\n";
    
    // TODO: Test ValidationException
    // try {
    //     std::string email = "invalid-email";
    //     if (email.find('@') == std::string::npos) {
    //         throw ValidationException("email", email, "must contain @");
    //     }
    // } catch (const ValidationException& e) {
    //     std::cerr << e.what() << "\n";
    //     std::cerr << "  Field: " << e.getFieldName() << "\n";
    //     std::cerr << "  Value: " << e.getValue() << "\n";
    // }
    
    std::cout << "[Implement validation exception demonstration]\n";
}

void demonstrateFileHierarchy() {
    std::cout << "\n--- Task 2: File Exception Hierarchy Demo ---\n";
    
    // TODO: Test different file exceptions
    // auto processFile = [](const std::string& filename) {
    //     // Simulate different errors
    //     if (filename == "missing.txt") {
    //         throw FileNotFoundException(filename);
    //     } else if (filename == "readonly.txt") {
    //         throw PermissionException(filename, "write");
    //     } else if (filename == "corrupt.txt") {
    //         throw FileReadException(filename, 1024);
    //     }
    // };
    // 
    // std::vector<std::string> files = {"missing.txt", "readonly.txt", "corrupt.txt"};
    // for (const auto& file : files) {
    //     try {
    //         processFile(file);
    //     } catch (const FileNotFoundException& e) {
    //         std::cerr << "Not found: " << e.what() << "\n";
    //     } catch (const PermissionException& e) {
    //         std::cerr << "Permission: " << e.what() << "\n";
    //     } catch (const FileException& e) {
    //         std::cerr << "File error: " << e.what() << "\n";
    //     }
    // }
    
    std::cout << "[Implement file hierarchy demonstration]\n";
}

void demonstrateErrorCodes() {
    std::cout << "\n--- Task 3: Error Code Demo ---\n";
    
    // TODO: Test SystemException with error codes
    // try {
    //     // Using macro
    //     THROW_SYSTEM_ERROR(404, "Resource not found");
    // } catch (const SystemException& e) {
    //     std::cerr << e.what() << "\n";
    //     std::cerr << "Error code: " << e.getErrorCode() << "\n";
    // }
    
    std::cout << "[Implement error code demonstration]\n";
}

void demonstrateMultipleErrors() {
    std::cout << "\n--- Task 4: Multiple Errors Demo ---\n";
    
    // TODO: Test MultiValidationException
    // MultiValidationException validator;
    // 
    // std::string username = "";
    // std::string email = "bad";
    // int age = -5;
    // 
    // if (username.empty()) validator.addError("username", "cannot be empty");
    // if (email.find('@') == std::string::npos) validator.addError("email", "invalid format");
    // if (age < 0) validator.addError("age", "cannot be negative");
    // 
    // try {
    //     validator.throwIfErrors();
    //     std::cout << "Validation passed!\n";
    // } catch (const MultiValidationException& e) {
    //     std::cerr << e.what();
    // }
    
    std::cout << "[Implement multiple errors demonstration]\n";
}

void demonstrateNestedExceptions() {
    std::cout << "\n--- Task 5: Nested Exceptions Demo ---\n";
    
    // TODO: Test nested/chained exceptions
    // auto lowLevelFunction = []() {
    //     throw std::runtime_error("Disk read error");
    // };
    // 
    // auto midLevelFunction = [&]() {
    //     try {
    //         lowLevelFunction();
    //     } catch (...) {
    //         std::throw_with_nested(
    //             std::runtime_error("Failed to load configuration"));
    //     }
    // };
    // 
    // auto highLevelFunction = [&]() {
    //     try {
    //         midLevelFunction();
    //     } catch (...) {
    //         std::throw_with_nested(
    //             std::runtime_error("Application initialization failed"));
    //     }
    // };
    // 
    // try {
    //     highLevelFunction();
    // } catch (const std::exception& e) {
    //     std::cerr << "Exception chain:\n";
    //     printException(e);
    // }
    
    std::cout << "[Implement nested exceptions demonstration]\n";
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 38: Custom Exception Classes ===\n";
    
    // Task 1: Validation exceptions
    demonstrateValidation();
    
    // Task 2: File exception hierarchy
    demonstrateFileHierarchy();
    
    // Task 3: Error codes
    demonstrateErrorCodes();
    
    // Task 4: Multiple errors
    demonstrateMultipleErrors();
    
    // Task 5: Nested exceptions
    demonstrateNestedExceptions();
    
    // Show inheritance benefit - catch by base class
    std::cout << "\n--- Catching by Base Class ---\n";
    try {
        throw FileNotFoundException("test.txt");
    } catch (const std::exception& e) {
        std::cout << "Caught via std::exception: " << e.what() << "\n";
    }
    
    std::cout << "\n=== Key Points ===\n";
    std::cout << "1. Inherit from std::exception\n";
    std::cout << "2. Override what() with noexcept\n";
    std::cout << "3. Store relevant error context\n";
    std::cout << "4. Design hierarchies thoughtfully\n";
    std::cout << "5. Use nested exceptions for chains\n";
    
    return 0;
}
