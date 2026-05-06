/**
 * Day 35: File I/O - Writing Files (ofstream)
 * 
 * This program demonstrates how to write data to text files
 * using various methods and modes in C++.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>

// Structure for Task 4
struct Product {
    std::string name;
    double price;
    int quantity;
    
    Product(const std::string& n, double p, int q) 
        : name(n), price(p), quantity(q) {}
};

// ============================================================================
// TASK 1: Create File and Write Basic Text
// ============================================================================
// TODO: Create a function writeBasicFile that:
// - Takes a filename and message as parameters
// - Creates/overwrites the file
// - Writes the message to the file
// - Returns true if successful, false otherwise

bool writeBasicFile(const std::string& filename, const std::string& message) {
    std::cout << "--- Writing Basic File ---\n";
    
    // TODO: Create ofstream object and open file
    // std::ofstream file(filename);
    
    // TODO: Check if file opened successfully
    // if (!file.is_open()) {
    //     std::cerr << "Error: Could not create file '" << filename << "'\n";
    //     return false;
    // }
    
    // TODO: Write message to file
    // file << message;
    
    // TODO: Check for write errors
    // if (!file.good()) {
    //     std::cerr << "Error: Write operation failed\n";
    //     return false;
    // }
    
    // TODO: Close file (optional - destructor does this)
    // file.close();
    
    // TODO: Print success message and return true
    // std::cout << "Successfully wrote to " << filename << "\n";
    // return true;
    
    std::cout << "[Implement basic file writing]\n";
    return false;
}

// ============================================================================
// TASK 2: Append Data to Existing File
// ============================================================================
// TODO: Create a function appendToFile that:
// - Takes a filename and message as parameters
// - Opens file in APPEND mode (ios::app)
// - Adds the message to the end of the file
// - Returns true if successful

bool appendToFile(const std::string& filename, const std::string& message) {
    std::cout << "--- Appending to File ---\n";
    
    // TODO: Open file in append mode
    // std::ofstream file(filename, std::ios::app);
    
    // TODO: Check if file opened
    // if (!file) {
    //     std::cerr << "Error: Could not open file for appending\n";
    //     return false;
    // }
    
    // TODO: Write message
    // file << message;
    
    // TODO: Return success status
    // return file.good();
    
    std::cout << "[Implement file appending]\n";
    return false;
}

// ============================================================================
// TASK 3: Write Formatted Data to File
// ============================================================================
// TODO: Create a function writeFormattedReport that:
// - Takes a filename as parameter
// - Writes a formatted table of data
// - Uses setw, setprecision, left/right alignment
// - Creates a professional-looking report

bool writeFormattedReport(const std::string& filename) {
    std::cout << "--- Writing Formatted Report ---\n";
    
    // TODO: Create ofstream
    // std::ofstream file(filename);
    // if (!file) return false;
    
    // TODO: Write header
    // file << "==================================\n";
    // file << "        SALES REPORT 2024        \n";
    // file << "==================================\n\n";
    
    // TODO: Write table header with formatting
    // file << std::left << std::setw(15) << "Product"
    //      << std::right << std::setw(10) << "Price"
    //      << std::setw(10) << "Qty"
    //      << std::setw(12) << "Total" << "\n";
    // file << std::string(47, '-') << "\n";
    
    // TODO: Write sample data rows
    // file << std::fixed << std::setprecision(2);
    // file << std::left << std::setw(15) << "Widget A"
    //      << std::right << std::setw(10) << 19.99
    //      << std::setw(10) << 50
    //      << std::setw(12) << 19.99 * 50 << "\n";
    
    // TODO: Write more rows and a total
    
    std::cout << "[Implement formatted report writing]\n";
    return false;
}

// ============================================================================
// TASK 4: Write Collection of Objects to File
// ============================================================================
// TODO: Create a function writeProducts that:
// - Takes a filename and vector of Product objects
// - Writes each product to the file (CSV format)
// - Includes a header row

bool writeProducts(const std::string& filename, const std::vector<Product>& products) {
    std::cout << "--- Writing Products to CSV ---\n";
    
    // TODO: Open file
    // std::ofstream file(filename);
    // if (!file) {
    //     std::cerr << "Could not create products file\n";
    //     return false;
    // }
    
    // TODO: Write CSV header
    // file << "name,price,quantity,total_value\n";
    
    // TODO: Write each product
    // for (const auto& product : products) {
    //     file << product.name << ","
    //          << std::fixed << std::setprecision(2) << product.price << ","
    //          << product.quantity << ","
    //          << product.price * product.quantity << "\n";
    // }
    
    // TODO: Return success
    // std::cout << "Wrote " << products.size() << " products to " << filename << "\n";
    // return true;
    
    std::cout << "[Implement product CSV writing]\n";
    return false;
}

// ============================================================================
// TASK 5: Create Simple Logging Function
// ============================================================================
// TODO: Create a Logger class or function that:
// - Writes timestamped log entries to a file
// - Opens file in append mode
// - Supports different log levels (INFO, WARNING, ERROR)

enum class LogLevel { INFO, WARNING, ERROR };

std::string getCurrentTimestamp() {
    time_t now = time(nullptr);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buffer);
}

std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

bool logMessage(const std::string& filename, LogLevel level, const std::string& message) {
    // TODO: Open file in append mode
    // std::ofstream file(filename, std::ios::app);
    // if (!file) return false;
    
    // TODO: Write formatted log entry
    // file << "[" << getCurrentTimestamp() << "] "
    //      << "[" << std::setw(7) << logLevelToString(level) << "] "
    //      << message << "\n";
    
    // TODO: Flush to ensure log is written immediately
    // file.flush();
    
    // TODO: Return success
    // return file.good();
    
    std::cout << "[Implement log message writing]\n";
    return false;
}

// ============================================================================
// Helper: Display file contents
// ============================================================================
void displayFileContents(const std::string& filename) {
    std::ifstream file(filename);
    if (file) {
        std::cout << "\n--- Contents of " << filename << " ---\n";
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << "\n";
        }
        std::cout << "--- End of file ---\n\n";
    } else {
        std::cout << "Could not read " << filename << "\n";
    }
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 35: File I/O - Writing Files ===\n\n";
    
    // Test Task 1: Write basic file
    std::cout << "--- Task 1: Basic File Writing ---\n";
    bool success = writeBasicFile("output.txt", "Hello, World!\nThis is my first file.\n");
    std::cout << "Write successful: " << (success ? "Yes" : "No") << "\n";
    displayFileContents("output.txt");
    
    // Test Task 2: Append to file
    std::cout << "--- Task 2: Appending to File ---\n";
    appendToFile("output.txt", "This line was appended.\n");
    appendToFile("output.txt", "And so was this one!\n");
    displayFileContents("output.txt");
    
    // Demonstrate overwrite vs append
    std::cout << "--- Overwrite vs Append Demo ---\n";
    writeBasicFile("overwrite_test.txt", "Line 1\n");
    writeBasicFile("overwrite_test.txt", "Line 2\n");  // Overwrites!
    displayFileContents("overwrite_test.txt");
    std::cout << "(Notice: Only 'Line 2' remains - file was overwritten)\n\n";
    
    // Test Task 3: Formatted report
    std::cout << "--- Task 3: Formatted Report ---\n";
    writeFormattedReport("report.txt");
    displayFileContents("report.txt");
    
    // Test Task 4: Write products
    std::cout << "--- Task 4: Products CSV ---\n";
    std::vector<Product> products = {
        {"Widget A", 19.99, 50},
        {"Gadget B", 29.99, 30},
        {"Thing C", 9.99, 100},
        {"Device D", 49.99, 20}
    };
    writeProducts("products.csv", products);
    displayFileContents("products.csv");
    
    // Test Task 5: Logging
    std::cout << "--- Task 5: Logging ---\n";
    logMessage("app.log", LogLevel::INFO, "Application started");
    logMessage("app.log", LogLevel::INFO, "User logged in: admin");
    logMessage("app.log", LogLevel::WARNING, "Disk space low");
    logMessage("app.log", LogLevel::ERROR, "Database connection failed");
    logMessage("app.log", LogLevel::INFO, "Application shutdown");
    displayFileContents("app.log");
    
    // Demonstrate error handling
    std::cout << "--- Error Handling Demo ---\n";
    // Try to write to an invalid path
    std::ofstream badFile("/invalid/path/file.txt");
    if (!badFile) {
        std::cout << "Expected: Failed to open invalid path\n";
    }
    
    std::cout << "\n=== Key Points ===\n";
    std::cout << "1. ofstream creates/overwrites by default\n";
    std::cout << "2. Use ios::app to append instead\n";
    std::cout << "3. Check file.good() for write errors\n";
    std::cout << "4. Use manipulators for formatting\n";
    std::cout << "5. flush() ensures data is written\n";
    
    return 0;
}
