# 📌 Day 05: Switch Statements

Master switch statements for cleaner multi-way branching.

---

## 🎯 Learning Objectives
1. Use switch statements for multi-case selection
2. Understand fall-through behavior and `break`
3. Use `default` case for unmatched values
4. Know when to use switch vs if-else

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `switch(expr)` | Multi-way branch based on value |
| `case value:` | Matches specific value |
| `break` | Exits the switch (prevents fall-through) |
| `default` | Handles unmatched cases |
| Fall-through | Intentionally omitting break |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./switch_demo
```

## 📚 Tasks to Complete
1. **Task 1**: Day of week name from number (1-7)
2. **Task 2**: Simple calculator with operation switch
3. **Task 3**: Month days (use fall-through for 30-day months)
4. **Task 4**: Menu system with user choice
5. **Task 5**: Vowel or consonant checker

## 🚀 Bonus Challenges
- Create a Roman numeral converter (1-10)
- Build a zodiac sign finder based on month
- Implement a state machine for a traffic light

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Forgetting `break` | Each case needs break (unless intentional fall-through) |
| Using switch with strings | Switch only works with integral types (int, char, enum) |
| No `default` case | Always include default for safety |
