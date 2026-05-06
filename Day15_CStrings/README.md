# 📌 Day 15: C-Strings & Character Arrays

Understand the classic C-style string handling before std::string.

---

## 🎯 Learning Objectives
1. Work with null-terminated character arrays
2. Use C-string functions from `<cstring>`
3. Understand string termination with '\0'
4. Compare C-strings vs std::string

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `char str[20]` | Character array |
| `'\0'` | Null terminator |
| `strlen()` | Get string length |
| `strcpy()` | Copy string |
| `strcmp()` | Compare strings |
| `strcat()` | Concatenate strings |

## 📚 Tasks to Complete
1. **Task 1**: Calculate string length manually (no strlen)
2. **Task 2**: Copy a string manually
3. **Task 3**: Concatenate two strings
4. **Task 4**: Compare two strings
5. **Task 5**: Reverse a C-string in place

## 🚀 Bonus Challenges
- Implement `strstr()` - find substring
- Convert C-string to uppercase
- Count words in a C-string

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Forgetting null terminator | Always end with '\0' |
| Buffer overflow | Ensure destination is large enough |
| Using = for strings | Use strcpy, not assignment |
