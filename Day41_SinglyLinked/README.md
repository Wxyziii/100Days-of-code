# Day 41: Singly Linked List

## Learning Objectives
- Understand the concept of linked data structures
- Implement a singly linked list from scratch
- Learn dynamic memory allocation for nodes
- Master pointer manipulation for list operations

## Concepts Covered
- **Node Structure**: Data + pointer to next node
- **Head Pointer**: Entry point to the list
- **Traversal**: Moving through nodes sequentially
- **Dynamic Memory**: Creating/deleting nodes at runtime
- **Time Complexity**: O(1) insertion at head, O(n) search

## Tasks

### Task 1: Node Structure
Create a Node struct with:
- Integer data field
- Pointer to next node

### Task 2: SinglyLinkedList Class
Implement the following methods:
- `insertAtHead(int value)` - Add node at beginning
- `insertAtTail(int value)` - Add node at end
- `insertAt(int index, int value)` - Add node at position
- `deleteAtHead()` - Remove first node
- `deleteAtTail()` - Remove last node
- `deleteValue(int value)` - Remove first occurrence
- `search(int value)` - Find node with value
- `display()` - Print all elements
- `size()` - Return number of elements
- `isEmpty()` - Check if list is empty

### Task 3: Test Your Implementation
- Create a list and perform various operations
- Test edge cases (empty list, single element)

## Bonus Challenges
1. Implement `reverse()` to reverse the list in-place
2. Implement `getNth(int n)` to get nth node from end
3. Detect if the list has a cycle
4. Find the middle element in one pass

## Common Mistakes to Avoid
- **Memory Leaks**: Always delete nodes when removing
- **Null Pointer Access**: Check for nullptr before dereferencing
- **Lost References**: Update pointers in correct order
- **Off-by-One Errors**: Be careful with index calculations
- **Forgetting Edge Cases**: Empty list, single element operations

## Expected Output Example
```
Inserting 10 at head: 10
Inserting 20 at head: 20 -> 10
Inserting 30 at tail: 20 -> 10 -> 30
Inserting 25 at index 2: 20 -> 10 -> 25 -> 30
Deleting at head: 10 -> 25 -> 30
Size: 3
Search 25: Found at index 1
```
