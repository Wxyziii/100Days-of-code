#include "StackArray.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
StackArray::StackArray(int cap) {
    // TODO: Allocate array of given capacity
    // TODO: Initialize topIndex to -1 (empty stack)
    // TODO: Store capacity
    // TODO: For bonus: allocate minStack and initialize minTop to -1
}

// =============================================================================
// Destructor
// =============================================================================
StackArray::~StackArray() {
    // TODO: Delete the array
    // TODO: Delete minStack if implemented
}

// =============================================================================
// Push - O(1)
// =============================================================================
void StackArray::push(int value) {
    // TODO: Check if stack is full - throw overflow_error if so
    // TODO: Increment topIndex
    // TODO: Store value at arr[topIndex]
    
    // BONUS: Update minStack
    // If minStack is empty OR value <= minStack top, push to minStack
}

// =============================================================================
// Pop - O(1)
// =============================================================================
int StackArray::pop() {
    // TODO: Check if stack is empty - throw underflow_error if so
    // TODO: Get value at arr[topIndex]
    // TODO: Decrement topIndex
    // TODO: Return the value
    
    // BONUS: If popped value == minStack top, pop from minStack too
    return 0;
}

// =============================================================================
// Peek / Top - O(1)
// =============================================================================
int StackArray::peek() const {
    // TODO: Check if stack is empty - throw underflow_error if so
    // TODO: Return value at arr[topIndex] without removing
    return 0;
}

int StackArray::top() const {
    // TODO: Just call peek() - this is an alias
    return peek();
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool StackArray::isEmpty() const {
    // TODO: Return true if topIndex is -1
    return true;
}

// =============================================================================
// Is Full - O(1)
// =============================================================================
bool StackArray::isFull() const {
    // TODO: Return true if topIndex equals capacity - 1
    return false;
}

// =============================================================================
// Size - O(1)
// =============================================================================
int StackArray::size() const {
    // TODO: Return topIndex + 1
    return 0;
}

// =============================================================================
// Get Capacity - O(1)
// =============================================================================
int StackArray::getCapacity() const {
    // TODO: Return capacity
    return 0;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void StackArray::display() const {
    // TODO: Print stack from top to bottom
    // TODO: Format: "Stack (top to bottom): 30 20 10"
    // TODO: Handle empty stack case
}

// =============================================================================
// Clear - O(1)
// =============================================================================
void StackArray::clear() {
    // TODO: Reset topIndex to -1
    // BONUS: Reset minTop to -1
}

// =============================================================================
// BONUS: Get Minimum - O(1)
// =============================================================================
int StackArray::getMin() const {
    // TODO: Return the minimum element in the stack
    // This should be O(1) using the auxiliary minStack
    // TODO: Throw underflow_error if stack is empty
    return 0;
}

// =============================================================================
// BONUS: Check Balanced Parentheses
// =============================================================================
bool isBalancedParentheses(const string& expr) {
    // TODO: Use a stack to check if parentheses are balanced
    // Consider: (), [], {}
    // Return true if balanced, false otherwise
    // 
    // Algorithm:
    // 1. For each character:
    //    - If opening bracket, push to stack
    //    - If closing bracket:
    //      - If stack empty, return false
    //      - If top doesn't match, return false
    //      - Else pop
    // 2. At end, stack should be empty
    return false;
}

// =============================================================================
// BONUS: Evaluate Postfix Expression
// =============================================================================
int evaluatePostfix(const string& expr) {
    // TODO: Evaluate a postfix expression like "3 4 + 2 *"
    // 
    // Algorithm:
    // 1. For each token:
    //    - If number, push to stack
    //    - If operator (+, -, *, /):
    //      - Pop two operands
    //      - Compute result
    //      - Push result
    // 2. Final result is on top of stack
    return 0;
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 44: Stack using Array =====" << endl << endl;
    
    // Create a stack with capacity 5
    StackArray stack(5);
    
    // Test basic operations
    cout << "--- Basic Operations ---" << endl;
    cout << "Is empty? " << (stack.isEmpty() ? "Yes" : "No") << endl;
    
    // Push elements
    cout << "\nPushing 10, 20, 30..." << endl;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    
    stack.display();
    cout << "Size: " << stack.size() << endl;
    cout << "Top element: " << stack.peek() << endl;
    cout << endl;
    
    // Pop elements
    cout << "--- Pop Operations ---" << endl;
    cout << "Popped: " << stack.pop() << endl;
    stack.display();
    cout << endl;
    
    // Test full stack
    cout << "--- Stack Full Test ---" << endl;
    stack.push(40);
    stack.push(50);
    stack.push(60);  // Should fill the stack
    cout << "Is full? " << (stack.isFull() ? "Yes" : "No") << endl;
    stack.display();
    
    // Test overflow
    cout << "\nAttempting to push to full stack..." << endl;
    try {
        stack.push(70);
    } catch (const overflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Test underflow
    cout << "--- Stack Empty Test ---" << endl;
    stack.clear();
    cout << "After clear - Is empty? " << (stack.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "\nAttempting to pop from empty stack..." << endl;
    try {
        stack.pop();
    } catch (const underflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Bonus: Test getMin
    cout << "--- Bonus: O(1) Get Minimum ---" << endl;
    StackArray minStack(10);
    minStack.push(5);
    minStack.push(2);
    minStack.push(8);
    minStack.push(1);
    minStack.push(9);
    
    minStack.display();
    cout << "Minimum: " << minStack.getMin() << endl;
    
    cout << "Pop: " << minStack.pop() << endl;  // Remove 9
    cout << "Minimum: " << minStack.getMin() << endl;
    
    cout << "Pop: " << minStack.pop() << endl;  // Remove 1
    cout << "Minimum: " << minStack.getMin() << endl;
    cout << endl;
    
    // Bonus: Test balanced parentheses
    cout << "--- Bonus: Balanced Parentheses ---" << endl;
    string test1 = "((a+b)*c)";
    string test2 = "[(a+b)*{c+d}]";
    string test3 = "((a+b)";
    string test4 = "[(])";
    
    cout << "\"" << test1 << "\" is balanced: " 
         << (isBalancedParentheses(test1) ? "Yes" : "No") << endl;
    cout << "\"" << test2 << "\" is balanced: " 
         << (isBalancedParentheses(test2) ? "Yes" : "No") << endl;
    cout << "\"" << test3 << "\" is balanced: " 
         << (isBalancedParentheses(test3) ? "Yes" : "No") << endl;
    cout << "\"" << test4 << "\" is balanced: " 
         << (isBalancedParentheses(test4) ? "Yes" : "No") << endl;
    cout << endl;
    
    // Bonus: Test postfix evaluation
    cout << "--- Bonus: Postfix Evaluation ---" << endl;
    string expr1 = "3 4 +";         // 3 + 4 = 7
    string expr2 = "3 4 + 2 *";     // (3 + 4) * 2 = 14
    string expr3 = "5 1 2 + 4 * + 3 -";  // 5 + ((1 + 2) * 4) - 3 = 14
    
    cout << "\"" << expr1 << "\" = " << evaluatePostfix(expr1) << endl;
    cout << "\"" << expr2 << "\" = " << evaluatePostfix(expr2) << endl;
    cout << "\"" << expr3 << "\" = " << evaluatePostfix(expr3) << endl;
    
    return 0;
}
