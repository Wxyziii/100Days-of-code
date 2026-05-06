# Day 63: std::deque - Double-Ended Queue

## Learning Objectives
- Understand std::deque as a double-ended queue
- Learn how deque differs from vector internally
- Master efficient operations at both ends
- Know when to choose deque over vector

## Concepts Covered
1. **Deque Structure**
   - Non-contiguous memory blocks
   - Fast insertion at both ends O(1)
   - Random access support O(1)

2. **Operations**
   - `push_front()` / `pop_front()`
   - `push_back()` / `pop_back()`
   - `operator[]` and `at()`
   - `insert()` and `erase()`

3. **Deque vs Vector**
   - No reallocation of existing elements
   - No `capacity()` or `reserve()`
   - Slightly slower random access

4. **Use Cases**
   - Queue implementations
   - Sliding window algorithms
   - Buffer management

## Tasks

### Task 1: Deque Basics
Create a deque of integers and demonstrate:
- Adding elements at front and back
- Removing elements from both ends
- Random access with [] and at()

### Task 2: Deque as a Buffer
Implement a fixed-size buffer:
- Add new items to the front
- Remove oldest items from the back when full
- Track the current size

### Task 3: Sliding Window
Use deque to implement a sliding window maximum:
- Given an array and window size k
- Find the maximum value in each window position

### Task 4: Compare with Vector
Demonstrate scenarios where deque outperforms vector:
- Frequent front insertions
- No need for contiguous memory

## Bonus Challenges
1. Implement a palindrome checker using deque
2. Create a simple undo/redo system using two deques
3. Implement the sliding window maximum algorithm efficiently

## Common Mistakes to Avoid
- Assuming deque has contiguous memory (use vector if needed)
- Using `reserve()` (deque doesn't have it)
- Not considering memory fragmentation for large deques
- Using deque when only back operations are needed (use vector)

## When to Use std::deque
✅ Use when:
- You need fast insertions/deletions at both front and back
- Random access is still required
- You're implementing a queue that needs index access

❌ Avoid when:
- Only back operations needed (use vector)
- You need contiguous memory (use vector)
- Frequent middle insertions (use list)
