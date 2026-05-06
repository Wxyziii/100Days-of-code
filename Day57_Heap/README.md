# Day 57: Heap Data Structure

## Learning Objectives
- Understand heap property (min-heap and max-heap)
- Implement heap using an array
- Master heapify operations (bubble up, bubble down)
- Implement heap operations: insert, extractMin/Max, peek
- Use heap for priority queue implementation

## Concepts

### What is a Heap?

A **heap** is a complete binary tree that satisfies the **heap property**:

**Max-Heap**: Parent ≥ Children (largest element at root)
**Min-Heap**: Parent ≤ Children (smallest element at root)

```
Max-Heap:              Min-Heap:
      90                     10
     /  \                   /  \
    70   80               20    30
   / \   /               / \   /
  50 60 40             50  60 40
```

### Complete Binary Tree Property

A heap is always a **complete binary tree**:
- All levels are fully filled except possibly the last
- Last level is filled from left to right

This allows efficient **array representation**:

```
Max-Heap:
      90
     /  \
    70   80
   / \
  50 60

Array: [90, 70, 80, 50, 60]
Index:   0   1   2   3   4
```

### Array Index Relationships

For a node at index `i`:
- **Parent**: `(i - 1) / 2`
- **Left child**: `2 * i + 1`
- **Right child**: `2 * i + 2`

```
Index:    0   1   2   3   4   5   6
Array: [ 90, 70, 80, 50, 60, 40, 30 ]

For index 1 (value 70):
- Parent: (1-1)/2 = 0 → 90 ✓
- Left child: 2*1+1 = 3 → 50 ✓
- Right child: 2*1+2 = 4 → 60 ✓
```

### Heap Operations

#### Insert (Push)
1. Add element at the end (maintain complete tree)
2. **Bubble up**: Compare with parent, swap if heap property violated
3. Repeat until heap property restored

```
Insert 85 into max-heap:

Step 1: Add at end        Step 2: Bubble up
      90                        90
     /  \                      /  \
    70   80                   85   80
   / \   /                   / \   /
  50 60 85                  50 60 70

85 > 70, so swap with parent
```

#### Extract Max/Min (Pop)
1. Remove root (the max/min element)
2. Move last element to root
3. **Bubble down**: Compare with children, swap with larger/smaller child
4. Repeat until heap property restored

```
Extract max from:
      90                  60                   80
     /  \                /  \                 /  \
    80   70     →      80   70      →       60   70
   / \                / \                  /
  50 60              50                   50

Step 1: Replace 90   Step 2: Bubble down
with last (60)       60 < 80, swap with 80
```

### Heapify

**Heapify** converts an arbitrary array into a heap.

**Build Heap Algorithm**:
1. Start from last non-leaf node (index `n/2 - 1`)
2. Call bubble-down (siftDown) on each node going up to root
3. Time complexity: O(n) - not O(n log n)!

```cpp
void buildHeap(vector<int>& arr) {
    int n = arr.size();
    // Start from last non-leaf node
    for (int i = n/2 - 1; i >= 0; i--) {
        siftDown(arr, i, n);
    }
}
```

## Tasks

### Task 1: Implement MaxHeap Class
Create a max-heap with array representation:
- `insert(value)` - Add element and bubble up
- `extractMax()` - Remove and return max element
- `peek()` - Return max without removing
- `size()` and `isEmpty()`

### Task 2: Implement Bubble Up (Sift Up)
Move a newly inserted element up to restore heap property:
```cpp
void bubbleUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index] <= heap[parent]) break;
        swap(heap[index], heap[parent]);
        index = parent;
    }
}
```

### Task 3: Implement Bubble Down (Sift Down)
Move root down to restore heap property after extraction:
```cpp
void bubbleDown(int index) {
    int size = heap.size();
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < size && heap[left] > heap[largest])
            largest = left;
        if (right < size && heap[right] > heap[largest])
            largest = right;
            
        if (largest == index) break;
        
        swap(heap[index], heap[largest]);
        index = largest;
    }
}
```

### Task 4: Implement MinHeap
Create a min-heap by reversing the comparison operators.

### Task 5: Implement Heapify
Build a heap from an unsorted array in O(n) time.

## Example Usage

```cpp
MaxHeap<int> maxHeap;

maxHeap.insert(40);
maxHeap.insert(70);
maxHeap.insert(50);
maxHeap.insert(90);
maxHeap.insert(60);

// Heap: [90, 70, 50, 40, 60]
//       90
//      /  \
//     70   50
//    / \
//   40 60

std::cout << maxHeap.peek() << std::endl;       // 90
std::cout << maxHeap.extractMax() << std::endl; // 90
std::cout << maxHeap.extractMax() << std::endl; // 70
std::cout << maxHeap.peek() << std::endl;       // 60

// MinHeap example
MinHeap<int> minHeap;
minHeap.insert(40);
minHeap.insert(70);
minHeap.insert(50);
minHeap.insert(10);

std::cout << minHeap.extractMin() << std::endl; // 10
std::cout << minHeap.extractMin() << std::endl; // 40
```

## Heap Sort

Heaps enable efficient sorting:

```cpp
void heapSort(vector<int>& arr) {
    // Build max-heap
    buildMaxHeap(arr);
    
    // Extract elements one by one
    for (int i = arr.size() - 1; i > 0; i--) {
        swap(arr[0], arr[i]);  // Move max to end
        heapify(arr, 0, i);     // Restore heap property
    }
}
```

Time: O(n log n), Space: O(1)

## Bonus Challenges

1. **Decrease/Increase Key**: Modify a key and restore heap property

2. **Merge Heaps**: Combine two heaps efficiently

3. **K-th Largest Element**: Find kth largest using a min-heap of size k

4. **Median Finder**: Use two heaps (max-heap and min-heap) to find running median

5. **Priority Queue**: Implement with custom comparator support

## Common Mistakes

1. **Off-by-one in index calculations**:
   ```cpp
   // For 0-indexed array:
   int parent = (i - 1) / 2;
   int left = 2 * i + 1;
   int right = 2 * i + 2;
   ```

2. **Forgetting bounds check for children**:
   ```cpp
   // Must check if child exists before comparing
   if (left < size && heap[left] > heap[largest])
   ```

3. **Wrong comparison for min vs max heap**:
   - Max-heap: parent > children
   - Min-heap: parent < children

4. **Not handling empty heap**:
   ```cpp
   T extractMax() {
       if (isEmpty()) throw std::runtime_error("Heap is empty");
       // ...
   }
   ```

5. **Inefficient heapify**: Building heap should be O(n), not O(n log n)
   - Start from bottom-up, not top-down

## Complexity Analysis

| Operation | Time Complexity |
|-----------|----------------|
| Insert | O(log n) |
| Extract Max/Min | O(log n) |
| Peek | O(1) |
| Build Heap | O(n) |
| Heap Sort | O(n log n) |

Space: O(n) for the array representation

## When to Use Heaps

- **Priority queues**: Tasks with priorities
- **Scheduling algorithms**: Process scheduling
- **Finding k largest/smallest**: Maintain heap of size k
- **Merge k sorted lists**: Use min-heap
- **Graph algorithms**: Dijkstra's, Prim's (with priority queue)

## Files Structure
```
Day57_Heap/
├── CMakeLists.txt
├── README.md
├── include/
│   └── Heap.h
└── src/
    └── main.cpp
```
