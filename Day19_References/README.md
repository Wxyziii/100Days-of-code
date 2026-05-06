# 📌 Day 19: References

Master C++ references as safer alternatives to pointers.

---

## 🎯 Learning Objectives
1. Understand reference variables
2. Use references for function parameters
3. Return references from functions
4. Compare references vs pointers

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `int& ref = var` | Reference declaration |
| Pass by reference | Modify original in function |
| `const int&` | Read-only reference |
| Return by reference | Avoid copy on return |

## 📚 Tasks to Complete
1. **Task 1**: Create and use basic references
2. **Task 2**: Swap function using references
3. **Task 3**: Pass large objects by const reference
4. **Task 4**: Return reference from function
5. **Task 5**: Compare reference vs pointer syntax

## 🚀 Bonus Challenges
- Use references with structs
- Create a reference to array element
- Explore rvalue references (&&) preview

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Uninitialized reference | References must be initialized |
| Reference to temporary | Bind to lvalue or use const& |
| Dangling reference | Don't return local variable reference |
