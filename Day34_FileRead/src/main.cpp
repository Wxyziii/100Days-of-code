/**
 * Day 34: File I/O - Reading Files (ifstream)
 * 
 * This program demonstrates how to read data from text files
 * using various methods in C++.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

// Structure for Task 5
struct Student {
    std::string name;
    int age;
    double gpa;
    
    void display() const {
        std::cout << "Name: " << name << ", Age: " << age << ", GPA: " << gpa << "\n";
    }
};

// ============================================================================
// TASK 1: Open File and Check for Errors
// ============================================================================
// TODO: Create a function openFileForReading that:
// - Takes a filename as parameter
// - Attempts to open the file with ifstream
// - Returns true if successful, false otherwise
// - Prints appropriate error message if file cannot be opened

bool openFileForReading(const std::string& filename, std::ifstream& file) {
    // TODO: Open the file
    // file.open(filename);
    
    // TODO: Check if file opened successfully
    // if (!file.is_open()) {
    //     std::cerr << "Error: Could not open file '" << filename << "'\n";
    //     return false;
    // }
    
    // TODO: Return true if successful
    std::cout << "[Implement file opening with error checking]\n";
    return false;
}

// ============================================================================
// TASK 2: Read File Line by Line
// ============================================================================
// TODO: Create a function readFileLineByLine that:
// - Takes a filename as parameter
// - Opens the file and reads it line by line
// - Prints each line with its line number
// - Returns total number of lines read

int readFileLineByLine(const std::string& filename) {
    std::cout << "\n--- Reading Line by Line ---\n";
    
    // TODO: Create ifstream and open file
    // std::ifstream file(filename);
    
    // TODO: Check if file opened
    // if (!file) {
    //     std::cerr << "Could not open: " << filename << "\n";
    //     return 0;
    // }
    
    // TODO: Read line by line using getline
    // std::string line;
    // int lineNumber = 0;
    // while (std::getline(file, line)) {
    //     lineNumber++;
    //     std::cout << lineNumber << ": " << line << "\n";
    // }
    
    // TODO: Return line count
    // return lineNumber;
    
    std::cout << "[Implement line-by-line reading]\n";
    return 0;
}

// ============================================================================
// TASK 3: Read Words from File
// ============================================================================
// TODO: Create a function readWords that:
// - Takes a filename as parameter
// - Opens the file and reads word by word using >>
// - Prints each word on a new line
// - Returns total number of words read

int readWords(const std::string& filename) {
    std::cout << "\n--- Reading Word by Word ---\n";
    
    // TODO: Create ifstream and open file
    // std::ifstream file(filename);
    
    // TODO: Check if file opened
    
    // TODO: Read words using extraction operator
    // std::string word;
    // int wordCount = 0;
    // while (file >> word) {
    //     wordCount++;
    //     std::cout << "Word " << wordCount << ": " << word << "\n";
    // }
    
    // TODO: Return word count
    
    std::cout << "[Implement word-by-word reading]\n";
    return 0;
}

// ============================================================================
// TASK 4: Count Lines, Words, and Characters
// ============================================================================
// TODO: Create a function fileStatistics that:
// - Takes a filename as parameter
// - Counts lines, words, and characters
// - Prints the statistics (like wc command)

struct FileStats {
    int lines = 0;
    int words = 0;
    int characters = 0;
};

FileStats fileStatistics(const std::string& filename) {
    std::cout << "\n--- File Statistics ---\n";
    FileStats stats;
    
    // TODO: Open file
    // std::ifstream file(filename);
    // if (!file) {
    //     std::cerr << "Could not open: " << filename << "\n";
    //     return stats;
    // }
    
    // TODO: Read file and count statistics
    // Hint: Read line by line, then parse each line for words
    // std::string line;
    // while (std::getline(file, line)) {
    //     stats.lines++;
    //     stats.characters += line.length() + 1;  // +1 for newline
    //     
    //     // Count words in line
    //     std::istringstream iss(line);
    //     std::string word;
    //     while (iss >> word) {
    //         stats.words++;
    //     }
    // }
    
    // TODO: Print statistics
    // std::cout << "Lines:      " << stats.lines << "\n";
    // std::cout << "Words:      " << stats.words << "\n";
    // std::cout << "Characters: " << stats.characters << "\n";
    
    std::cout << "[Implement file statistics counting]\n";
    return stats;
}

// ============================================================================
// TASK 5: Parse CSV-like Structured Data
// ============================================================================
// TODO: Create a function readStudentsCSV that:
// - Takes a filename (CSV format: name,age,gpa)
// - Reads and parses each line into Student structs
// - Returns a vector of Student objects
// - Handles the header line if present

std::vector<Student> readStudentsCSV(const std::string& filename) {
    std::cout << "\n--- Reading CSV Data ---\n";
    std::vector<Student> students;
    
    // TODO: Open file
    // std::ifstream file(filename);
    // if (!file) {
    //     std::cerr << "Could not open: " << filename << "\n";
    //     return students;
    // }
    
    // TODO: Skip header line
    // std::string header;
    // std::getline(file, header);
    
    // TODO: Read and parse each line
    // std::string line;
    // while (std::getline(file, line)) {
    //     std::istringstream iss(line);
    //     Student student;
    //     std::string ageStr, gpaStr;
    //     
    //     // Parse comma-separated values
    //     std::getline(iss, student.name, ',');
    //     std::getline(iss, ageStr, ',');
    //     std::getline(iss, gpaStr, ',');
    //     
    //     student.age = std::stoi(ageStr);
    //     student.gpa = std::stod(gpaStr);
    //     
    //     students.push_back(student);
    // }
    
    std::cout << "[Implement CSV parsing]\n";
    return students;
}

// ============================================================================
// Helper: Create sample files for testing
// ============================================================================
void createSampleFiles() {
    // Create sample.txt
    std::ofstream sampleFile("sample.txt");
    if (sampleFile) {
        sampleFile << "Hello World!\n";
        sampleFile << "This is a sample text file.\n";
        sampleFile << "It contains multiple lines.\n";
        sampleFile << "C++ file I/O is powerful.\n";
        sampleFile << "Happy coding!\n";
        sampleFile.close();
        std::cout << "Created sample.txt\n";
    }
    
    // Create students.csv
    std::ofstream csvFile("students.csv");
    if (csvFile) {
        csvFile << "name,age,gpa\n";
        csvFile << "Alice,20,3.8\n";
        csvFile << "Bob,22,3.5\n";
        csvFile << "Charlie,19,3.9\n";
        csvFile << "Diana,21,3.7\n";
        csvFile.close();
        std::cout << "Created students.csv\n";
    }
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 34: File I/O - Reading Files ===\n\n";
    
    // Create sample files for testing
    std::cout << "--- Creating Sample Files ---\n";
    createSampleFiles();
    std::cout << "\n";
    
    // Test Task 1: Open file with error checking
    std::cout << "--- Task 1: File Opening ---\n";
    std::ifstream testFile;
    bool opened = openFileForReading("sample.txt", testFile);
    std::cout << "File opened: " << (opened ? "Yes" : "No") << "\n";
    if (testFile.is_open()) testFile.close();
    
    // Test opening non-existent file
    std::ifstream badFile;
    openFileForReading("nonexistent.txt", badFile);
    std::cout << "\n";
    
    // Test Task 2: Read line by line
    int lines = readFileLineByLine("sample.txt");
    std::cout << "Total lines: " << lines << "\n";
    
    // Test Task 3: Read words
    int words = readWords("sample.txt");
    std::cout << "Total words: " << words << "\n";
    
    // Test Task 4: File statistics
    FileStats stats = fileStatistics("sample.txt");
    std::cout << "Stats - Lines: " << stats.lines 
              << ", Words: " << stats.words 
              << ", Chars: " << stats.characters << "\n";
    
    // Test Task 5: Read CSV
    std::vector<Student> students = readStudentsCSV("students.csv");
    std::cout << "Read " << students.size() << " students:\n";
    for (const auto& s : students) {
        s.display();
    }
    
    // Demonstrate common patterns
    std::cout << "\n=== Common Reading Patterns ===\n";
    
    std::cout << "\n1. Entire file into string:\n";
    // std::ifstream file("sample.txt");
    // std::string content((std::istreambuf_iterator<char>(file)),
    //                      std::istreambuf_iterator<char>());
    std::cout << "[Read entire file into single string]\n";
    
    std::cout << "\n2. All lines into vector:\n";
    // std::vector<std::string> allLines;
    // std::ifstream file("sample.txt");
    // std::string line;
    // while (std::getline(file, line)) {
    //     allLines.push_back(line);
    // }
    std::cout << "[Read all lines into vector<string>]\n";
    
    std::cout << "\n=== Key Points ===\n";
    std::cout << "1. Always check if file opened\n";
    std::cout << "2. Use getline() for lines, >> for words\n";
    std::cout << "3. RAII: file closes automatically\n";
    std::cout << "4. Use stringstream to parse lines\n";
    std::cout << "5. Handle errors gracefully\n";
    
    return 0;
}
