# Day 62: std::list & std::forward_list

## Learning Objectives
- Understand doubly-linked list (std::list) operations
- Learn singly-linked list (std::forward_list) operations
- Compare linked lists with vectors
- Master list-specific algorithms (splice, merge, sort)

## Concepts Covered
1. **std::list (Doubly-Linked)**
   - Bidirectional traversal
   - O(1) insertion/deletion anywhere
   - No random access

2. **std::forward_list (Singly-Linked)**
   - Forward traversal only
   - Most memory-efficient linked list
   - Operations work on element "after" position

3. **List-Specific Operations**
   - `splice()` - move elements between lists
   - `merge()` - merge sorted lists
   - `sort()` - list's own sort (stable)
   - `unique()` - remove consecutive duplicates
   - `reverse()` - reverse the list

4. **Insertion/Deletion**
   - `push_front()` / `push_back()` (list only)
   - `insert_after()` (forward_list)
   - `erase()` / `erase_after()`

## Tasks

### Task 1: std::list Basics
Create a list of strings and demonstrate:
- Adding elements at front and back
- Iterating forward and backward
- Inserting in the middle
- Removing specific elements

### Task 2: std::forward_list Operations
Work with a forward_list:
- Use insert_after and erase_after
- Understand before_begin() iterator
- Iterate through the list

### Task 3: List-Specific Algorithms
Demonstrate:
- Sorting a list
- Merging two sorted lists
- Splicing elements from one list to another
- Removing duplicates with unique()

### Task 4: List vs Vector Comparison
Compare when to use list vs vector:
- Benchmark insertions in the middle
- Consider memory overhead

## Bonus Challenges
1. Implement a simple LRU cache using std::list
2. Use splice() to implement a reorder operation
3. Implement merge sort using list's splice operation

## Common Mistakes to Avoid
- Using `std::sort()` on lists (use member `sort()` instead)
- Trying to use `[]` operator (lists don't support random access)
- Forgetting forward_list operations work "after" the position
- Not using `before_begin()` when inserting at front of forward_list

## When to Use
### std::list
✅ Frequent insertions/deletions in the middle  
✅ Need bidirectional iteration  
✅ Need stable iterators (not invalidated by insertions)

### std::forward_list
✅ Singly-linked list is sufficient  
✅ Memory is critical  
✅ Only forward iteration needed

❌ Avoid both when:
- You need random access
- Cache performance is critical (linked lists have poor cache locality)
