# Day 42: Doubly Linked List

## Learning Objectives
- Understand bidirectional linking between nodes
- Implement a doubly linked list with prev and next pointers
- Learn advantages of backward traversal
- Master efficient deletion with direct node access

## Concepts Covered
- **Doubly Linked Node**: Data + next pointer + prev pointer
- **Bidirectional Traversal**: Move forward and backward
- **Head and Tail Pointers**: Quick access to both ends
- **Efficient Deletion**: O(1) if node reference is given
- **Memory Trade-off**: Extra pointer per node for flexibility

## Tasks

### Task 1: Node Structure
Create a Node struct with:
- Integer data field
- Pointer to next node
- Pointer to previous node

### Task 2: DoublyLinkedList Class
Implement the following methods:
- `insertAtHead(int value)` - Add node at beginning
- `insertAtTail(int value)` - Add node at end
- `insertAt(int index, int value)` - Add node at position
- `insertAfter(Node* node, int value)` - Add after given node
- `deleteAtHead()` - Remove first node
- `deleteAtTail()` - Remove last node (now O(1)!)
- `deleteNode(Node* node)` - Remove specific node (O(1))
- `deleteValue(int value)` - Remove first occurrence
- `displayForward()` - Print head to tail
- `displayBackward()` - Print tail to head
- `size()` - Return number of elements
- `isEmpty()` - Check if list is empty

### Task 3: Test Bidirectional Operations
- Demonstrate forward and backward traversal
- Show O(1) tail operations

## Bonus Challenges
1. Implement a method to swap two nodes (not just values)
2. Implement `insertSorted(int value)` for sorted list
3. Implement iterator-like traversal with `next()` and `prev()`
4. Create a `split()` method to divide list at position

## Common Mistakes to Avoid
- **Forgetting to Update prev**: Both next AND prev must be updated
- **Null Check on Both Ends**: Check both head and tail for edge cases
- **Incorrect Pointer Order**: Update new node's pointers before breaking links
- **Memory Leaks**: Delete nodes properly when removing
- **Dangling Pointers**: Set deleted node's pointers to nullptr

## Expected Output Example
```
Forward:  10 <-> 20 <-> 30 <-> 40
Backward: 40 <-> 30 <-> 20 <-> 10
After deleting tail: 10 <-> 20 <-> 30
After deleting head: 20 <-> 30
Size: 2
```
