# Day 48: Double-Ended Queue (Deque)

## Learning Objectives
- Understand the Deque ADT (Double-Ended Queue)
- Implement insertions and deletions at both ends
- Learn how deque generalizes stack and queue
- Explore various deque implementations

## Concepts Covered
- **Double-Ended**: Insert/delete at both front and rear
- **Generalization**: Can be used as stack OR queue
- **Circular Array**: Efficient array-based implementation
- **Doubly Linked List**: Natural linked implementation
- **Time Complexity**: O(1) for all four operations

## Tasks

### Task 1: Deque Class
Implement a deque with these capabilities:
- Insert at front and rear
- Delete from front and rear
- Access front and rear elements

### Task 2: Core Operations
Implement the following methods:
- `insertFront(int value)` - Add at front
- `insertRear(int value)` - Add at rear
- `deleteFront()` - Remove from front
- `deleteRear()` - Remove from rear
- `getFront()` - Return front element
- `getRear()` - Return rear element
- `isEmpty()` - Check if deque is empty
- `isFull()` - Check if deque is at capacity
- `size()` - Return number of elements

### Task 3: Use as Stack and Queue
- Demonstrate using deque as a stack
- Demonstrate using deque as a queue

## Bonus Challenges
1. Implement sliding window maximum using deque
2. Implement an input-restricted deque
3. Implement an output-restricted deque
4. Solve the maximum of all subarrays problem

## Common Mistakes to Avoid
- **Circular Index Math**: Both front and rear move both ways
- **Front Decrement Wrap**: front = (front - 1 + capacity) % capacity
- **Full vs Empty**: With circular array, these look similar
- **Forgetting Edge Cases**: Single element, empty deque
- **Wrong Direction**: Insert front moves front backward, insert rear moves rear forward

## Deque Variants

| Type | Front Insert | Front Delete | Rear Insert | Rear Delete |
|------|--------------|--------------|-------------|-------------|
| Standard Deque | ✓ | ✓ | ✓ | ✓ |
| Input-Restricted | ✗ | ✓ | ✓ | ✓ |
| Output-Restricted | ✓ | ✓ | ✓ | ✗ |
| Stack | ✓ | ✓ | ✗ | ✗ |
| Queue | ✗ | ✓ | ✓ | ✗ |

## Circular Array Index Movement
```
Insert at front: front = (front - 1 + capacity) % capacity
Insert at rear:  rear = (rear + 1) % capacity
Delete at front: front = (front + 1) % capacity
Delete at rear:  rear = (rear - 1 + capacity) % capacity
```

## Expected Output Example
```
Insert front: 20, 10
Insert rear: 30, 40
Deque: 10 20 30 40
Front: 10, Rear: 40
Delete front: 10
Delete rear: 40
Deque: 20 30
```
