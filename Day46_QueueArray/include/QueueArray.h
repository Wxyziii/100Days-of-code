#ifndef QUEUE_ARRAY_H
#define QUEUE_ARRAY_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

const int QUEUE_DEFAULT_CAPACITY = 100;

class QueueArray {
private:
    int* arr;
    int frontIndex;
    int rearIndex;
    int count;
    int capacity;

public:
    // Constructor
    QueueArray(int cap = QUEUE_DEFAULT_CAPACITY);
    
    // Destructor
    ~QueueArray();
    
    // Core queue operations
    void enqueue(int value);
    int dequeue();
    int front() const;
    int rear() const;
    
    // Status checks
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int getCapacity() const;
    
    // Display
    void display() const;
    
    // Clear
    void clear();
};

// Bonus: Generate binary numbers from 1 to n using queue
std::vector<std::string> generateBinaryNumbers(int n);

#endif // QUEUE_ARRAY_H
