# Day 64: std::set & std::multiset

## Learning Objectives
- Understand ordered associative containers
- Learn automatic sorting and uniqueness in sets
- Master multiset for allowing duplicates
- Use custom comparators for ordering

## Concepts Covered
1. **std::set**
   - Stores unique elements in sorted order
   - Implemented as balanced BST (usually red-black tree)
   - O(log n) insertion, deletion, and search

2. **std::multiset**
   - Like set but allows duplicate elements
   - count() returns number of duplicates
   - equal_range() finds all duplicates

3. **Common Operations**
   - `insert()` - add elements
   - `erase()` - remove elements
   - `find()` - search for element
   - `count()` - count occurrences
   - `lower_bound()` / `upper_bound()`

4. **Custom Comparators**
   - Function objects (functors)
   - Lambda expressions
   - Custom sorting order

## Tasks

### Task 1: Set Basics
Create a set of integers and demonstrate:
- Inserting elements (note duplicates are ignored)
- Finding elements
- Erasing elements
- Iterating in sorted order

### Task 2: Set Operations
Implement set operations:
- Union of two sets
- Intersection of two sets
- Difference of two sets
- Symmetric difference

### Task 3: Multiset Usage
Work with multiset:
- Count duplicate elements
- Find range of duplicates with equal_range()
- Remove all occurrences vs single occurrence

### Task 4: Custom Comparator
Create sets with custom ordering:
- Descending order
- Custom objects (by multiple fields)
- Case-insensitive string set

## Bonus Challenges
1. Implement a frequency counter using multiset
2. Create a set of custom structs sorted by multiple criteria
3. Use set to solve "find unique elements" problems

## Common Mistakes to Avoid
- Trying to modify elements directly (they're const to preserve ordering)
- Using `[]` operator (sets don't have it - use insert/find)
- Forgetting that find() returns end() if not found
- Not using const reference for custom comparators with complex types

## When to Use
### std::set
✅ Need unique sorted elements  
✅ Frequent lookups (is element present?)  
✅ Need automatic ordering

### std::multiset
✅ Need sorted elements with duplicates  
✅ Counting occurrences is important  
✅ Need all elements with same value

❌ Avoid when:
- Order doesn't matter (use unordered_set - faster)
- You need index-based access (use vector)
