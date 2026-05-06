# 📌 Day 16: std::string Operations

Master the modern C++ string class with powerful built-in methods.

---

## 🎯 Learning Objectives
1. Create and initialize std::string objects
2. Use string member functions
3. Concatenate and compare strings
4. Extract substrings and search

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `std::string` | Dynamic string class |
| `.length()/.size()` | Get string length |
| `.substr()` | Extract substring |
| `.find()` | Search for substring |
| `.append()` | Add to string |
| `+` operator | Concatenation |

## 📚 Tasks to Complete
1. **Task 1**: Basic string operations (length, empty, clear)
2. **Task 2**: String concatenation multiple ways
3. **Task 3**: Substring extraction
4. **Task 4**: Find and replace operations
5. **Task 5**: String comparison methods

## 🚀 Bonus Challenges
- Parse CSV line into fields
- Implement a simple string formatter
- Build a word counter

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| `find()` returns `npos` not -1 | Check with `!= std::string::npos` |
| Index out of range | Check length before accessing |
