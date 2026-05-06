# Day 50: Hash Table Basics

## Learning Objectives
- Understand hash table fundamentals
- Implement a hash function
- Learn collision handling with chaining
- Explore load factor and rehashing concepts

## Concepts Covered
- **Hash Function**: Maps keys to array indices
- **Collision**: When two keys hash to same index
- **Chaining**: Use linked lists at each bucket to handle collisions
- **Load Factor**: ratio of elements to buckets (n/m)
- **Time Complexity**: Average O(1) for insert, search, delete

## Tasks

### Task 1: Hash Table with Chaining
Implement a hash table with these members:
- Array of linked list heads (buckets)
- Hash function
- Count of elements
- Number of buckets

### Task 2: Core Operations
Implement the following methods:
- `insert(int key, int value)` - Add or update key-value pair
- `remove(int key)` - Remove key-value pair
- `get(int key)` - Retrieve value for key
- `contains(int key)` - Check if key exists
- `isEmpty()` - Check if table is empty
- `size()` - Return number of elements

### Task 3: Hash Function
Implement a simple hash function:
- Division method: h(k) = k mod m
- Consider using prime number for m

## Bonus Challenges
1. Implement automatic resizing (rehashing)
2. Track and display load factor
3. Implement a string hash function
4. Compare performance with different table sizes

## Common Mistakes to Avoid
- **Negative Modulo**: Handle negative keys properly
- **Memory Leaks**: Delete nodes when removing
- **Not Handling Duplicates**: Update existing key, don't duplicate
- **Poor Hash Function**: Can lead to many collisions
- **Fixed Size Forever**: Consider rehashing when load factor is high

## Hash Function Quality
```
Good hash function properties:
1. Deterministic: Same key always produces same hash
2. Uniform Distribution: Keys spread evenly across buckets
3. Fast to compute: O(1) operation

Simple division method:
h(k) = k mod m

Better with prime m and avoiding m = 2^p
```

## Collision Resolution: Chaining
```
Bucket 0: -> [20, "John"] -> [40, "Jane"] -> nullptr
Bucket 1: -> [11, "Bob"] -> nullptr
Bucket 2: -> [22, "Alice"] -> [42, "Eve"] -> nullptr
Bucket 3: -> nullptr
Bucket 4: -> [14, "Charlie"] -> nullptr
```

## Load Factor
```
Load Factor α = n/m
Where:
  n = number of elements
  m = number of buckets

α < 1.0 is typically good
When α > 0.75, consider rehashing (doubling buckets)
```

## Expected Output Example
```
Insert: (10, 100), (22, 220), (31, 310), (4, 40)
Hash Table:
Bucket 0: (10, 100)
Bucket 1: (22, 220) -> (31, 310)
Bucket 2: empty
Bucket 3: empty
Bucket 4: (4, 40)

Get key 22: 220
Contains 31? Yes
Remove 22
Table after removal: ...
Load factor: 0.30
```
