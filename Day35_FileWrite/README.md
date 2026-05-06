# Day 35: File I/O - Writing Files (ofstream)

## Learning Objectives
By the end of this lesson, you will:
- Create and write to files using `ofstream`
- Understand file opening modes (truncate, append)
- Format output to files
- Write structured data to text files
- Handle file writing errors

## Concepts Covered
- **ofstream**: Output file stream for writing files
- **File Modes**: `ios::out`, `ios::app`, `ios::trunc`
- **Writing Methods**: `<<`, `put()`, `write()`
- **Formatting**: Using manipulators for file output
- **Error Checking**: `good()`, `bad()`, `fail()`
- **Flushing**: `flush()` and `endl`

## Key Syntax
```cpp
#include <fstream>

// Create/overwrite file
std::ofstream file("output.txt");

// Append to file
std::ofstream appendFile("log.txt", std::ios::app);

// Write data
file << "Hello, World!\n";
file << "Number: " << 42 << "\n";

// File closes automatically
```

## File Opening Modes
| Mode | Description |
|------|-------------|
| `ios::out` | Open for writing (default for ofstream) |
| `ios::trunc` | Truncate (delete contents) if file exists |
| `ios::app` | Append to end of file |
| `ios::ate` | Seek to end after opening |
| `ios::binary` | Open in binary mode |

## Tasks
1. Create a file and write basic text to it
2. Append data to an existing file using `ios::app`
3. Write formatted data (numbers, tables) to a file
4. Write a collection of objects (vector of structs) to a file
5. Create a simple logging function that writes to a log file

## Bonus Challenges
- [ ] Implement a configuration file writer
- [ ] Create a report generator with formatted output
- [ ] Write a CSV exporter for a collection of objects
- [ ] Implement a rotating log file system

## Common Mistakes to Avoid
1. **Not checking if file opened** - Always verify write success
2. **Forgetting append mode** - Default is truncate (deletes content)
3. **Not flushing critical data** - Use `flush()` for important writes
4. **Hardcoding absolute paths** - Use relative paths or configuration
5. **Not handling disk full errors** - Check for write failures

## Key Takeaways
- Use `ofstream` for file writing
- Default mode overwrites existing files
- Use `ios::app` to append instead of overwrite
- Check for errors after opening and writing
- Use formatting manipulators for clean output
