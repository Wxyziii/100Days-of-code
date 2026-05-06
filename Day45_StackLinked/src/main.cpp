#include "StackLinked.h"
#include <iostream>
#include <string>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
StackLinked::StackLinked() {
    // TODO: Initialize topNode to nullptr
    // TODO: Initialize count to 0
}

// =============================================================================
// Destructor
// =============================================================================
StackLinked::~StackLinked() {
    // TODO: Delete all nodes to prevent memory leaks
    // Hint: Pop all elements or traverse and delete
}

// =============================================================================
// Copy Constructor (Deep Copy)
// =============================================================================
StackLinked::StackLinked(const StackLinked& other) {
    // TODO: Initialize this stack
    // TODO: Copy all elements from other stack
    // CHALLENGE: Elements must be in same order
    // Hint: You might need a temporary stack to reverse order
}

// =============================================================================
// Assignment Operator (Deep Copy)
// =============================================================================
StackLinked& StackLinked::operator=(const StackLinked& other) {
    // TODO: Check for self-assignment
    // TODO: Clear current contents
    // TODO: Copy all elements from other stack
    // TODO: Return *this
    return *this;
}

// =============================================================================
// Push - O(1)
// =============================================================================
void StackLinked::push(int value) {
    // TODO: Create a new node
    // TODO: Set new node's next to current topNode
    // TODO: Update topNode to new node
    // TODO: Increment count
    
    // Note: Unlike array implementation, this never overflows
    // (until system memory is exhausted)
}

// =============================================================================
// Pop - O(1)
// =============================================================================
int StackLinked::pop() {
    // TODO: Check if stack is empty - throw underflow_error if so
    // TODO: Store topNode in temp pointer
    // TODO: Store value to return
    // TODO: Move topNode to next node
    // TODO: Delete the old top node
    // TODO: Decrement count
    // TODO: Return the stored value
    return 0;
}

// =============================================================================
// Peek / Top - O(1)
// =============================================================================
int StackLinked::peek() const {
    // TODO: Check if stack is empty - throw underflow_error if so
    // TODO: Return topNode->data without removing
    return 0;
}

int StackLinked::top() const {
    // TODO: Just call peek() - this is an alias
    return peek();
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool StackLinked::isEmpty() const {
    // TODO: Return true if topNode is nullptr
    return true;
}

// =============================================================================
// Size - O(1)
// =============================================================================
int StackLinked::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void StackLinked::display() const {
    // TODO: Print stack from top to bottom
    // TODO: Format: "Stack (top -> bottom): 30 -> 20 -> 10"
    // TODO: Handle empty stack case
}

// =============================================================================
// Clear - O(n)
// =============================================================================
void StackLinked::clear() {
    // TODO: Delete all nodes
    // TODO: Reset topNode to nullptr and count to 0
}

// =============================================================================
// BONUS: Reverse String using Stack
// =============================================================================
string reverseString(const string& str) {
    // TODO: Push each character onto stack
    // TODO: Pop characters to build reversed string
    // 
    // Algorithm:
    // 1. Create a stack
    // 2. Push ASCII value of each character
    // 3. Pop and append to result string
    // 4. Return reversed string
    return "";
}

// =============================================================================
// BONUS: Decimal to Binary using Stack
// =============================================================================
string decimalToBinary(int decimal) {
    // TODO: Convert decimal number to binary string
    // 
    // Algorithm:
    // 1. Handle edge case: if decimal is 0, return "0"
    // 2. While decimal > 0:
    //    - Push decimal % 2 onto stack
    //    - decimal = decimal / 2
    // 3. Pop all digits to build binary string
    return "";
}

// =============================================================================
// BONUS: Decimal to Any Base using Stack
// =============================================================================
string decimalToBase(int decimal, int base) {
    // TODO: Convert decimal to any base (2-16)
    // 
    // Algorithm:
    // 1. Handle edge case: if decimal is 0, return "0"
    // 2. While decimal > 0:
    //    - remainder = decimal % base
    //    - Push appropriate character (0-9, A-F for hex)
    //    - decimal = decimal / base
    // 3. Pop all characters to build result string
    return "";
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 45: Stack using Linked List =====" << endl << endl;
    
    StackLinked stack;
    
    // Test basic operations
    cout << "--- Basic Operations ---" << endl;
    cout << "Is empty? " << (stack.isEmpty() ? "Yes" : "No") << endl;
    
    // Push elements
    cout << "\nPushing 10, 20, 30, 40, 50..." << endl;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    stack.push(40);
    stack.push(50);
    
    stack.display();
    cout << "Size: " << stack.size() << endl;
    cout << "Top element: " << stack.peek() << endl;
    cout << endl;
    
    // Pop elements
    cout << "--- Pop Operations ---" << endl;
    cout << "Popped: " << stack.pop() << endl;
    cout << "Popped: " << stack.pop() << endl;
    stack.display();
    cout << "Size: " << stack.size() << endl;
    cout << endl;
    
    // Test underflow
    cout << "--- Stack Empty Test ---" << endl;
    stack.clear();
    cout << "After clear - Is empty? " << (stack.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "Attempting to pop from empty stack..." << endl;
    try {
        stack.pop();
    } catch (const underflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Test copy constructor
    cout << "--- Copy Constructor Test ---" << endl;
    StackLinked original;
    original.push(1);
    original.push(2);
    original.push(3);
    cout << "Original stack: ";
    original.display();
    
    StackLinked copy(original);
    cout << "Copied stack:   ";
    copy.display();
    
    // Modify original, copy should be unchanged
    original.pop();
    cout << "\nAfter popping from original:" << endl;
    cout << "Original stack: ";
    original.display();
    cout << "Copied stack:   ";
    copy.display();
    cout << endl;
    
    // Bonus: Reverse string
    cout << "--- Bonus: Reverse String ---" << endl;
    string str1 = "Hello, World!";
    string str2 = "Stacks are fun!";
    
    cout << "Original: \"" << str1 << "\"" << endl;
    cout << "Reversed: \"" << reverseString(str1) << "\"" << endl;
    cout << "Original: \"" << str2 << "\"" << endl;
    cout << "Reversed: \"" << reverseString(str2) << "\"" << endl;
    cout << endl;
    
    // Bonus: Decimal to binary
    cout << "--- Bonus: Decimal to Binary ---" << endl;
    cout << "23 in binary: " << decimalToBinary(23) << endl;
    cout << "100 in binary: " << decimalToBinary(100) << endl;
    cout << "255 in binary: " << decimalToBinary(255) << endl;
    cout << "0 in binary: " << decimalToBinary(0) << endl;
    cout << endl;
    
    // Bonus: Decimal to any base
    cout << "--- Bonus: Decimal to Base ---" << endl;
    cout << "255 in base 16 (hex): " << decimalToBase(255, 16) << endl;
    cout << "255 in base 8 (octal): " << decimalToBase(255, 8) << endl;
    cout << "100 in base 2 (binary): " << decimalToBase(100, 2) << endl;
    cout << "1000 in base 16: " << decimalToBase(1000, 16) << endl;
    
    // Demonstrate advantage over array: no size limit
    cout << "\n--- Advantage: Dynamic Size ---" << endl;
    StackLinked bigStack;
    cout << "Pushing 1000 elements..." << endl;
    for (int i = 0; i < 1000; i++) {
        bigStack.push(i);
    }
    cout << "Size: " << bigStack.size() << endl;
    cout << "Top: " << bigStack.peek() << endl;
    cout << "No overflow error - linked list grows dynamically!" << endl;
    
    return 0;
}
