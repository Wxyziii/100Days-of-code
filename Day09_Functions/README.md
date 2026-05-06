# 📌 Day 09: Functions - Basics

Learn to write reusable code with functions.

---

## 🎯 Learning Objectives
1. Declare and define functions
2. Understand function signatures
3. Use void functions (no return value)
4. Call functions from main()

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| Function declaration | `returnType functionName(parameters);` |
| Function definition | The actual code of the function |
| `void` | Return type for no return value |
| Function call | Executing the function |
| Code organization | Keeping main() clean |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./functions
```

## 📚 Tasks to Complete
1. **Task 1**: Write a `greet()` function that prints "Hello!"
2. **Task 2**: Write `printLine(int n)` that prints n dashes
3. **Task 3**: Write `printBox(int w, int h)` for rectangle
4. **Task 4**: Write `displayMenu()` for a game menu
5. **Task 5**: Organize code using multiple functions

## 🚀 Bonus Challenges
- Create a function that prints a Christmas tree
- Write a function that displays a progress bar
- Create ASCII art functions

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Defining function inside main | Functions must be outside main |
| Calling before declaration | Declare or define before use |
| Forgetting parentheses | `greet()` not `greet` |
