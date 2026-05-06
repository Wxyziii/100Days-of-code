# Day 36: Binary File I/O

## Learning Objectives
By the end of this lesson, you will:
- Understand the difference between text and binary files
- Read and write binary data using `read()` and `write()`
- Serialize and deserialize structures to/from binary files
- Handle endianness and padding considerations
- Work with fixed-size records in binary files

## Concepts Covered
- **Binary Mode**: `ios::binary` flag
- **write()**: Write raw bytes to file
- **read()**: Read raw bytes from file
- **reinterpret_cast**: Cast between types for binary I/O
- **sizeof**: Get size of data types/structures
- **File Position**: `seekg()`, `seekp()`, `tellg()`, `tellp()`

## Key Syntax
```cpp
#include <fstream>

// Writing binary data
std::ofstream out("data.bin", std::ios::binary);
int number = 42;
out.write(reinterpret_cast<char*>(&number), sizeof(number));

// Reading binary data
std::ifstream in("data.bin", std::ios::binary);
int readNum;
in.read(reinterpret_cast<char*>(&readNum), sizeof(readNum));
```

## Text vs Binary Files
| Aspect | Text File | Binary File |
|--------|-----------|-------------|
| Content | Human-readable | Raw bytes |
| Size | Larger (ASCII) | Compact |
| Speed | Slower (parsing) | Faster |
| Portability | More portable | Platform-dependent |
| Example | "12345" (5 bytes) | 0x00003039 (4 bytes) |

## Tasks
1. Write and read basic data types (int, double) in binary
2. Serialize a struct to a binary file
3. Create a fixed-record binary database (read/write/update records)
4. Use seek functions to access specific records
5. Read a binary file of unknown size into a vector

## Bonus Challenges
- [ ] Implement a simple image format (width, height, pixels)
- [ ] Create a binary file with a header structure
- [ ] Implement record deletion using a "deleted" flag
- [ ] Handle mixed-size records with an index

## Common Mistakes to Avoid
1. **Forgetting ios::binary mode** - Causes corruption on Windows
2. **Writing pointer values instead of data** - Use pointer's data, not address
3. **Platform-dependent struct padding** - Use `#pragma pack` if needed
4. **Endianness issues** - Big-endian vs little-endian systems
5. **Not checking read/write success** - Verify operations completed

## Key Takeaways
- Binary files are compact and fast but not human-readable
- Always use `ios::binary` flag for binary operations
- Use `reinterpret_cast` for type conversion
- Be aware of struct padding and platform differences
- Seek functions allow random access to records
