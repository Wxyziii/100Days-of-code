# 📌 Day 04: If/Else Conditional Logic

Learn to control program flow with conditional statements.

---

## 🎯 Learning Objectives
1. Use if, else if, and else statements
2. Understand comparison operators
3. Combine conditions with logical operators
4. Write nested conditionals

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `==`, `!=` | Equality and inequality |
| `<`, `>`, `<=`, `>=` | Comparison operators |
| `&&`, `\|\|`, `!` | Logical AND, OR, NOT |
| Ternary operator | `condition ? true_val : false_val` |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./if_else
```

## 📚 Tasks to Complete
1. **Task 1**: Grade classifier (A, B, C, D, F based on score)
2. **Task 2**: Age category classifier (child, teen, adult, senior)
3. **Task 3**: Leap year checker
4. **Task 4**: Login validator with username AND password
5. **Task 5**: Rewrite a condition using ternary operator

## 🚀 Bonus Challenges
- Build a simple number guessing game
- Create a BMI category classifier
- Implement a triangle type checker (equilateral, isosceles, scalene)

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Using `=` instead of `==` | `=` assigns, `==` compares |
| Forgetting braces `{}` | Always use braces, even for single statements |
| Redundant `== true` | Just use `if (isValid)` not `if (isValid == true)` |
