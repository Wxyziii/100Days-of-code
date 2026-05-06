#ifndef QUEUE_LINKED_H
#define QUEUE_LINKED_H

#include <iostream>
#include <stdexcept>

// Node structure for queue
struct QueueNode {
    int data;
    QueueNode* next;
    
    QueueNode(int value) : data(value), next(nullptr) {}
};

class QueueLinked {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

public:
    // Constructor
    QueueLinked();
    
    // Destructor
    ~QueueLinked();
    
    // Copy constructor
    QueueLinked(const QueueLinked& other);
    
    // Assignment operator
    QueueLinked& operator=(const QueueLinked& other);
    
    // Core queue operations
    void enqueue(int value);
    int dequeue();
    int front() const;
    int rear() const;
    
    // Status checks
    bool isEmpty() const;
    int size() const;
    
    // Display
    void display() const;
    
    // Clear
    void clear();
    
    // Bonus methods
    void reverseFirstK(int k);
    void interleave();
};

#endif // QUEUE_LINKED_H
