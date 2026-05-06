# 📌 Day 07: For Loops

Master for loops for count-controlled iteration.

---

## 🎯 Learning Objectives
1. Use for loops for known iteration counts
2. Understand loop components (init, condition, update)
3. Iterate in different directions and steps
4. Use range-based for loops (C++11)

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `for(init; cond; update)` | Classic for loop structure |
| Range-based for | `for(auto x : collection)` |
| Step size | Incrementing by values other than 1 |
| Reverse iteration | Counting backwards |
| Multiple variables | Using comma in for loop |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./for_loops
```

## 📚 Tasks to Complete
1. **Task 1**: Print numbers 1 to 10
2. **Task 2**: Calculate sum of 1 to 100
3. **Task 3**: Print even numbers from 2 to 20 (step by 2)
4. **Task 4**: Reverse loop (20 down to 1)
5. **Task 5**: Range-based for with array

## 🚀 Bonus Challenges
- Print multiplication table (1-10)
- FizzBuzz: for 1-100, print "Fizz" (div by 3), "Buzz" (div by 5), "FizzBuzz" (both)
- Calculate sum of squares: 1² + 2² + ... + n²

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Modifying loop variable inside loop | Let the for statement handle it |
| Off-by-one with `<` vs `<=` | Be explicit about bounds |
| Infinite loop with unsigned and `i >= 0` | Unsigned can't be negative |
