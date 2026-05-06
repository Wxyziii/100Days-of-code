#include "QueueArray.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
QueueArray::QueueArray(int cap) {
    // TODO: Allocate array of given capacity
    // TODO: Initialize frontIndex to -1 (or 0, depending on design)
    // TODO: Initialize rearIndex to -1
    // TODO: Initialize count to 0
    // TODO: Store capacity
}

// =============================================================================
// Destructor
// =============================================================================
QueueArray::~QueueArray() {
    // TODO: Delete the array
}

// =============================================================================
// Enqueue - O(1)
// =============================================================================
void QueueArray::enqueue(int value) {
    // TODO: Check if queue is full - throw overflow_error if so
    // TODO: If first element:
    //       - Set frontIndex to 0
    // TODO: Move rearIndex using circular wrap:
    //       rearIndex = (rearIndex + 1) % capacity
    // TODO: Store value at arr[rearIndex]
    // TODO: Increment count
}

// =============================================================================
// Dequeue - O(1)
// =============================================================================
int QueueArray::dequeue() {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Get value at arr[frontIndex]
    // TODO: If this was the last element:
    //       - Reset frontIndex and rearIndex to -1
    // TODO: Otherwise:
    //       - Move frontIndex using circular wrap:
    //         frontIndex = (frontIndex + 1) % capacity
    // TODO: Decrement count
    // TODO: Return the value
    return 0;
}

// =============================================================================
// Front - O(1)
// =============================================================================
int QueueArray::front() const {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Return value at arr[frontIndex]
    return 0;
}

// =============================================================================
// Rear - O(1)
// =============================================================================
int QueueArray::rear() const {
    // TODO: Check if queue is empty - throw underflow_error if so
    // TODO: Return value at arr[rearIndex]
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool QueueArray::isEmpty() const {
    // TODO: Return true if count is 0
    return true;
}

// =============================================================================
// Is Full - O(1)
// =============================================================================
bool QueueArray::isFull() const {
    // TODO: Return true if count equals capacity
    return false;
}

// =============================================================================
// Size - O(1)
// =============================================================================
int QueueArray::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Get Capacity - O(1)
// =============================================================================
int QueueArray::getCapacity() const {
    // TODO: Return capacity
    return 0;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void QueueArray::display() const {
    // TODO: Print queue from front to rear
    // TODO: Format: "Queue: Front [10, 20, 30] Rear"
    // TODO: Handle empty queue case
    // 
    // IMPORTANT: Must handle circular nature!
    // Start at frontIndex, iterate count times, wrap using modulo
}

// =============================================================================
// Clear - O(1)
// =============================================================================
void QueueArray::clear() {
    // TODO: Reset frontIndex and rearIndex to -1
    // TODO: Reset count to 0
    // Note: Don't need to clear array values
}

// =============================================================================
// BONUS: Generate Binary Numbers 1 to N
// =============================================================================
vector<string> generateBinaryNumbers(int n) {
    // TODO: Use queue to generate binary numbers from 1 to n
    // 
    // Algorithm (Clever use of queue!):
    // 1. Create a string queue
    // 2. Enqueue "1"
    // 3. For i = 1 to n:
    //    - Dequeue front (this is the i-th binary number)
    //    - Enqueue front + "0"
    //    - Enqueue front + "1"
    // 4. Return all dequeued values
    //
    // Example for n=5:
    // Queue starts: "1"
    // Dequeue "1", enqueue "10", "11" -> ["10", "11"]
    // Dequeue "10", enqueue "100", "101" -> ["11", "100", "101"]
    // ... and so on
    // Result: ["1", "10", "11", "100", "101"]
    
    vector<string> result;
    return result;
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 46: Queue using Array =====" << endl << endl;
    
    // Create a queue with capacity 5
    QueueArray queue(5);
    
    // Test basic operations
    cout << "--- Basic Operations ---" << endl;
    cout << "Is empty? " << (queue.isEmpty() ? "Yes" : "No") << endl;
    
    // Enqueue elements
    cout << "\nEnqueueing 10, 20, 30..." << endl;
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    
    queue.display();
    cout << "Size: " << queue.size() << endl;
    cout << "Front element: " << queue.front() << endl;
    cout << "Rear element: " << queue.rear() << endl;
    cout << endl;
    
    // Dequeue elements
    cout << "--- Dequeue Operations ---" << endl;
    cout << "Dequeued: " << queue.dequeue() << endl;
    queue.display();
    cout << endl;
    
    // Test full queue and circular behavior
    cout << "--- Circular Array Demo ---" << endl;
    cout << "Enqueueing 40, 50..." << endl;
    queue.enqueue(40);
    queue.enqueue(50);
    queue.display();
    cout << "Is full? " << (queue.isFull() ? "Yes" : "No") << endl;
    
    cout << "\nDequeue and enqueue to show circular wrap..." << endl;
    cout << "Dequeued: " << queue.dequeue() << endl;
    cout << "Dequeued: " << queue.dequeue() << endl;
    queue.display();
    
    cout << "\nEnqueueing 60, 70 (should wrap around)..." << endl;
    queue.enqueue(60);
    queue.enqueue(70);
    queue.display();
    cout << endl;
    
    // Test overflow
    cout << "--- Queue Overflow Test ---" << endl;
    queue.enqueue(80);  // Fill remaining slot
    cout << "After filling: ";
    queue.display();
    cout << "Is full? " << (queue.isFull() ? "Yes" : "No") << endl;
    
    cout << "\nAttempting to enqueue to full queue..." << endl;
    try {
        queue.enqueue(90);
    } catch (const overflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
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
    
    // Bonus: Generate binary numbers
    cout << "--- Bonus: Generate Binary Numbers ---" << endl;
    vector<string> binary = generateBinaryNumbers(10);
    cout << "Binary numbers from 1 to 10:" << endl;
    for (size_t i = 0; i < binary.size(); i++) {
        cout << (i + 1) << " = " << binary[i] << endl;
    }
    cout << endl;
    
    // Simulate print queue
    cout << "--- Simulation: Print Job Queue ---" << endl;
    QueueArray printQueue(10);
    
    cout << "Adding print jobs..." << endl;
    printQueue.enqueue(101);  // Document ID
    printQueue.enqueue(102);
    printQueue.enqueue(103);
    printQueue.enqueue(104);
    
    cout << "Print queue: ";
    printQueue.display();
    
    cout << "\nProcessing jobs (FIFO order):" << endl;
    while (!printQueue.isEmpty()) {
        cout << "  Printing document " << printQueue.dequeue() << "..." << endl;
    }
    cout << "All jobs completed!" << endl;
    
    return 0;
}
