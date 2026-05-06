# 📌 Day 01: Hello C++ - Your First Program

Welcome to Day 1 of your 100 Days of Code challenge! Today you'll write your first C++ program and learn the fundamentals of variables, data types, and basic input/output.

---

## 🎯 Learning Objectives

By the end of this project, you will be able to:

1. Write, compile, and run a basic C++ program
2. Understand the structure of a C++ program (`main()`, includes, namespaces)
3. Declare and initialize variables of different types
4. Use `std::cout` to display output to the console
5. Use `std::cin` to read user input
6. Perform basic arithmetic operations

---

## 🧠 Concepts Covered

| Concept | Description |
|---------|-------------|
| `#include` | Preprocessor directive to include libraries |
| `iostream` | Standard library for input/output streams |
| `std::cout` | Standard output stream (print to console) |
| `std::cin` | Standard input stream (read from console) |
| `std::endl` | End line and flush buffer |
| Data Types | `int`, `double`, `char`, `std::string`, `bool` |
| Variables | Named storage locations for data |
| `const` | Declares a constant (immutable value) |

---

## 🛠 Requirements

- **Compiler**: g++ (GCC 9+) or MSVC (Visual Studio 2019+) or Clang
- **Build System**: CMake 3.16 or higher
- **OS**: Windows, Linux, or macOS

### Check your setup:
```bash
g++ --version
cmake --version
```

---

## ▶️ How to Build & Run

### Using CMake (Recommended):
```bash
# From the Day01_HelloCpp folder:
mkdir build
cd build
cmake ..
cmake --build .

# Run the program:
./hello_cpp        # Linux/macOS
hello_cpp.exe      # Windows
```

### Quick compile (without CMake):
```bash
g++ -std=c++17 -o hello_cpp src/main.cpp
./hello_cpp
```

---

## 📚 Tasks to Complete

Open `src/main.cpp` and complete the following tasks:

### Task 1: Fix the Welcome Message
Find the `TODO 1` comment and complete the welcome message output.

### Task 2: Declare Your Variables
At `TODO 2`, declare variables to store:
- Your name (as a string)
- Your age (as an integer)
- Your height in meters (as a double)

### Task 3: Get User Input
At `TODO 3`, use `std::cin` to read the user's name and age.

### Task 4: Calculate Birth Year
At `TODO 4`, calculate the user's approximate birth year using the current year (2026) and their age.

### Task 5: Display the Results
At `TODO 5`, print a formatted summary of all the information.

### Task 6: Temperature Converter
At `TODO 6`, implement a Celsius to Fahrenheit converter:
- Formula: `F = (C × 9/5) + 32`

---

## 🚀 Bonus Challenges

Once you complete the main tasks, try these:

1. **Input Validation**: What happens if the user enters text instead of a number for age? Observe the behavior.

2. **More Conversions**: Add a Fahrenheit to Celsius converter.

3. **BMI Calculator**: Ask for weight (kg) and height (m), then calculate BMI:
   - Formula: `BMI = weight / (height × height)`

4. **Formatted Output**: Use `std::setprecision()` from `<iomanip>` to control decimal places.

5. **Constants**: Declare `const int CURRENT_YEAR = 2026;` instead of using a magic number.

---

## ❗ Common Mistakes to Avoid

| Mistake | Problem | Solution |
|---------|---------|----------|
| `cout` without `std::` | Compiler error: "cout not declared" | Use `std::cout` or add `using namespace std;` (not recommended for larger projects) |
| Missing semicolons | Cryptic compiler errors | Every statement ends with `;` |
| `cin >> name` with spaces | Only reads first word | Use `std::getline(std::cin, name)` for full lines |
| Uninitialized variables | Undefined behavior, garbage values | Always initialize: `int x = 0;` |
| Integer division | `5/2` gives `2`, not `2.5` | Use `5.0/2` or cast to double |
| Forgetting `#include <string>` | String operations may fail | Include it when using `std::string` |

---

## 📖 Quick Reference

```cpp
// Output
std::cout << "Hello" << std::endl;
std::cout << "Value: " << x << std::endl;

// Input
std::cin >> age;                    // Single word/number
std::getline(std::cin, fullName);   // Full line with spaces

// Variables
int count = 0;
double price = 19.99;
char grade = 'A';
std::string name = "Alice";
bool isValid = true;

// Constants
const double PI = 3.14159;
```

---

## ✅ Success Criteria

Your program should:
- [ ] Compile without errors
- [ ] Display a welcome message
- [ ] Ask for and read user's name and age
- [ ] Calculate and display birth year
- [ ] Convert a temperature from Celsius to Fahrenheit

---

Good luck! Remember: **the goal is learning, not perfection**. Make mistakes, fix them, and grow! 🚀
