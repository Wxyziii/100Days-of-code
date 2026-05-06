# Day 67: std::stack & std::queue - Container Adapters

## Learning Objectives
- Understand container adapters concept
- Master std::stack (LIFO) operations
- Master std::queue (FIFO) operations
- Learn std::priority_queue usage
- Know when to use each adapter

## Concepts Covered
1. **Container Adapters**
   - Wrappers around sequence containers
   - Provide restricted interface
   - Default underlying: deque

2. **std::stack (LIFO)**
   - push() - add to top
   - pop() - remove from top
   - top() - access top element
   - empty(), size()

3. **std::queue (FIFO)**
   - push() - add to back
   - pop() - remove from front
   - front() - access first element
   - back() - access last element
   - empty(), size()

4. **std::priority_queue**
   - Largest element always on top
   - push(), pop(), top()
   - Custom comparator for ordering

## Tasks

### Task 1: Stack Operations
Use stack for:
- Expression evaluation (simple calculator)
- Balanced parentheses check
- Reverse a string

### Task 2: Queue Operations
Use queue for:
- Breadth-first processing
- Task scheduling simulation
- Print queue management

### Task 3: Priority Queue
Use priority_queue for:
- Process scheduling by priority
- Top K elements problem
- Merge K sorted lists concept

### Task 4: Choose Underlying Container
Demonstrate different backing containers:
- stack with vector
- queue with list
- Compare when each is beneficial

## Bonus Challenges
1. Implement a min-heap priority queue
2. Create a stack that tracks minimum element in O(1)
3. Implement queue using two stacks

## Common Mistakes to Avoid
- Calling top()/front() on empty container (undefined behavior)
- Forgetting pop() doesn't return the removed element
- Using wrong adapter for the problem (LIFO vs FIFO)
- Not checking empty() before accessing elements

## When to Use
### std::stack
✅ Need LIFO (Last In, First Out)  
✅ Undo/redo operations  
✅ Expression parsing  
✅ DFS algorithms

### std::queue
✅ Need FIFO (First In, First Out)  
✅ BFS algorithms  
✅ Task scheduling  
✅ Buffer management

### std::priority_queue
✅ Need highest/lowest priority element  
✅ Dijkstra's algorithm  
✅ Top K problems  
✅ Event scheduling by time
