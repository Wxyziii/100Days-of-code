# Day 51: Hash Table - Collision Handling

## Learning Objectives
- Understand why collisions occur in hash tables
- Implement chaining (separate chaining) collision resolution
- Implement open addressing with linear probing
- Compare performance characteristics of different collision handling methods
- Analyze load factor impact on hash table performance

## Concepts

### Why Collisions Happen
When two different keys produce the same hash value (index), a **collision** occurs. This is inevitable when the number of possible keys exceeds the table size.

### Collision Resolution Strategies

#### 1. Chaining (Separate Chaining)
Each bucket contains a linked list of all elements that hash to that index.

```
Index 0: → [key1, val1] → [key5, val5] → nullptr
Index 1: → [key2, val2] → nullptr
Index 2: → nullptr
Index 3: → [key3, val3] → [key7, val7] → [key9, val9] → nullptr
```

**Advantages:**
- Simple to implement
- Never "fills up" - can always add more elements
- Deletion is straightforward

**Disadvantages:**
- Extra memory for pointers
- Cache-unfriendly (linked list traversal)

#### 2. Open Addressing - Linear Probing
When a collision occurs, search for the next available slot linearly.

```
hash(key) = index
If table[index] is occupied:
    Try table[(index + 1) % size]
    Try table[(index + 2) % size]
    ... and so on until empty slot found
```

**Advantages:**
- Cache-friendly (sequential memory access)
- No extra memory for pointers

**Disadvantages:**
- Primary clustering: long runs of occupied slots
- Deletion is complex (requires tombstones)
- Performance degrades as table fills up

### Load Factor
```
α (alpha) = n / m
where n = number of elements, m = table size
```

- For chaining: α can exceed 1.0
- For open addressing: α must be < 1.0 (typically keep α < 0.7)

### Rehashing
When load factor exceeds threshold:
1. Create new table (typically 2x size)
2. Recompute hash for all existing elements
3. Insert into new table

## Tasks

### Task 1: Implement Chaining Hash Table
Create a hash table that uses linked lists for collision resolution:
- `insert(key, value)` - Add or update key-value pair
- `get(key)` - Retrieve value by key
- `remove(key)` - Delete key-value pair
- `contains(key)` - Check if key exists

### Task 2: Implement Linear Probing Hash Table
Create a hash table using linear probing:
- Handle insertion with probing
- Handle search with probing
- Handle deletion using tombstones (marked deleted slots)

### Task 3: Implement Rehashing
Add automatic resizing when load factor exceeds 0.7:
- Track current load factor
- Trigger rehash when threshold exceeded
- Properly migrate all elements

### Task 4: Performance Analysis
- Count average probes for successful/unsuccessful searches
- Compare chaining vs linear probing performance
- Test with different load factors

## Example Usage

```cpp
// Chaining Hash Table
ChainingHashTable<std::string, int> chainTable(10);
chainTable.insert("apple", 5);
chainTable.insert("banana", 3);  // Different bucket
chainTable.insert("apricot", 7); // Same bucket as "apple" (collision)

std::cout << chainTable.get("apple") << std::endl;  // 5
std::cout << chainTable.get("apricot") << std::endl; // 7

// Linear Probing Hash Table
LinearProbingHashTable<std::string, int> probeTable(10);
probeTable.insert("cat", 1);
probeTable.insert("dog", 2);
probeTable.remove("cat");
probeTable.insert("cow", 3);  // May reuse tombstone slot
```

## Bonus Challenges

1. **Quadratic Probing**: Implement open addressing with quadratic probing
   - Probe sequence: h(k), h(k)+1², h(k)+2², h(k)+3², ...
   
2. **Double Hashing**: Use a second hash function for probe step size
   - Probe sequence: h1(k), h1(k)+h2(k), h1(k)+2*h2(k), ...

3. **Robin Hood Hashing**: Steal from the rich (short probe distance) to give to the poor (long probe distance)

4. **Cuckoo Hashing**: Use two hash functions and two tables

## Common Mistakes

1. **Forgetting to handle tombstones in search**: Must continue past tombstones when searching

2. **Infinite loop in linear probing**: Always check if table is full before probing

3. **Wrong rehash timing**: Rehash before table is completely full

4. **Not updating size on delete**: Track active elements vs total slots

5. **Modifying table during iteration**: Can cause undefined behavior

## Performance Comparison

| Operation | Chaining (avg) | Linear Probing (avg) |
|-----------|---------------|---------------------|
| Insert    | O(1)          | O(1/(1-α))          |
| Search    | O(1 + α)      | O(1/(1-α))          |
| Delete    | O(1 + α)      | O(1/(1-α))          |

Where α is the load factor. As α approaches 1, linear probing becomes very slow.

## Files Structure
```
Day51_HashTable2/
├── CMakeLists.txt
├── README.md
├── include/
│   └── HashTable.h
└── src/
    └── main.cpp
```
