# Day 46: Queue using Array

## Learning Objectives
- Understand the Queue ADT (Abstract Data Type)
- Implement a queue using a circular array
- Learn FIFO (First In, First Out) principle
- Handle circular index wrapping

## Concepts Covered
- **FIFO Principle**: First element added is first to be removed
- **Queue Operations**: enqueue (add), dequeue (remove), front, rear
- **Circular Array**: Wrap around to reuse space
- **Front and Rear Pointers**: Track both ends of queue
- **Time Complexity**: O(1) for all basic operations

## Tasks

### Task 1: Queue Class with Circular Array
Implement a queue with these members:
- Fixed-size array to store elements
- Front index (points to first element)
- Rear index (points to last element)
- Current count of elements
- Maximum capacity

### Task 2: Core Operations
Implement the following methods:
- `enqueue(int value)` - Add element at rear
- `dequeue()` - Remove and return front element
- `front()` - Return front element without removing
- `rear()` - Return rear element without removing
- `isEmpty()` - Check if queue is empty
- `isFull()` - Check if queue is at capacity
- `size()` - Return number of elements

### Task 3: Circular Index Management
- Implement proper index wrapping using modulo
- Handle the full vs empty condition

## Bonus Challenges
1. Implement a queue that dynamically resizes
2. Simulate a print job queue
3. Implement level-order tree traversal (conceptual)
4. Generate binary numbers 1 to n using queue

## Common Mistakes to Avoid
- **Circular Wrap Failure**: Always use modulo for next index
- **Full vs Empty Confusion**: Track count or use sentinel
- **Off-by-One in Modulo**: Check your formula carefully
- **Forgetting to Update Both Pointers**: Update front AND rear properly
- **Not Handling Empty Queue**: Check before dequeue/front

## Circular Array Concept
```
Initial: [_, _, _, _, _]  front=-1, rear=-1

After enqueue(10, 20, 30):
[10, 20, 30, _, _]  front=0, rear=2

After dequeue():
[_, 20, 30, _, _]  front=1, rear=2

After enqueue(40, 50, 60):
[60, 20, 30, 40, 50]  front=1, rear=0 (wrapped!)
```

## Expected Output Example
```
Enqueue: 10, 20, 30
Queue: Front [10, 20, 30] Rear
Front element: 10
Dequeue: 10
Queue after dequeue: Front [20, 30] Rear
```
