# 📌 Day 06: While Loops

Master while loops for condition-based iteration.

---

## 🎯 Learning Objectives
1. Use while loops for unknown iteration counts
2. Understand do-while for guaranteed first execution
3. Avoid infinite loops with proper conditions
4. Use break and continue for loop control

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `while(cond)` | Loop while condition is true |
| `do-while` | Execute at least once, then check condition |
| `break` | Exit loop immediately |
| `continue` | Skip to next iteration |
| Loop counter | Variable tracking iterations |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./while_loops
```

## 📚 Tasks to Complete
1. **Task 1**: Countdown from 10 to 1
2. **Task 2**: Sum numbers until user enters 0
3. **Task 3**: Find first power of 2 greater than 1000
4. **Task 4**: Input validation with do-while
5. **Task 5**: Skip multiples of 3 using continue

## 🚀 Bonus Challenges
- Implement a number guessing game with attempts counter
- Calculate factorial using while loop
- Collatz conjecture: count steps to reach 1

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Infinite loop | Ensure condition eventually becomes false |
| Off-by-one errors | Check loop boundaries carefully |
| Forgetting to update counter | Always modify loop variable |
