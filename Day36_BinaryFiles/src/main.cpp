/**
 * Day 36: Binary File I/O
 * 
 * This program demonstrates reading and writing binary data,
 * including primitive types, structures, and random file access.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>

// ============================================================================
// Fixed-size record for binary storage (Task 2-4)
// ============================================================================
#pragma pack(push, 1)  // Disable padding for consistent binary format
struct Employee {
    int id;
    char name[50];
    double salary;
    bool active;
    
    Employee() : id(0), salary(0.0), active(false) {
        std::memset(name, 0, sizeof(name));
    }
    
    Employee(int i, const std::string& n, double s, bool a = true)
        : id(i), salary(s), active(a) {
        std::memset(name, 0, sizeof(name));
        std::strncpy(name, n.c_str(), sizeof(name) - 1);
    }
    
    void display() const {
        std::cout << "ID: " << id 
                  << ", Name: " << name 
                  << ", Salary: $" << salary
                  << ", Active: " << (active ? "Yes" : "No") << "\n";
    }
};
#pragma pack(pop)

// ============================================================================
// TASK 1: Write and Read Basic Data Types in Binary
// ============================================================================
// TODO: Create a function writePrimitives that:
// - Takes a filename
// - Writes an int, double, and char array to binary file
// - Returns true if successful

bool writePrimitives(const std::string& filename) {
    std::cout << "--- Writing Primitives in Binary ---\n";
    
    // TODO: Open file in binary mode
    // std::ofstream file(filename, std::ios::binary);
    // if (!file) return false;
    
    // TODO: Write an integer
    // int number = 12345;
    // file.write(reinterpret_cast<const char*>(&number), sizeof(number));
    
    // TODO: Write a double
    // double pi = 3.14159265358979;
    // file.write(reinterpret_cast<const char*>(&pi), sizeof(pi));
    
    // TODO: Write a fixed-size char array
    // char message[32] = "Hello Binary World!";
    // file.write(message, sizeof(message));
    
    // TODO: Print sizes for verification
    // std::cout << "Wrote: int(" << sizeof(number) << " bytes), "
    //           << "double(" << sizeof(pi) << " bytes), "
    //           << "char[32](" << sizeof(message) << " bytes)\n";
    // std::cout << "Total: " << sizeof(number) + sizeof(pi) + sizeof(message) << " bytes\n";
    
    std::cout << "[Implement primitive binary writing]\n";
    return false;
}

// TODO: Create a function readPrimitives that:
// - Reads back the data written by writePrimitives
// - Prints the values to verify

bool readPrimitives(const std::string& filename) {
    std::cout << "--- Reading Primitives from Binary ---\n";
    
    // TODO: Open file in binary mode for reading
    // std::ifstream file(filename, std::ios::binary);
    // if (!file) return false;
    
    // TODO: Read the integer
    // int number;
    // file.read(reinterpret_cast<char*>(&number), sizeof(number));
    
    // TODO: Read the double
    // double pi;
    // file.read(reinterpret_cast<char*>(&pi), sizeof(pi));
    
    // TODO: Read the char array
    // char message[32];
    // file.read(message, sizeof(message));
    
    // TODO: Print read values
    // std::cout << "Read integer: " << number << "\n";
    // std::cout << "Read double: " << pi << "\n";
    // std::cout << "Read message: " << message << "\n";
    
    std::cout << "[Implement primitive binary reading]\n";
    return false;
}

// ============================================================================
// TASK 2: Serialize Struct to Binary File
// ============================================================================
// TODO: Create a function writeEmployee that:
// - Writes a single Employee struct to binary file
// - Can append to existing file

bool writeEmployee(const std::string& filename, const Employee& emp, bool append = false) {
    std::cout << "--- Writing Employee to Binary ---\n";
    
    // TODO: Open file in binary mode (with optional append)
    // std::ios::openmode mode = std::ios::binary;
    // if (append) mode |= std::ios::app;
    // else mode |= std::ios::trunc;
    // 
    // std::ofstream file(filename, mode);
    // if (!file) return false;
    
    // TODO: Write the struct directly
    // file.write(reinterpret_cast<const char*>(&emp), sizeof(Employee));
    
    // TODO: Check success
    // return file.good();
    
    std::cout << "[Implement struct binary writing]\n";
    return false;
}

// TODO: Create a function readEmployee that:
// - Reads a single Employee from binary file at current position

bool readEmployee(std::ifstream& file, Employee& emp) {
    // TODO: Read the struct
    // file.read(reinterpret_cast<char*>(&emp), sizeof(Employee));
    // return file.good() || file.eof();
    
    return false;
}

// ============================================================================
// TASK 3: Create Fixed-Record Binary Database
// ============================================================================
// TODO: Create a function writeEmployeeDatabase that:
// - Takes a vector of Employees
// - Writes all to a binary file

bool writeEmployeeDatabase(const std::string& filename, const std::vector<Employee>& employees) {
    std::cout << "--- Writing Employee Database ---\n";
    
    // TODO: Open file in binary mode
    // std::ofstream file(filename, std::ios::binary);
    // if (!file) return false;
    
    // TODO: Write record count first (as header)
    // size_t count = employees.size();
    // file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    // TODO: Write all employees
    // for (const auto& emp : employees) {
    //     file.write(reinterpret_cast<const char*>(&emp), sizeof(Employee));
    // }
    
    // TODO: Print info
    // std::cout << "Wrote " << count << " employees (" 
    //           << sizeof(count) + count * sizeof(Employee) << " bytes)\n";
    
    std::cout << "[Implement database writing]\n";
    return false;
}

// TODO: Create a function readEmployeeDatabase that:
// - Reads all employees from the binary file
// - Returns them as a vector

std::vector<Employee> readEmployeeDatabase(const std::string& filename) {
    std::cout << "--- Reading Employee Database ---\n";
    std::vector<Employee> employees;
    
    // TODO: Open file
    // std::ifstream file(filename, std::ios::binary);
    // if (!file) return employees;
    
    // TODO: Read record count
    // size_t count;
    // file.read(reinterpret_cast<char*>(&count), sizeof(count));
    
    // TODO: Read all employees
    // employees.resize(count);
    // for (size_t i = 0; i < count; i++) {
    //     file.read(reinterpret_cast<char*>(&employees[i]), sizeof(Employee));
    // }
    
    std::cout << "[Implement database reading]\n";
    return employees;
}

// ============================================================================
// TASK 4: Use Seek Functions for Random Access
// ============================================================================
// TODO: Create a function getEmployeeByIndex that:
// - Opens the database file
// - Seeks to the specific record
// - Reads and returns that employee

Employee getEmployeeByIndex(const std::string& filename, size_t index) {
    std::cout << "--- Random Access: Get Employee #" << index << " ---\n";
    Employee emp;
    
    // TODO: Open file
    // std::ifstream file(filename, std::ios::binary);
    // if (!file) return emp;
    
    // TODO: Calculate position (skip header + previous records)
    // size_t headerSize = sizeof(size_t);
    // size_t recordSize = sizeof(Employee);
    // size_t position = headerSize + (index * recordSize);
    
    // TODO: Seek to position
    // file.seekg(position, std::ios::beg);
    
    // TODO: Read the employee
    // file.read(reinterpret_cast<char*>(&emp), sizeof(Employee));
    
    std::cout << "[Implement random access reading]\n";
    return emp;
}

// TODO: Create a function updateEmployee that:
// - Seeks to a specific record in the file
// - Updates it with new data

bool updateEmployee(const std::string& filename, size_t index, const Employee& newData) {
    std::cout << "--- Random Access: Update Employee #" << index << " ---\n";
    
    // TODO: Open file for both reading and writing
    // std::fstream file(filename, std::ios::binary | std::ios::in | std::ios::out);
    // if (!file) return false;
    
    // TODO: Calculate position
    // size_t position = sizeof(size_t) + (index * sizeof(Employee));
    
    // TODO: Seek and write
    // file.seekp(position, std::ios::beg);
    // file.write(reinterpret_cast<const char*>(&newData), sizeof(Employee));
    
    std::cout << "[Implement random access updating]\n";
    return false;
}

// ============================================================================
// TASK 5: Read Binary File of Unknown Size into Vector
// ============================================================================
// TODO: Create a function readUnknownSizeFile that:
// - Opens a binary file
// - Determines file size
// - Reads all integers into a vector

std::vector<int> readIntegersFromBinary(const std::string& filename) {
    std::cout << "--- Reading Unknown Size Binary File ---\n";
    std::vector<int> numbers;
    
    // TODO: Open file
    // std::ifstream file(filename, std::ios::binary);
    // if (!file) return numbers;
    
    // TODO: Get file size
    // file.seekg(0, std::ios::end);
    // std::streamsize fileSize = file.tellg();
    // file.seekg(0, std::ios::beg);
    
    // TODO: Calculate number of integers
    // size_t numIntegers = fileSize / sizeof(int);
    // numbers.resize(numIntegers);
    
    // TODO: Read all at once
    // file.read(reinterpret_cast<char*>(numbers.data()), fileSize);
    
    // TODO: Print info
    // std::cout << "Read " << numIntegers << " integers from " << fileSize << " bytes\n";
    
    std::cout << "[Implement unknown size file reading]\n";
    return numbers;
}

// Helper to create test integer file
void createIntegerFile(const std::string& filename, int count) {
    std::ofstream file(filename, std::ios::binary);
    for (int i = 1; i <= count; i++) {
        file.write(reinterpret_cast<const char*>(&i), sizeof(i));
    }
    std::cout << "Created " << filename << " with " << count << " integers\n";
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 36: Binary File I/O ===\n\n";
    
    // Show struct size
    std::cout << "Employee struct size: " << sizeof(Employee) << " bytes\n\n";
    
    // Test Task 1: Primitives
    std::cout << "--- Task 1: Primitive Data Types ---\n";
    writePrimitives("primitives.bin");
    readPrimitives("primitives.bin");
    std::cout << "\n";
    
    // Test Task 2: Single struct
    std::cout << "--- Task 2: Single Struct ---\n";
    Employee emp1(1, "Alice Johnson", 75000.00);
    writeEmployee("single_employee.bin", emp1);
    
    std::ifstream singleFile("single_employee.bin", std::ios::binary);
    if (singleFile) {
        Employee readEmp;
        readEmployee(singleFile, readEmp);
        std::cout << "Read back: ";
        readEmp.display();
    }
    std::cout << "\n";
    
    // Test Task 3: Employee database
    std::cout << "--- Task 3: Employee Database ---\n";
    std::vector<Employee> employees = {
        Employee(1, "Alice Johnson", 75000.00),
        Employee(2, "Bob Smith", 65000.00),
        Employee(3, "Charlie Brown", 80000.00),
        Employee(4, "Diana Ross", 72000.00),
        Employee(5, "Edward Chen", 68000.00)
    };
    
    writeEmployeeDatabase("employees.bin", employees);
    
    std::vector<Employee> readEmployees = readEmployeeDatabase("employees.bin");
    std::cout << "Read " << readEmployees.size() << " employees:\n";
    for (const auto& e : readEmployees) {
        e.display();
    }
    std::cout << "\n";
    
    // Test Task 4: Random access
    std::cout << "--- Task 4: Random Access ---\n";
    Employee emp3 = getEmployeeByIndex("employees.bin", 2);
    std::cout << "Employee at index 2: ";
    emp3.display();
    
    // Update an employee
    Employee updated(3, "Charlie Brown Jr", 85000.00);
    updateEmployee("employees.bin", 2, updated);
    
    // Verify update
    Employee verify = getEmployeeByIndex("employees.bin", 2);
    std::cout << "After update: ";
    verify.display();
    std::cout << "\n";
    
    // Test Task 5: Unknown size file
    std::cout << "--- Task 5: Unknown Size File ---\n";
    createIntegerFile("numbers.bin", 10);
    std::vector<int> numbers = readIntegersFromBinary("numbers.bin");
    std::cout << "Numbers: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << "\n\n";
    
    // Compare text vs binary size
    std::cout << "--- Text vs Binary Comparison ---\n";
    // Text file
    std::ofstream textFile("compare.txt");
    textFile << 1234567890;
    textFile.close();
    
    // Binary file
    int num = 1234567890;
    std::ofstream binFile("compare.bin", std::ios::binary);
    binFile.write(reinterpret_cast<const char*>(&num), sizeof(num));
    binFile.close();
    
    std::cout << "Integer 1234567890:\n";
    std::cout << "  Text file: 10 bytes (ASCII digits)\n";
    std::cout << "  Binary file: " << sizeof(int) << " bytes (raw int)\n\n";
    
    std::cout << "=== Key Points ===\n";
    std::cout << "1. Use ios::binary for binary files\n";
    std::cout << "2. Use reinterpret_cast for type conversion\n";
    std::cout << "3. Use seekg/seekp for random access\n";
    std::cout << "4. Binary is compact but not portable\n";
    std::cout << "5. Use #pragma pack for consistent struct size\n";
    
    return 0;
}
