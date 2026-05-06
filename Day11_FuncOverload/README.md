# 📌 Day 11: Function Overloading

Learn to create multiple functions with the same name but different parameters.

---

## 🎯 Learning Objectives
1. Understand function overloading concept
2. Differentiate functions by parameter types
3. Differentiate functions by parameter count
4. Know the rules for valid overloads

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| Overloading | Same name, different signatures |
| Signature | Function name + parameter types |
| Disambiguation | Compiler picks best match |
| Implicit conversion | May cause ambiguity |

## 📚 Tasks to Complete
1. **Task 1**: Overload `print()` for int, double, string
2. **Task 2**: Overload `max()` for 2 and 3 parameters
3. **Task 3**: Overload `area()` for circle and rectangle
4. **Task 4**: Create overloaded `display()` with different types
5. **Task 5**: Handle edge cases with type conversions

## 🚀 Bonus Challenges
- Overload operators (preview of Day 27)
- Create a flexible `format()` function
- Explore `std::to_string()` as example

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Overload by return type only | Not allowed - must differ in parameters |
| Ambiguous overloads | Ensure clear parameter differences |
