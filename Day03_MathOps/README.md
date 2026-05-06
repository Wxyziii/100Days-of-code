# 📌 Day 03: Arithmetic & Math Operations

Master mathematical operations in C++ including integer vs floating-point arithmetic.

---

## 🎯 Learning Objectives
1. Use arithmetic operators (+, -, *, /, %)
2. Understand integer division vs floating-point division
3. Use the `<cmath>` library for advanced math
4. Apply compound assignment operators (+=, -=, etc.)

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `/` | Division (behaves differently for int vs double) |
| `%` | Modulo (remainder) - integers only |
| `<cmath>` | Math functions: pow, sqrt, abs, ceil, floor |
| `++`, `--` | Increment/decrement operators |
| Pre vs Post | `++x` vs `x++` behavior differences |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./math_ops
```

## 📚 Tasks to Complete
1. **Task 1**: Calculate area and circumference of a circle
2. **Task 2**: Demonstrate integer vs floating-point division
3. **Task 3**: Use modulo to check odd/even and extract digits
4. **Task 4**: Use cmath functions (sqrt, pow, abs)
5. **Task 5**: Build a simple calculator

## 🚀 Bonus Challenges
- Implement a quadratic equation solver
- Calculate compound interest
- Convert between Celsius, Fahrenheit, and Kelvin

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| `5/2` gives 2, not 2.5 | Use `5.0/2` or cast to double |
| Modulo with floats | `%` only works with integers |
| `pow()` returns double | Cast if you need int result |
