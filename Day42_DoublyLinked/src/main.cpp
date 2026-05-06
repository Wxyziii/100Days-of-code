#include "DoublyLinkedList.h"
#include <iostream>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
DoublyLinkedList::DoublyLinkedList() {
    // TODO: Initialize head and tail to nullptr
    // TODO: Initialize count to 0
}

// =============================================================================
// Destructor
// =============================================================================
DoublyLinkedList::~DoublyLinkedList() {
    // TODO: Delete all nodes to prevent memory leaks
}

// =============================================================================
// Insert at Head - O(1)
// =============================================================================
void DoublyLinkedList::insertAtHead(int value) {
    // TODO: Create a new node
    // TODO: If list is empty, set both head and tail to new node
    // TODO: Otherwise:
    //       - Set new node's next to current head
    //       - Set current head's prev to new node
    //       - Update head to new node
    // TODO: Increment count
}

// =============================================================================
// Insert at Tail - O(1)
// =============================================================================
void DoublyLinkedList::insertAtTail(int value) {
    // TODO: Create a new node
    // TODO: If list is empty, set both head and tail to new node
    // TODO: Otherwise:
    //       - Set new node's prev to current tail
    //       - Set current tail's next to new node
    //       - Update tail to new node
    // TODO: Increment count
}

// =============================================================================
// Insert at Index - O(n)
// =============================================================================
bool DoublyLinkedList::insertAt(int index, int value) {
    // TODO: Validate index (0 to count)
    // TODO: If index is 0, use insertAtHead
    // TODO: If index is count, use insertAtTail
    // TODO: Otherwise:
    //       - Find node at (index - 1)
    //       - Create new node
    //       - Update all four pointers correctly
    // TODO: Return true on success, false on failure
    return false;
}

// =============================================================================
// Insert After Node - O(1)
// =============================================================================
bool DoublyLinkedList::insertAfter(DNode* node, int value) {
    // TODO: Check if node is valid (not nullptr)
    // TODO: Create new node
    // TODO: If node is tail, update tail pointer
    // TODO: Update all necessary pointers:
    //       - new->next = node->next
    //       - new->prev = node
    //       - if (node->next) node->next->prev = new
    //       - node->next = new
    // TODO: Increment count
    return false;
}

// =============================================================================
// Insert Before Node - O(1)
// =============================================================================
bool DoublyLinkedList::insertBefore(DNode* node, int value) {
    // TODO: Check if node is valid
    // TODO: Create new node
    // TODO: If node is head, update head pointer
    // TODO: Update all necessary pointers
    // TODO: Increment count
    return false;
}

// =============================================================================
// Delete at Head - O(1)
// =============================================================================
bool DoublyLinkedList::deleteAtHead() {
    // TODO: Check if list is empty
    // TODO: Store head in temp pointer
    // TODO: Move head to head->next
    // TODO: If new head exists, set its prev to nullptr
    // TODO: If list becomes empty, set tail to nullptr
    // TODO: Delete old head
    // TODO: Decrement count
    return false;
}

// =============================================================================
// Delete at Tail - O(1) - Advantage of doubly linked list!
// =============================================================================
bool DoublyLinkedList::deleteAtTail() {
    // TODO: Check if list is empty
    // TODO: Store tail in temp pointer
    // TODO: Move tail to tail->prev
    // TODO: If new tail exists, set its next to nullptr
    // TODO: If list becomes empty, set head to nullptr
    // TODO: Delete old tail
    // TODO: Decrement count
    return false;
}

// =============================================================================
// Delete Specific Node - O(1) - Another advantage!
// =============================================================================
bool DoublyLinkedList::deleteNode(DNode* node) {
    // TODO: Check if node is valid
    // TODO: If node is head, use deleteAtHead
    // TODO: If node is tail, use deleteAtTail
    // TODO: Otherwise, update surrounding nodes:
    //       - node->prev->next = node->next
    //       - node->next->prev = node->prev
    // TODO: Delete the node
    // TODO: Decrement count
    return false;
}

// =============================================================================
// Delete by Value - O(n)
// =============================================================================
bool DoublyLinkedList::deleteValue(int value) {
    // TODO: Find the node containing the value
    // TODO: If found, use deleteNode to remove it
    // TODO: Return true if deleted, false if not found
    return false;
}

// =============================================================================
// Get Head - O(1)
// =============================================================================
DNode* DoublyLinkedList::getHead() const {
    // TODO: Return head pointer
    return nullptr;
}

// =============================================================================
// Get Tail - O(1)
// =============================================================================
DNode* DoublyLinkedList::getTail() const {
    // TODO: Return tail pointer
    return nullptr;
}

