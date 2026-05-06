# Day 34: File I/O - Reading Files (ifstream)

## Learning Objectives
By the end of this lesson, you will:
- Open and read files using `ifstream`
- Handle file opening errors gracefully
- Read files line-by-line and word-by-word
- Use `getline()` for line-based input
- Parse structured data from text files

## Concepts Covered
- **ifstream**: Input file stream for reading files
- **File Opening**: `open()` method and constructor
- **Error Checking**: `is_open()`, `fail()`, `eof()`
- **Reading Methods**: `>>`, `getline()`, `get()`, `read()`
- **File Modes**: `ios::in`, `ios::binary`
- **RAII**: Automatic file closing with destructors

## Key Syntax
```cpp
#include <fstream>
#include <string>

std::ifstream file("data.txt");
if (!file.is_open()) {
    std::cerr << "Failed to open file!\n";
    return;
}

std::string line;
while (std::getline(file, line)) {
    std::cout << line << "\n";
}
// File automatically closes when 'file' goes out of scope
```

## Tasks
1. Open a text file and check if it opened successfully
2. Read and print a file line by line using `getline()`
3. Read words from a file using the extraction operator (`>>`)
4. Count lines, words, and characters in a file
5. Parse a CSV-like file with structured data

## Bonus Challenges
- [ ] Read a configuration file (key=value format)
- [ ] Implement a simple log file analyzer
- [ ] Read and store data into a vector of structs
- [ ] Handle different line endings (Windows vs Unix)

## Common Mistakes to Avoid
1. **Not checking if file opened** - Always verify with `is_open()`
2. **Using `eof()` in while condition** - Use `getline()` return value instead
3. **Forgetting to close files** - Use RAII (let destructor close)
4. **Hardcoding file paths** - Use relative paths or parameters
5. **Not handling missing files** - Always have error handling

## Reading Methods Comparison
| Method | Reads | Stops At |
|--------|-------|----------|
| `>>` | Formatted data | Whitespace |
| `getline()` | Entire line | Newline |
| `get()` | Single char | N/A |
| `read()` | Binary data | Count reached |

## Key Takeaways
- Always check if file opened successfully
- Use `getline()` for line-by-line reading
- Let the destructor close the file (RAII)
- Handle errors gracefully with meaningful messages
