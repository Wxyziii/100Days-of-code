#include "CircularLinkedList.h"
#include <iostream>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
CircularLinkedList::CircularLinkedList() {
    // TODO: Initialize tail to nullptr
    // TODO: Initialize count to 0
}

// =============================================================================
// Destructor
// =============================================================================
CircularLinkedList::~CircularLinkedList() {
    // TODO: Delete all nodes
    // CAREFUL: Avoid infinite loop - track the starting point
}

// =============================================================================
// Insert at Head - O(1) with tail pointer
// =============================================================================
void CircularLinkedList::insertAtHead(int value) {
    // TODO: Create new node
    // TODO: If list is empty:
    //       - Set new node as tail
    //       - Point new node's next to itself (circular!)
    // TODO: If list has nodes:
    //       - New node's next = tail->next (old head)
    //       - tail->next = new node (new head)
    // TODO: Increment count
}

// =============================================================================
// Insert at Tail - O(1) with tail pointer
// =============================================================================
void CircularLinkedList::insertAtTail(int value) {
    // TODO: Create new node
    // TODO: If list is empty:
    //       - Set new node as tail
    //       - Point new node's next to itself
    // TODO: If list has nodes:
    //       - New node's next = tail->next (head)
    //       - tail->next = new node
    //       - Update tail to new node
    // TODO: Increment count
}

// =============================================================================
// Insert After Value - O(n)
// =============================================================================
bool CircularLinkedList::insertAfter(int afterValue, int value) {
    // TODO: Check if list is empty
    // TODO: Find node with afterValue
    //       IMPORTANT: Use do-while or track starting point!
    // TODO: If found:
    //       - Create new node
    //       - new node's next = found node's next
    //       - found node's next = new node
    //       - If found node was tail, update tail
    //       - Increment count
    // TODO: Return true if inserted, false if afterValue not found
    return false;
}

// =============================================================================
// Delete at Head - O(1)
// =============================================================================
bool CircularLinkedList::deleteAtHead() {
    // TODO: Check if list is empty
    // TODO: If only one node:
    //       - Delete it
    //       - Set tail to nullptr
    // TODO: If multiple nodes:
    //       - Store head (tail->next) in temp
    //       - tail->next = head->next (skip old head)
    //       - Delete temp
    // TODO: Decrement count
    // TODO: Return true on success
    return false;
}

// =============================================================================
// Delete at Tail - O(n)
// =============================================================================
bool CircularLinkedList::deleteAtTail() {
    // TODO: Check if list is empty
    // TODO: If only one node:
    //       - Delete it
    //       - Set tail to nullptr
    // TODO: If multiple nodes:
    //       - Find second-to-last node (node whose next is tail)
    //       - Store tail in temp
    //       - second-to-last->next = tail->next (head)
    //       - Update tail to second-to-last
    //       - Delete temp
    // TODO: Decrement count
    // TODO: Return true on success
    return false;
}

// =============================================================================
// Delete by Value - O(n)
// =============================================================================
bool CircularLinkedList::deleteValue(int value) {
    // TODO: Check if list is empty
    // TODO: Check if head contains value - use deleteAtHead
    // TODO: Find the node BEFORE the one to delete
    //       IMPORTANT: Proper traversal termination!
    // TODO: If found:
    //       - If node to delete is tail, update tail
    //       - Update pointers to skip the node
    //       - Delete the node
    //       - Decrement count
    // TODO: Return true if deleted, false if not found
    return false;
}

// =============================================================================
// Get Head - O(1)
// =============================================================================
CNode* CircularLinkedList::getHead() const {
    // TODO: Return tail->next if tail exists, nullptr otherwise
    return nullptr;
}

// =============================================================================
// Get Tail - O(1)
// =============================================================================
CNode* CircularLinkedList::getTail() const {
    // TODO: Return tail pointer
    return nullptr;
}

// =============================================================================
// Search - O(n)
// =============================================================================
int CircularLinkedList::search(int value) const {
    // TODO: Check if list is empty
    // TODO: Traverse the list (use do-while or track starting point)
    // TODO: Return index if found, -1 otherwise
    return -1;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void CircularLinkedList::display() const {
    // TODO: Check if list is empty
    // TODO: Traverse and print each element
    // TODO: Format: "10 -> 20 -> 30 -> (back to 10)"
    // IMPORTANT: Stop after completing one full cycle!
}

// =============================================================================
// Size - O(1)
// =============================================================================
int CircularLinkedList::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool CircularLinkedList::isEmpty() const {
    // TODO: Return true if tail is nullptr
    return true;
}

// =============================================================================
// Clear - O(n)
// =============================================================================
void CircularLinkedList::clear() {
    // TODO: Delete all nodes (be careful of infinite loop!)
    // TODO: Reset tail to nullptr and count to 0
}

// =============================================================================
// BONUS: Split List - O(n)
// =============================================================================
void CircularLinkedList::splitList(CircularLinkedList& firstHalf, 
                                    CircularLinkedList& secondHalf) {
    // TODO: Find the middle using slow/fast pointer technique
    //       Note: In circular list, fast pointer check is different
    // TODO: Split into two circular lists
    // TODO: First half: head to middle
    // TODO: Second half: middle+1 to tail
    // TODO: Update both lists to be circular
}

// =============================================================================
// BONUS: Josephus Problem - O(n*k)
// =============================================================================
int CircularLinkedList::josephus(int k) {
    // TODO: Josephus Problem:
    //       - n people standing in a circle
    //       - Every k-th person is eliminated
    //       - Return the survivor's position (1-indexed)
    // TODO: Start from head, count k nodes
    // TODO: Delete the k-th node
    // TODO: Continue until one person remains
    // TODO: Return the survivor's original position
    return -1;
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 43: Circular Linked List =====" << endl << endl;
    
    CircularLinkedList list;
    
    // Test insertions
    cout << "--- Insert Operations ---" << endl;
    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.insertAtTail(40);
    
    cout << "After insertions: ";
    list.display();
    cout << "Size: " << list.size() << endl << endl;
    
    // Test insertAtHead
    cout << "--- Insert at Head ---" << endl;
    list.insertAtHead(5);
    cout << "After inserting 5 at head: ";
    list.display();
    cout << endl;
    
    // Test insertAfter
    cout << "--- Insert After ---" << endl;
    list.insertAfter(20, 25);
    cout << "After inserting 25 after 20: ";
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
    
    // Demonstrate circular nature
    cout << "--- Circular Nature Demo ---" << endl;
    cout << "Head data: ";
    if (list.getHead()) cout << list.getHead()->data << endl;
    cout << "Tail data: ";
    if (list.getTail()) cout << list.getTail()->data << endl;
    cout << "Tail->next (should be head): ";
    if (list.getTail() && list.getTail()->next) 
        cout << list.getTail()->next->data << endl;
    cout << endl;
    
    // Bonus: Josephus Problem
    cout << "--- Bonus: Josephus Problem ---" << endl;
    CircularLinkedList josephusList;
    int n = 7;  // 7 people
    int k = 3;  // Every 3rd person eliminated
    for (int i = 1; i <= n; i++) {
        josephusList.insertAtTail(i);
    }
    cout << "People: ";
    josephusList.display();
    cout << "Every " << k << "th person eliminated" << endl;
    int survivor = josephusList.josephus(k);
    cout << "Survivor position: " << survivor << endl;
    
    return 0;
}