// =============================================================================
// Get Node at Index - O(n)
// =============================================================================
DNode* DoublyLinkedList::getNodeAt(int index) const {
    // TODO: Validate index
    // TODO: Optimize: if index < count/2, start from head
    //                 otherwise, start from tail
    // TODO: Return the node at given index
    return nullptr;
}

// =============================================================================
// Search - O(n)
// =============================================================================
int DoublyLinkedList::search(int value) const {
    // TODO: Traverse and find the value
    // TODO: Return index if found, -1 otherwise
    return -1;
}

// =============================================================================
// Display Forward - O(n)
// =============================================================================
void DoublyLinkedList::displayForward() const {
    // TODO: Traverse from head to tail
    // TODO: Print format: "10 <-> 20 <-> 30 <-> nullptr"
    // TODO: Handle empty list case
}

// =============================================================================
// Display Backward - O(n)
// =============================================================================
void DoublyLinkedList::displayBackward() const {
    // TODO: Traverse from tail to head
    // TODO: Print format: "30 <-> 20 <-> 10 <-> nullptr"
    // TODO: Handle empty list case
}

// =============================================================================
// Size - O(1)
// =============================================================================
int DoublyLinkedList::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool DoublyLinkedList::isEmpty() const {
    // TODO: Return true if empty
    return true;
}

// =============================================================================
// Clear - O(n)
// =============================================================================
void DoublyLinkedList::clear() {
    // TODO: Delete all nodes
    // TODO: Reset head, tail to nullptr and count to 0
}

// =============================================================================
// BONUS: Reverse - O(n)
// =============================================================================
void DoublyLinkedList::reverse() {
    // TODO: Swap prev and next pointers for each node
    // TODO: Swap head and tail pointers
    // Hint: This is simpler than singly linked list!
}

// =============================================================================
// BONUS: Swap Nodes - O(1) if nodes given
// =============================================================================
void DoublyLinkedList::swapNodes(DNode* node1, DNode* node2) {
    // TODO: Handle edge cases (null, same node, adjacent nodes)
    // TODO: Update all affected pointers
    // TODO: Update head/tail if necessary
    // Note: This is complex - swap the actual nodes, not just values
}

// =============================================================================
// BONUS: Insert Sorted - O(n)
// =============================================================================
void DoublyLinkedList::insertSorted(int value) {
    // TODO: Assume list is already sorted in ascending order
    // TODO: Find correct position and insert
    // TODO: Handle empty list and edge cases
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 42: Doubly Linked List =====" << endl << endl;
    
    DoublyLinkedList list;
    
    // Test basic insertions
    cout << "--- Insert Operations ---" << endl;
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.insertAtHead(10);
    list.insertAtTail(40);
    
    cout << "Forward:  ";
    list.displayForward();
    cout << "Backward: ";
    list.displayBackward();
    cout << "Size: " << list.size() << endl << endl;
    
    // Test insertAt
    cout << "--- Insert at Index ---" << endl;
    list.insertAt(2, 25);
    cout << "After inserting 25 at index 2: ";
    list.displayForward();
    cout << endl;
    
    // Test O(1) tail deletion (advantage over singly linked!)
    cout << "--- O(1) Tail Deletion ---" << endl;
    list.deleteAtTail();
    cout << "After deleting tail: ";
    list.displayForward();
    
    list.deleteAtHead();
    cout << "After deleting head: ";
    list.displayForward();
    cout << endl;
    
    // Test deleteNode (O(1) with node reference)
    cout << "--- Delete Specific Node ---" << endl;
    DNode* middle = list.getNodeAt(1);  // Get middle node
    if (middle) {
        cout << "Deleting node with value " << middle->data << endl;
        list.deleteNode(middle);
        cout << "After deletion: ";
        list.displayForward();
    }
    cout << endl;
    
    // Test bidirectional traversal
    cout << "--- Bidirectional Traversal ---" << endl;
    list.clear();
    for (int i = 1; i <= 5; i++) {
        list.insertAtTail(i * 10);
    }
    cout << "Forward:  ";
    list.displayForward();
    cout << "Backward: ";
    list.displayBackward();
    cout << endl;
    
    // Bonus: Test reverse
    cout << "--- Bonus: Reverse ---" << endl;
    list.reverse();
    cout << "After reverse (forward): ";
    list.displayForward();
    cout << endl;
    
    // Bonus: Test insertSorted
    cout << "--- Bonus: Insert Sorted ---" << endl;
    DoublyLinkedList sortedList;
    sortedList.insertSorted(30);
    sortedList.insertSorted(10);
    sortedList.insertSorted(50);
    sortedList.insertSorted(20);
    sortedList.insertSorted(40);
    cout << "Sorted list: ";
    sortedList.displayForward();
    
    return 0;
}
