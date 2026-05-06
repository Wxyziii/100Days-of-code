#ifndef STACK_ARRAY_H
#define STACK_ARRAY_H

#include <iostream>
#include <stdexcept>

const int DEFAULT_CAPACITY = 100;

class StackArray {
private:
    int* arr;
    int topIndex;
    int capacity;
    
    // For bonus: auxiliary stack for O(1) getMin
    int* minStack;
    int minTop;

public:
    // Constructor
    StackArray(int cap = DEFAULT_CAPACITY);
    
    // Destructor
    ~StackArray();
    
    // Core stack operations
    void push(int value);
    int pop();
    int peek() const;
    int top() const;  // Alias for peek
    
    // Status checks
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int getCapacity() const;
    
    // Display
    void display() const;
    
    // Clear
    void clear();
    
    // Bonus methods
    int getMin() const;  // O(1) minimum retrieval
};

// Utility functions for stack applications
bool isBalancedParentheses(const std::string& expr);
int evaluatePostfix(const std::string& expr);

#endif // STACK_ARRAY_H
