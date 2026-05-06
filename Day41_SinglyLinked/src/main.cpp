#include "SinglyLinkedList.h"
#include <iostream>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
SinglyLinkedList::SinglyLinkedList() {
    // TODO: Initialize head to nullptr and count to 0
}

// =============================================================================
// Destructor
// =============================================================================
SinglyLinkedList::~SinglyLinkedList() {
    // TODO: Delete all nodes to prevent memory leaks
    // Hint: Traverse the list and delete each node
}

// =============================================================================
// Insert at Head - O(1)
// =============================================================================
void SinglyLinkedList::insertAtHead(int value) {
    // TODO: Create a new node
    // TODO: Point new node's next to current head
    // TODO: Update head to point to new node
    // TODO: Increment count
}

// =============================================================================
// Insert at Tail - O(n)
// =============================================================================
void SinglyLinkedList::insertAtTail(int value) {
    // TODO: Create a new node
    // TODO: If list is empty, make new node the head
    // TODO: Otherwise, traverse to the last node
    // TODO: Point last node's next to new node
    // TODO: Increment count
}

// =============================================================================
// Insert at Index - O(n)
// =============================================================================
bool SinglyLinkedList::insertAt(int index, int value) {
    // TODO: Check if index is valid (0 to count)
    // TODO: If index is 0, use insertAtHead
    // TODO: If index is count, use insertAtTail
    // TODO: Otherwise, traverse to node at (index - 1)
    // TODO: Insert new node after that node
    // TODO: Return true on success, false on failure
    return false;
}

// =============================================================================
// Delete at Head - O(1)
// =============================================================================
bool SinglyLinkedList::deleteAtHead() {
    // TODO: Check if list is empty
    // TODO: Store head in temporary pointer
    // TODO: Move head to next node
    // TODO: Delete the old head
    // TODO: Decrement count
    // TODO: Return true on success, false if empty
    return false;
}

// =============================================================================
// Delete at Tail - O(n)
// =============================================================================
bool SinglyLinkedList::deleteAtTail() {
    // TODO: Check if list is empty
    // TODO: If only one node, delete it and set head to nullptr
    // TODO: Otherwise, traverse to second-to-last node
    // TODO: Delete the last node
    // TODO: Set second-to-last node's next to nullptr
    // TODO: Decrement count
    // TODO: Return true on success, false if empty
    return false;
}

// =============================================================================
// Delete by Value - O(n)
// =============================================================================
bool SinglyLinkedList::deleteValue(int value) {
    // TODO: Check if list is empty
    // TODO: If head contains the value, use deleteAtHead
    // TODO: Otherwise, find the node before the one to delete
    // TODO: Update pointers to skip the node to delete
    // TODO: Delete the node
    // TODO: Decrement count
    // TODO: Return true if found and deleted, false otherwise
    return false;
}

// =============================================================================
// Search - O(n)
// =============================================================================
int SinglyLinkedList::search(int value) const {
    // TODO: Traverse the list
    // TODO: Return index if value is found
    // TODO: Return -1 if not found
    return -1;
}

// =============================================================================
// Get Node at Index - O(n)
// =============================================================================
Node* SinglyLinkedList::getNodeAt(int index) const {
    // TODO: Check if index is valid
    // TODO: Traverse to the node at the given index
    // TODO: Return the node pointer or nullptr if invalid
    return nullptr;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void SinglyLinkedList::display() const {
    // TODO: Traverse the list and print each element
    // TODO: Format: "10 -> 20 -> 30 -> nullptr"
    // TODO: If empty, print "List is empty"
}

// =============================================================================
// Size - O(1)
// =============================================================================
int SinglyLinkedList::size() const {
    // TODO: Return the count of elements
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool SinglyLinkedList::isEmpty() const {
    // TODO: Return true if list has no elements
    return true;
}

// =============================================================================
// Clear - O(n)
// =============================================================================
void SinglyLinkedList::clear() {
    // TODO: Delete all nodes
    // TODO: Reset head to nullptr and count to 0
}

// =============================================================================
// BONUS: Reverse - O(n)
// =============================================================================
void SinglyLinkedList::reverse() {
    // TODO: Reverse the list in-place
    // Hint: Use three pointers - prev, current, next
    // TODO: Update head to point to the new first node
}

// =============================================================================
// BONUS: Get Nth from End - O(n)
// =============================================================================
Node* SinglyLinkedList::getNthFromEnd(int n) const {
    // TODO: Use two-pointer technique
    // Hint: Move first pointer n nodes ahead
    // Then move both pointers until first reaches end
    // The second pointer will be at nth from end
    return nullptr;
}

// =============================================================================
// BONUS: Get Middle - O(n)
// =============================================================================
Node* SinglyLinkedList::getMiddle() const {
    // TODO: Use slow and fast pointer technique
    // Hint: Move slow by 1, fast by 2
    // When fast reaches end, slow is at middle
    return nullptr;
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 41: Singly Linked List =====" << endl << endl;
    
    SinglyLinkedList list;
    
    // Test isEmpty on empty list
    cout << "Is list empty? " << (list.isEmpty() ? "Yes" : "No") << endl;
    cout << "Size: " << list.size() << endl << endl;
    
    // Test insertAtHead
    cout << "--- Insert at Head ---" << endl;
    list.insertAtHead(10);
    list.display();
    list.insertAtHead(20);
    list.display();
    list.insertAtHead(30);
    list.display();
    cout << endl;
    
    // Test insertAtTail
    cout << "--- Insert at Tail ---" << endl;
    list.insertAtTail(5);
    list.display();
    list.insertAtTail(1);
    list.display();
    cout << endl;
    
    // Test insertAt
    cout << "--- Insert at Index ---" << endl;
    list.insertAt(2, 25);
    cout << "After inserting 25 at index 2: ";
    list.display();
    cout << endl;
    
    // Test search
    cout << "--- Search ---" << endl;
    cout << "Search for 25: Index " << list.search(25) << endl;
    cout << "Search for 100: Index " << list.search(100) << endl;
    cout << endl;
    
    // Test deleteAtHead
    cout << "--- Delete at Head ---" << endl;
    list.deleteAtHead();
    cout << "After deleting head: ";
    list.display();
    cout << endl;
    
    // Test deleteAtTail
    cout << "--- Delete at Tail ---" << endl;
    list.deleteAtTail();
    cout << "After deleting tail: ";
    list.display();
    cout << endl;
    
    // Test deleteValue
    cout << "--- Delete by Value ---" << endl;
    list.deleteValue(25);
    cout << "After deleting 25: ";
    list.display();
    cout << endl;
    
    // Test size
    cout << "Current size: " << list.size() << endl << endl;
    
    // Bonus: Test reverse
    cout << "--- Bonus: Reverse ---" << endl;
    cout << "Before reverse: ";
    list.display();
    list.reverse();
    cout << "After reverse: ";
    list.display();
    cout << endl;
    
    // Bonus: Test getMiddle
    cout << "--- Bonus: Get Middle ---" << endl;
    Node* middle = list.getMiddle();
    if (middle) {
        cout << "Middle element: " << middle->data << endl;
    }
    cout << endl;
    
    // Test clear
    cout << "--- Clear List ---" << endl;
    list.clear();
    cout << "After clear - Is empty? " << (list.isEmpty() ? "Yes" : "No") << endl;
    
    return 0;
}
