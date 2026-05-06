#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

#include <iostream>

// Node structure for circular linked list
struct CNode {
    int data;
    CNode* next;
    
    CNode(int value) : data(value), next(nullptr) {}
};

class CircularLinkedList {
private:
    CNode* tail;  // Using tail pointer - head is just tail->next
    int count;

public:
    // Constructor
    CircularLinkedList();
    
    // Destructor
    ~CircularLinkedList();
    
    // Insert operations
    void insertAtHead(int value);
    void insertAtTail(int value);
    bool insertAfter(int afterValue, int value);
    
    // Delete operations
    bool deleteAtHead();
    bool deleteAtTail();
    bool deleteValue(int value);
    
    // Access operations
    CNode* getHead() const;
    CNode* getTail() const;
    int search(int value) const;
    
    // Display
    void display() const;
    
    // Utility functions
    int size() const;
    bool isEmpty() const;
    void clear();
    
    // Bonus methods
    void splitList(CircularLinkedList& firstHalf, CircularLinkedList& secondHalf);
    int josephus(int k);  // Josephus problem - every k-th person eliminated
};

#endif // CIRCULAR_LINKED_LIST_H
