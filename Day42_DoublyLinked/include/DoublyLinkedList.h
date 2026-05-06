#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>

// Node structure for doubly linked list
struct DNode {
    int data;
    DNode* next;
    DNode* prev;
    
    DNode(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
private:
    DNode* head;
    DNode* tail;
    int count;

public:
    // Constructor
    DoublyLinkedList();
    
    // Destructor
    ~DoublyLinkedList();
    
    // Insert operations
    void insertAtHead(int value);
    void insertAtTail(int value);
    bool insertAt(int index, int value);
    bool insertAfter(DNode* node, int value);
    bool insertBefore(DNode* node, int value);
    
    // Delete operations
    bool deleteAtHead();
    bool deleteAtTail();
    bool deleteNode(DNode* node);
    bool deleteValue(int value);
    
    // Access operations
    DNode* getHead() const;
    DNode* getTail() const;
    DNode* getNodeAt(int index) const;
    int search(int value) const;
    
    // Display operations
    void displayForward() const;
    void displayBackward() const;
    
    // Utility functions
    int size() const;
    bool isEmpty() const;
    void clear();
    
    // Bonus challenge methods
    void reverse();
    void swapNodes(DNode* node1, DNode* node2);
    void insertSorted(int value);
};

#endif // DOUBLY_LINKED_LIST_H
