#ifndef DEQUE_H
#define DEQUE_H

#include <iostream>
#include <vector>
#include <stdexcept>

const int DEQUE_DEFAULT_CAPACITY = 100;

class Deque {
private:
    int* arr;
    int frontIndex;
    int rearIndex;
    int count;
    int capacity;

public:
    // Constructor
    Deque(int cap = DEQUE_DEFAULT_CAPACITY);
    
    // Destructor
    ~Deque();
    
    // Insert operations
    void insertFront(int value);
    void insertRear(int value);
    
    // Delete operations
    int deleteFront();
    int deleteRear();
    
    // Access operations
    int getFront() const;
    int getRear() const;
    
    // Status checks
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int getCapacity() const;
    
    // Display
    void display() const;
    
    // Clear
    void clear();
    
    // Use as stack (LIFO)
    void push(int value);  // Same as insertFront
    int pop();             // Same as deleteFront
    int top() const;       // Same as getFront
    
    // Use as queue (FIFO)
    void enqueue(int value);  // Same as insertRear
    int dequeue();            // Same as deleteFront
    int front() const;        // Same as getFront
};

// Bonus: Sliding window maximum
std::vector<int> slidingWindowMax(const std::vector<int>& nums, int k);

#endif // DEQUE_H
