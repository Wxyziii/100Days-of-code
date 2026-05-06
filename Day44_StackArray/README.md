# Day 44: Stack using Array

## Learning Objectives
- Understand the Stack ADT (Abstract Data Type)
- Implement a stack using a fixed-size array
- Learn LIFO (Last In, First Out) principle
- Handle stack overflow and underflow conditions

## Concepts Covered
- **LIFO Principle**: Last element added is first to be removed
- **Stack Operations**: push, pop, peek/top
- **Top Pointer**: Tracks the topmost element
- **Fixed Capacity**: Array-based stack has size limit
- **Time Complexity**: O(1) for all basic operations

## Tasks

### Task 1: Stack Class with Array
Implement a stack with these members:
- Fixed-size array to store elements
- Top index variable (-1 when empty)
- Maximum capacity constant

### Task 2: Core Operations
Implement the following methods:
- `push(int value)` - Add element to top
- `pop()` - Remove and return top element
- `peek()` / `top()` - Return top element without removing
- `isEmpty()` - Check if stack is empty
- `isFull()` - Check if stack is at capacity
- `size()` - Return number of elements

### Task 3: Error Handling
- Handle stack overflow (push when full)
- Handle stack underflow (pop when empty)

## Bonus Challenges
1. Implement `getMin()` in O(1) time using auxiliary stack
2. Implement a dynamic array that grows when full
3. Check balanced parentheses using stack
4. Evaluate postfix expression using stack

## Common Mistakes to Avoid
- **Off-by-One Errors**: Top starts at -1, not 0
- **No Overflow Check**: Always check before push
- **No Underflow Check**: Always check before pop
- **Accessing Empty Stack**: Check isEmpty() before peek
- **Index Confusion**: Remember top points to actual top, not next position

## Expected Output Example
```
Push 10, 20, 30
Stack (top to bottom): 30 20 10
Top element: 30
Stack size: 3
Pop: 30
Stack after pop: 20 10
Is empty: No
Is full: No
```
