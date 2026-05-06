# Day 61: std::vector - Dynamic Array

## Learning Objectives
- Understand std::vector as a dynamic array container
- Learn vector memory management and capacity vs size
- Master common vector operations and member functions
- Use iterators with vectors effectively

## Concepts Covered
1. **Vector Basics**
   - Declaration and initialization
   - Size vs capacity
   - Dynamic resizing

2. **Element Access**
   - `operator[]` - no bounds checking
   - `at()` - with bounds checking
   - `front()` and `back()`
   - `data()` - raw pointer access

3. **Modifiers**
   - `push_back()` / `emplace_back()`
   - `pop_back()`
   - `insert()` / `emplace()`
   - `erase()` / `clear()`

4. **Capacity Operations**
   - `size()` / `empty()`
   - `capacity()` / `reserve()`
   - `shrink_to_fit()`

## Tasks

### Task 1: Vector Fundamentals
Create a vector of integers and demonstrate:
- Adding elements with push_back
- Accessing elements with [] and at()
- Removing elements with pop_back

### Task 2: Capacity Management
Demonstrate the difference between size and capacity:
- Create a vector and add elements
- Track how capacity grows
- Use reserve() to pre-allocate
- Use shrink_to_fit() to reduce capacity

### Task 3: Vector Operations
Implement functions to:
- Find the sum and average of vector elements
- Find min and max values
- Remove all occurrences of a specific value
- Reverse the vector

### Task 4: 2D Vector
Create a 2D vector (vector of vectors) to represent:
- A matrix with user-defined dimensions
- Populate and print the matrix

## Bonus Challenges
1. Implement a function that removes duplicates from a sorted vector
2. Create a simple dynamic array class that mimics vector behavior
3. Compare performance of push_back vs emplace_back with objects

## Common Mistakes to Avoid
- Using `[]` without checking bounds (use `at()` for safety)
- Forgetting that iterators are invalidated after reallocation
- Not using `reserve()` when size is known (causes multiple reallocations)
- Confusing `size()` with `capacity()`

## When to Use std::vector
✅ Use when:
- You need fast random access by index
- Elements are frequently added/removed at the end
- You need contiguous memory layout

❌ Avoid when:
- Frequent insertions/deletions in the middle
- You need stable iterators after modifications
