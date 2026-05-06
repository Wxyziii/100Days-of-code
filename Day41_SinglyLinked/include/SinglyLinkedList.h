#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <iostream>

// Node structure for singly linked list
struct Node {
    int data;
    Node* next;
    
    Node(int value) : data(value), next(nullptr) {}
};

class SinglyLinkedList {
private:
    Node* head;
    int count;

public:
    // Constructor
    SinglyLinkedList();
    
    // Destructor - clean up all nodes
    ~SinglyLinkedList();
    
    // Insert operations
    void insertAtHead(int value);
    void insertAtTail(int value);
    bool insertAt(int index, int value);
    
    // Delete operations
    bool deleteAtHead();
    bool deleteAtTail();
    bool deleteValue(int value);
    
    // Search and access
    int search(int value) const;  // Returns index or -1 if not found
    Node* getNodeAt(int index) const;
    
    // Utility functions
    void display() const;
    int size() const;
    bool isEmpty() const;
    void clear();
    
    // Bonus challenge methods
    void reverse();
    Node* getNthFromEnd(int n) const;
    Node* getMiddle() const;
};

#endif // SINGLY_LINKED_LIST_H
