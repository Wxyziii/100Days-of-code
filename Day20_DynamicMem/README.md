# 📌 Day 20: Dynamic Memory (new/delete)

Learn manual memory management with heap allocation.

---

## 🎯 Learning Objectives
1. Allocate memory with `new`
2. Deallocate memory with `delete`
3. Create dynamic arrays with `new[]`
4. Understand memory leaks and how to avoid them

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| `new` | Allocate memory on heap |
| `delete` | Free single object |
| `new[]` | Allocate array |
| `delete[]` | Free array |
| Memory leak | Forgotten deallocation |

## 📚 Tasks to Complete
1. **Task 1**: Allocate single int with new
2. **Task 2**: Create dynamic array
3. **Task 3**: Resize array (allocate new, copy, delete old)
4. **Task 4**: Dynamic 2D array
5. **Task 5**: Demonstrate proper cleanup

## 🚀 Bonus Challenges
- Create a dynamic string class
- Implement a simple vector-like container
- Practice with valgrind/leak detection

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Forgetting delete | Always pair new with delete |
| delete vs delete[] | Use delete[] for arrays |
| Double delete | Set to nullptr after delete |
| Memory leak | Delete before losing pointer |
