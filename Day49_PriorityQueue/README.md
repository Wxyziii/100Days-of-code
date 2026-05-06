# Day 49: Priority Queue using Heap

## Learning Objectives
- Understand Priority Queue ADT
- Implement a binary heap data structure
- Learn heap property (max-heap and min-heap)
- Master heapify operations (bubble up, bubble down)

## Concepts Covered
- **Priority Queue**: Elements have priority, highest priority served first
- **Binary Heap**: Complete binary tree stored in array
- **Heap Property**: Parent >= children (max-heap) or Parent <= children (min-heap)
- **Array Representation**: For node at index i:
  - Parent: (i - 1) / 2
  - Left child: 2 * i + 1
  - Right child: 2 * i + 2
- **Time Complexity**: Insert O(log n), Extract O(log n), Peek O(1)

## Tasks

### Task 1: Binary Heap Class
Implement a max-heap with these members:
- Dynamic array to store elements
- Current size
- Capacity

### Task 2: Core Operations
Implement the following methods:
- `insert(int value)` - Add element maintaining heap property
- `extractMax()` - Remove and return maximum element
- `getMax()` / `peek()` - Return maximum without removing
- `isEmpty()` - Check if heap is empty
- `size()` - Return number of elements

### Task 3: Helper Operations
Implement internal helper methods:
- `bubbleUp(int index)` - Restore heap after insertion
- `bubbleDown(int index)` - Restore heap after extraction
- `heapify(int index)` - Same as bubbleDown

## Bonus Challenges
1. Implement `heapSort()` using your heap
2. Implement a min-heap version
3. Implement `changeKey(int index, int newValue)` 
4. Build heap from array in O(n) time

## Common Mistakes to Avoid
- **Wrong Index Calculation**: Double-check parent/child formulas
- **Forgetting Complete Tree**: Always insert at end first
- **Wrong Comparison Direction**: Max-heap uses >, min-heap uses <
- **Not Swapping Correctly**: Swap with LARGEST child in max-heap
- **Index Out of Bounds**: Check array bounds in bubbleDown

## Heap Visualization
```
Max-Heap Array: [50, 30, 40, 10, 20, 35, 15]

Tree representation:
         50
       /    \
     30      40
    /  \    /  \
   10  20  35  15

Index:  0   1   2   3   4   5   6
Value: 50  30  40  10  20  35  15
```

## Expected Output Example
```
Insert: 10, 20, 15, 30, 5
Heap: 30 20 15 10 5 
Max element: 30
Extract max: 30
Heap after extract: 20 10 15 5 
```
