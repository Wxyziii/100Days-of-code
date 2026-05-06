# Day 43: Circular Linked List

## Learning Objectives
- Understand circular linking concepts
- Implement both singly and doubly circular linked lists
- Learn applications of circular structures
- Master traversal without null termination

## Concepts Covered
- **Circular Structure**: Last node points back to first
- **No Null Termination**: Traverse indefinitely (be careful!)
- **Tail Pointer Advantage**: With tail, head access is O(1)
- **Applications**: Round-robin scheduling, music playlists, game turns
- **Traversal Condition**: Stop when you return to starting point

## Tasks

### Task 1: Node Structure
Create a Node struct for circular linked list:
- Integer data field
- Pointer to next node

### Task 2: CircularLinkedList Class
Implement the following methods:
- `insertAtHead(int value)` - Add node at beginning
- `insertAtTail(int value)` - Add node at end
- `insertAfter(int afterValue, int value)` - Insert after specific value
- `deleteAtHead()` - Remove first node
- `deleteAtTail()` - Remove last node
- `deleteValue(int value)` - Remove first occurrence
- `search(int value)` - Find node with value
- `display()` - Print all elements (show circular nature)
- `size()` - Return number of elements
- `isEmpty()` - Check if list is empty

### Task 3: Traversal Implementation
- Implement proper termination condition
- Avoid infinite loops!

## Bonus Challenges
1. Implement `splitList()` to split into two circular lists
2. Solve Josephus Problem using circular list
3. Implement circular doubly linked list
4. Create a round-robin iterator

## Common Mistakes to Avoid
- **Infinite Loops**: Always have a termination condition
- **Single Node Edge Case**: Single node's next points to itself
- **Forgetting Circular Update**: New nodes must maintain circular property
- **Wrong Traversal Condition**: Use `do-while` or track starting point
- **Null Checks**: Head can be null, but last->next never is (if list exists)

## Expected Output Example
```
Circular List: 10 -> 20 -> 30 -> 40 -> (back to 10)
After inserting 25 after 20: 10 -> 20 -> 25 -> 30 -> 40 -> (back to 10)
After deleting head: 20 -> 25 -> 30 -> 40 -> (back to 20)
Size: 4
```
