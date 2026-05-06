# Day 70: STL Algorithms - sort, find, search, and more

## Learning Objectives
- Master common STL algorithms
- Understand algorithm categories
- Use algorithms with lambda expressions
- Know algorithm complexity guarantees

## Concepts Covered
1. **Non-Modifying Algorithms**
   - find, find_if, count, count_if
   - all_of, any_of, none_of
   - search, mismatch, equal

2. **Modifying Algorithms**
   - copy, copy_if, move
   - transform, replace, remove
   - fill, generate, swap

3. **Sorting Algorithms**
   - sort, stable_sort
   - partial_sort, nth_element
   - is_sorted

4. **Binary Search**
   - binary_search
   - lower_bound, upper_bound
   - equal_range

5. **Other Useful Algorithms**
   - min, max, minmax
   - accumulate, inner_product
   - unique, reverse, rotate

## Tasks

### Task 1: Non-Modifying Algorithms
Use algorithms that don't change containers:
- Find elements with find and find_if
- Count occurrences with count and count_if
- Check conditions with all_of, any_of, none_of

### Task 2: Modifying Algorithms
Use algorithms that modify containers:
- Transform elements
- Copy with conditions
- Remove and replace elements

### Task 3: Sorting and Ordering
Work with sorting algorithms:
- Sort with custom comparators
- Partial sorting
- Check if sorted

### Task 4: Binary Search Operations
Use binary search on sorted containers:
- Find elements efficiently
- Find ranges with lower/upper_bound
- Get all matches with equal_range

## Bonus Challenges
1. Implement a filter operation using copy_if
2. Use partition to split data
3. Implement a custom algorithm using iterators

## Common Mistakes to Avoid
- Using binary_search on unsorted data
- Forgetting that remove doesn't erase (use erase-remove idiom)
- Not using lambdas for complex predicates
- Using O(n) find on sorted data (use binary_search)

## Algorithm Complexity
| Algorithm      | Complexity  | Notes                    |
|----------------|-------------|--------------------------|
| find           | O(n)        | Linear search            |
| binary_search  | O(log n)    | Requires sorted          |
| sort           | O(n log n)  | Not stable               |
| stable_sort    | O(n log n)  | Preserves order          |
| nth_element    | O(n)        | Partial sort             |
| copy           | O(n)        | Linear                   |
| transform      | O(n)        | Linear                   |

## When to Use
### Linear Search (find, find_if)
✅ Small containers  
✅ Unsorted data  
✅ Need first occurrence

### Binary Search (binary_search, lower_bound)
✅ Large sorted containers  
✅ Frequent searches  
✅ Need O(log n) performance
