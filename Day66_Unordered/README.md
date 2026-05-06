# Day 66: std::unordered_set & std::unordered_map

## Learning Objectives
- Understand hash-based containers
- Learn the difference between ordered and unordered containers
- Master hash functions and custom hash implementations
- Know when to choose unordered over ordered containers

## Concepts Covered
1. **Hash Table Basics**
   - Average O(1) insert, find, erase
   - Worst case O(n) with bad hash function
   - No ordering guarantee

2. **std::unordered_set**
   - Unique elements, no order
   - Fast membership testing
   - Bucket-based storage

3. **std::unordered_map**
   - Key-value pairs, no order
   - Fastest lookup by key
   - Most used container for lookups

4. **Hash Functions**
   - Default hash for built-in types
   - Custom hash for user-defined types
   - Combining hash values

## Tasks

### Task 1: Unordered Set Basics
Compare unordered_set with set:
- Create both and add same elements
- Note the different iteration order
- Compare find operations

### Task 2: Unordered Map Operations
Create a cache using unordered_map:
- Fast key-value lookups
- Insert and update values
- Check existence without insertion

### Task 3: Bucket Interface
Explore the hash table structure:
- View bucket count and size
- Examine load factor
- Rehashing behavior

### Task 4: Custom Hash Function
Create unordered containers with custom types:
- Implement std::hash specialization
- Use custom hash functor
- Combine multiple fields

## Bonus Challenges
1. Implement a simple hash table from scratch
2. Compare performance of map vs unordered_map
3. Create a case-insensitive string hash

## Common Mistakes to Avoid
- Relying on iteration order (it's undefined!)
- Using unordered containers with unhashable types
- Not providing both hash AND equality for custom types
- Forgetting worst-case O(n) with poor hash

## When to Use
### std::unordered_set / std::unordered_map
✅ Fast lookups are critical  
✅ Order doesn't matter  
✅ Elements are hashable

### std::set / std::map (ordered)
✅ Need sorted iteration  
✅ Need range queries (lower_bound, upper_bound)  
✅ Small containers where log(n) is acceptable

## Performance Comparison
| Operation | map/set | unordered_map/set |
|-----------|---------|-------------------|
| Insert    | O(log n)| O(1) average     |
| Find      | O(log n)| O(1) average     |
| Erase     | O(log n)| O(1) average     |
| Iteration | Sorted  | Unordered        |
| Memory    | Lower   | Higher (buckets) |
