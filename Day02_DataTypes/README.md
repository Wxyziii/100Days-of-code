# 📌 Day 02: Data Types & Type Casting

Master C++ fundamental data types and learn how to convert between them safely.

---

## 🎯 Learning Objectives
1. Understand primitive data types and their sizes
2. Learn about signed vs unsigned integers
3. Master implicit and explicit type casting
4. Understand type limits and overflow behavior

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `int`, `short`, `long`, `long long` | Integer types of various sizes |
| `float`, `double` | Floating-point types |
| `char`, `bool` | Character and boolean types |
| `sizeof()` | Operator to get type size in bytes |
| `static_cast<T>()` | Safe C++ type casting |
| `auto` | Type inference (C++11) |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./data_types    # or data_types.exe on Windows
```

## 📚 Tasks to Complete
1. **Task 1**: Print the size of each primitive type using `sizeof()`
2. **Task 2**: Demonstrate integer overflow with unsigned char
3. **Task 3**: Convert double to int using `static_cast`
4. **Task 4**: Explore precision loss in float vs double
5. **Task 5**: Use `auto` to infer types

## 🚀 Bonus Challenges
- Use `<limits>` header to print min/max values for each type
- Experiment with `std::numeric_limits<T>::max()`
- Create a type size comparison table

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Using C-style casts `(int)x` | Use `static_cast<int>(x)` |
| Ignoring overflow | Check bounds before operations |
| Assuming `int` is always 32-bit | Use `<cstdint>` for fixed sizes |
