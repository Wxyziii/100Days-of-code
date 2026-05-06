# Day 45: Stack using Linked List

## Learning Objectives
- Implement a stack using a linked list
- Compare linked list vs array implementation
- Understand dynamic memory advantages for stacks
- Learn when to choose each implementation

## Concepts Covered
- **Dynamic Size**: No fixed capacity limit
- **Node-Based Storage**: Each element is a node
- **Head as Top**: Push/pop at head for O(1) operations
- **Memory Overhead**: Extra pointer per element
- **No Overflow**: Stack grows as needed (until memory exhausted)

## Tasks

### Task 1: Node Structure
Create a StackNode struct with:
- Integer data field
- Pointer to next node

### Task 2: StackLinked Class
Implement the following methods:
- `push(int value)` - Add node at top (head)
- `pop()` - Remove and return top node's value
- `peek()` / `top()` - Return top value without removing
- `isEmpty()` - Check if stack is empty
- `size()` - Return number of elements
- `display()` - Print stack contents

### Task 3: Compare with Array Implementation
- Discuss memory usage differences
- Understand when each is preferable

## Bonus Challenges
1. Implement `reverse()` to reverse a string using your stack
2. Implement decimal to binary conversion using stack
3. Implement undo/redo functionality using two stacks
4. Implement tower of Hanoi solution display

## Common Mistakes to Avoid
- **Memory Leaks**: Delete nodes when popping
- **Lost Head Reference**: Always update head after push
- **Null Pointer Access**: Check isEmpty() before peek/pop
- **Forgetting Size Update**: Maintain accurate count
- **Not Using Head**: Don't traverse - use head as top!

## Implementation Comparison

| Feature | Array | Linked List |
|---------|-------|-------------|
| Memory | Fixed allocation | Dynamic allocation |
| Overflow | Possible | No (until system limit) |
| Cache | Better locality | Poorer locality |
| Resize | Expensive | Free (per operation) |
| Extra Space | None | Pointer per node |

## Expected Output Example
```
Push: A, B, C
Stack (top to bottom): C B A
Pop: C
Pop: B
Stack after pops: A
Converting 23 to binary: 10111
```
