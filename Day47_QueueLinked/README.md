# Day 47: Queue using Linked List

## Learning Objectives
- Implement a queue using a linked list
- Compare linked list vs array queue implementation
- Understand optimal pointer placement for O(1) operations
- Learn when to prefer linked list queue

## Concepts Covered
- **Dynamic Size**: No fixed capacity limit
- **Two Pointers**: Front (for dequeue) and Rear (for enqueue)
- **Enqueue at Rear**: Add new nodes at tail
- **Dequeue at Front**: Remove nodes from head
- **Both O(1)**: With proper pointers, both operations are constant time

## Tasks

### Task 1: Node Structure
Create a QueueNode struct with:
- Integer data field
- Pointer to next node

### Task 2: QueueLinked Class
Implement the following methods:
- `enqueue(int value)` - Add node at rear
- `dequeue()` - Remove and return front node's value
- `front()` - Return front value without removing
- `rear()` - Return rear value without removing
- `isEmpty()` - Check if queue is empty
- `size()` - Return number of elements
- `display()` - Print queue contents

### Task 3: Ensure O(1) Operations
- Maintain both front and rear pointers
- Handle special case when queue has one element

## Bonus Challenges
1. Implement a queue that interleaves first half with second half
2. Reverse first K elements of queue
3. Implement a circular queue using linked list
4. Create a queue that sorts elements as they are inserted

## Common Mistakes to Avoid
- **Losing Rear Pointer**: Update rear when last element dequeued
- **Memory Leaks**: Delete nodes when dequeuing
- **Single Element Case**: When queue has one element, both front and rear point to it
- **Not Updating Both Pointers**: On first enqueue, set BOTH front and rear
- **Wrong End Operations**: Enqueue at rear, dequeue at front (not vice versa!)

## Implementation Comparison

| Feature | Array Queue | Linked List Queue |
|---------|-------------|-------------------|
| Memory | Pre-allocated | On-demand |
| Capacity | Fixed (circular) | Unlimited |
| Cache | Better locality | Scattered |
| Enqueue | O(1) | O(1) |
| Dequeue | O(1) | O(1) |
| Extra Space | Possibly wasted | Pointer overhead |

## Expected Output Example
```
Enqueue: 10, 20, 30, 40
Queue: Front -> 10 -> 20 -> 30 -> 40 <- Rear
Dequeue: 10
Queue after dequeue: Front -> 20 -> 30 -> 40 <- Rear
Front: 20, Rear: 40
```
