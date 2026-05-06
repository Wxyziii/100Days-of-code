# 📌 Day 08: Nested Loops & Patterns

Create visual patterns using nested loops - a classic programming exercise.

---

## 🎯 Learning Objectives
1. Use nested loops effectively
2. Understand loop variable scope
3. Create geometric patterns with characters
4. Think algorithmically about rows and columns

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| Nested loops | Loops inside loops |
| Outer loop | Controls rows |
| Inner loop | Controls columns |
| Pattern logic | Relating position to output |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./nested_loops
```

## 📚 Tasks to Complete
1. **Task 1**: Rectangle of stars (5 rows × 10 cols)
2. **Task 2**: Right triangle of stars
3. **Task 3**: Inverted triangle
4. **Task 4**: Number pyramid (1, 12, 123, 1234...)
5. **Task 5**: Multiplication table (10×10)

## 🚀 Bonus Challenges
- Create a hollow rectangle (stars only on edges)
- Diamond pattern
- Floyd's triangle (1, 2 3, 4 5 6, ...)

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Confusing i and j | Use meaningful names: row, col |
| Forgetting newline after inner loop | Add `std::endl` after inner loop |
| Off-by-one in pattern dimensions | Trace through small examples |
