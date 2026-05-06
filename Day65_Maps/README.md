# Day 65: std::map & std::multimap

## Learning Objectives
- Understand key-value pair containers
- Learn map operations and element access
- Master multimap for multiple values per key
- Use custom comparators for map keys

## Concepts Covered
1. **std::map**
   - Key-value pairs, sorted by key
   - Unique keys (one value per key)
   - O(log n) operations (balanced BST)

2. **std::multimap**
   - Allows multiple values per key
   - No operator[] access
   - equal_range() for all values of a key

3. **Element Access**
   - `operator[]` - creates default if not exists
   - `at()` - throws if key not found
   - `find()` - returns iterator
   - `count()` - number of elements with key

4. **Modifiers**
   - `insert()` with pair or make_pair
   - `emplace()` for in-place construction
   - `erase()` by key or iterator
   - `insert_or_assign()` (C++17)
   - `try_emplace()` (C++17)

## Tasks

### Task 1: Map Basics
Create a map for student grades:
- Add students and their grades
- Update existing grades
- Find a specific student
- Remove a student

### Task 2: Map Iteration
Work with map iterators:
- Iterate with structured bindings (C++17)
- Iterate with traditional iterators
- Use range-based for loop

### Task 3: Multimap Usage
Create a phone book where names can have multiple numbers:
- Add multiple numbers for same person
- Find all numbers for a person
- Remove specific number for a person

### Task 4: Word Frequency Counter
Build a word frequency map:
- Count occurrences of each word in text
- Find most frequent word
- Print sorted by frequency

## Bonus Challenges
1. Implement a simple dictionary with definitions
2. Create a map with custom key type (requires operator<)
3. Build a group-by operation using multimap

## Common Mistakes to Avoid
- Using `[]` on const map (doesn't compile)
- Using `[]` just to check existence (creates default element!)
- Forgetting `[]` inserts default value if key missing
- Not checking find() result before dereferencing

## When to Use
### std::map
✅ Need key-value associations  
✅ Need sorted keys  
✅ Frequent lookups by key

### std::multimap
✅ Multiple values per key  
✅ Need sorted keys  
✅ One-to-many relationships

❌ Avoid when:
- Order doesn't matter (use unordered_map - faster)
- Keys are integers 0 to N (use vector)
