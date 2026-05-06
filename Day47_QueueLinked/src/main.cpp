#include "QueueLinked.h"
#include <iostream>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
QueueLinked::QueueLinked() {
    // TODO: Initialize frontNode and rearNode to nullptr
    // TODO: Initialize count to 0
}

// =============================================================================
// Destructor
// =============================================================================
QueueLinked::~QueueLinked() {
    // TODO: Delete all nodes to prevent memory leaks
}

// =============================================================================
// Copy Constructor
// =============================================================================
QueueLinked::QueueLinked(const QueueLinked& other) {
    // TODO: Initialize this queue
    // TODO: Copy all elements from other queue
    // Elements should be in the same order
}

// =============================================================================
// Assignment Operator
// =============================================================================
QueueLinked& QueueLinked::operator=(const QueueLinked& other) {
    // TODO: Check for self-assignment
    // TODO: Clear current contents
    // TODO: Copy all elements from other queue
    // TODO: Return *this
    return *this;
}

// =============================================================================
// Enqueue - O(1)
// =============================================================================
void QueueLinked::enqueue(int value) {
    // TODO: Create a new node
    // TODO: If queue is empty:
    //       - Set both frontNode and rearNode to new node
    // TODO: Otherwise:
    //       - rearNode->next = new node
    //       - Update rearNode to new node
    // TODO: Increment count
}

// =============================================================================
// Dequeue - O(1)
// =============================================================================
int QueueLinked::dequeue() {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Store frontNode in temp pointer
    // TODO: Get value to return
    // TODO: Move frontNode to frontNode->next
    // TODO: If queue becomes empty:
    //       - Set rearNode to nullptr
    // TODO: Delete temp node
    // TODO: Decrement count
    // TODO: Return the value
    return 0;
}

// =============================================================================
// Front - O(1)
// =============================================================================
int QueueLinked::front() const {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Return frontNode->data
    return 0;
}

// =============================================================================
// Rear - O(1)
// =============================================================================
int QueueLinked::rear() const {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Return rearNode->data
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool QueueLinked::isEmpty() const {
    // TODO: Return true if frontNode is nullptr
    return true;
}

// =============================================================================
// Size - O(1)
// =============================================================================
int QueueLinked::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void QueueLinked::display() const {
    // TODO: Print queue from front to rear
    // TODO: Format: "Queue: Front -> 10 -> 20 -> 30 <- Rear"
    // TODO: Handle empty queue case
}

// =============================================================================
// Clear - O(n)
// =============================================================================
void QueueLinked::clear() {
    // TODO: Delete all nodes
    // TODO: Reset frontNode and rearNode to nullptr
    // TODO: Reset count to 0
}

// =============================================================================
// BONUS: Reverse First K Elements
// =============================================================================
void QueueLinked::reverseFirstK(int k) {
    // TODO: Reverse the first K elements of the queue
    // 
    // Algorithm:
    // 1. Check if k is valid (k <= size and k >= 0)
    // 2. Use a stack to reverse first K elements:
    //    - Dequeue K elements and push to stack
    //    - Pop all from stack and enqueue
    //    - Dequeue remaining (n-k) elements and enqueue
    //
    // Example: Queue [1,2,3,4,5], k=3
    // Stack after dequeue: [3,2,1] (top to bottom)
    // After pop/enqueue: Queue [3,2,1]
    // After moving remaining: Queue [3,2,1,4,5]
}

// =============================================================================
// BONUS: Interleave Queue Halves
// =============================================================================
void QueueLinked::interleave() {
    // TODO: Interleave the first half with the second half
    // 
    // Algorithm:
    // 1. Split queue into two halves
    // 2. Interleave: take one from first, one from second
    //
    // Example: [1,2,3,4,5,6,7,8] becomes [1,5,2,6,3,7,4,8]
    //
    // Steps:
    // 1. Find middle
    // 2. Dequeue first half into auxiliary queue/array
    // 3. Interleave while enqueueing back
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 47: Queue using Linked List =====" << endl << endl;
    
    QueueLinked queue;
    
    // Test basic operations
    cout << "--- Basic Operations ---" << endl;
    cout << "Is empty? " << (queue.isEmpty() ? "Yes" : "No") << endl;
    
    // Enqueue elements
    cout << "\nEnqueueing 10, 20, 30, 40..." << endl;
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    queue.enqueue(40);
    
    queue.display();
    cout << "Size: " << queue.size() << endl;
    cout << "Front element: " << queue.front() << endl;
    cout << "Rear element: " << queue.rear() << endl;
    cout << endl;
    
    // Dequeue elements
    cout << "--- Dequeue Operations ---" << endl;
    cout << "Dequeued: " << queue.dequeue() << endl;
    cout << "Dequeued: " << queue.dequeue() << endl;
    queue.display();
    cout << "Front: " << queue.front() << ", Rear: " << queue.rear() << endl;
    cout << endl;
    
    // Test copy constructor
    cout << "--- Copy Constructor Test ---" << endl;
    QueueLinked original;
    for (int i = 1; i <= 5; i++) {
        original.enqueue(i * 10);
    }
    cout << "Original: ";
    original.display();
    
    QueueLinked copy(original);
    cout << "Copy:     ";
    copy.display();
    
    // Modify original
    original.dequeue();
    cout << "\nAfter dequeue from original:" << endl;
    cout << "Original: ";
    original.display();
    cout << "Copy:     ";
    copy.display();
    cout << endl;
    
    // Test underflow
    cout << "--- Queue Underflow Test ---" << endl;
    queue.clear();
    cout << "After clear - Is empty? " << (queue.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "Attempting to dequeue from empty queue..." << endl;
    try {
        queue.dequeue();
    } catch (const underflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Bonus: Reverse first K elements
    cout << "--- Bonus: Reverse First K Elements ---" << endl;
    QueueLinked kQueue;
    for (int i = 1; i <= 8; i++) {
        kQueue.enqueue(i * 10);
    }
    cout << "Original queue: ";
    kQueue.display();
    
    kQueue.reverseFirstK(3);
    cout << "After reversing first 3: ";
    kQueue.display();
    cout << endl;
    
    // Bonus: Interleave
    cout << "--- Bonus: Interleave Queue Halves ---" << endl;
    QueueLinked intQueue;
    for (int i = 1; i <= 8; i++) {
        intQueue.enqueue(i * 10);
    }
    cout << "Original queue: ";
    intQueue.display();
    
    intQueue.interleave();
    cout << "After interleave: ";
    intQueue.display();
    cout << endl;
    
    // Demonstrate dynamic sizing advantage
    cout << "--- Advantage: Dynamic Size ---" << endl;
    QueueLinked bigQueue;
    cout << "Enqueueing 1000 elements..." << endl;
    for (int i = 0; i < 1000; i++) {
        bigQueue.enqueue(i);
    }
    cout << "Size: " << bigQueue.size() << endl;
    cout << "Front: " << bigQueue.front() << endl;
    cout << "Rear: " << bigQueue.rear() << endl;
    cout << "No overflow - linked list grows dynamically!" << endl;
    
    return 0;
}
