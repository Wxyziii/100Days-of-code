# 📌 Day 18: Pointers & Arrays

Understand the deep connection between pointers and arrays.

---

## 🎯 Learning Objectives
1. Understand arrays decay to pointers
2. Use pointer arithmetic for array traversal
3. Pass arrays using pointers
4. Use const with pointers

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| Array decay | Array name is pointer to first element |
| `ptr++` | Move to next element |
| `ptr + i` | Same as `&arr[i]` |
| `const int*` | Pointer to const data |
| `int* const` | Const pointer |

## 📚 Tasks to Complete
1. **Task 1**: Traverse array using pointer arithmetic
2. **Task 2**: Sum array using pointer
3. **Task 3**: Find element using pointer
4. **Task 4**: Reverse array using two pointers
5. **Task 5**: Use const correctly with pointers

## 🚀 Bonus Challenges
- Implement string functions using pointers
- Create pointer-based sorting
- Two-pointer technique for palindrome

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Going past array bounds | Track end pointer |
| Modifying const data | Respect const qualifiers |
