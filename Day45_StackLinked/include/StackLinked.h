#ifndef STACK_LINKED_H
#define STACK_LINKED_H

#include <iostream>
#include <string>
#include <stdexcept>

// Node structure for stack
struct StackNode {
    int data;
    StackNode* next;
    
    StackNode(int value) : data(value), next(nullptr) {}
};

class StackLinked {
private:
    StackNode* topNode;
    int count;

public:
    // Constructor
    StackLinked();
    
    // Destructor
    ~StackLinked();
    
    // Copy constructor (deep copy)
    StackLinked(const StackLinked& other);
    
    // Assignment operator (deep copy)
    StackLinked& operator=(const StackLinked& other);
    
    // Core stack operations
    void push(int value);
    int pop();
    int peek() const;
    int top() const;  // Alias for peek
    
    // Status checks
    bool isEmpty() const;
    int size() const;
    
    // Display
    void display() const;
    
    // Clear
    void clear();
};

// Utility functions using stack
std::string reverseString(const std::string& str);
std::string decimalToBinary(int decimal);
std::string decimalToBase(int decimal, int base);

#endif // STACK_LINKED_H
