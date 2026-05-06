#include "Deque.h"
#include <iostream>
#include <vector>

using namespace std;

// =============================================================================
// Constructor
// =============================================================================
Deque::Deque(int cap) {
    // TODO: Allocate array of given capacity
    // TODO: Initialize frontIndex to 0
    // TODO: Initialize rearIndex to capacity - 1 (or use different scheme)
    // TODO: Initialize count to 0
    // TODO: Store capacity
}

// =============================================================================
// Destructor
// =============================================================================
Deque::~Deque() {
    // TODO: Delete the array
}

// =============================================================================
// Insert at Front - O(1)
// =============================================================================
void Deque::insertFront(int value) {
    // TODO: Check if deque is full - throw overflow_error if so
    // TODO: Move frontIndex backward (with wrap):
    //       frontIndex = (frontIndex - 1 + capacity) % capacity
    // TODO: Store value at arr[frontIndex]
    // TODO: Increment count
}

// =============================================================================
// Insert at Rear - O(1)
// =============================================================================
void Deque::insertRear(int value) {
    // TODO: Check if deque is full - throw overflow_error if so
    // TODO: Move rearIndex forward (with wrap):
    //       rearIndex = (rearIndex + 1) % capacity
    // TODO: Store value at arr[rearIndex]
    // TODO: Increment count
}

// =============================================================================
// Delete from Front - O(1)
// =============================================================================
int Deque::deleteFront() {
    // TODO: Check if deque is empty - throw underflow_error if so
    // TODO: Get value at arr[frontIndex]
    // TODO: Move frontIndex forward (with wrap):
    //       frontIndex = (frontIndex + 1) % capacity
    // TODO: Decrement count
    // TODO: Return the value
    return 0;
}

// =============================================================================
// Delete from Rear - O(1)
// =============================================================================
int Deque::deleteRear() {
    // TODO: Check if deque is empty - throw underflow_error if so
    // TODO: Get value at arr[rearIndex]
    // TODO: Move rearIndex backward (with wrap):
    //       rearIndex = (rearIndex - 1 + capacity) % capacity
    // TODO: Decrement count
    // TODO: Return the value
    return 0;
}

// =============================================================================
// Get Front - O(1)
// =============================================================================
int Deque::getFront() const {
    // TODO: Check if deque is empty - throw underflow_error if so
    // TODO: Return value at arr[frontIndex]
    return 0;
}

// =============================================================================
// Get Rear - O(1)
// =============================================================================
int Deque::getRear() const {
    // TODO: Check if deque is empty - throw underflow_error if so
    // TODO: Return value at arr[rearIndex]
    return 0;
}

// =============================================================================
// Is Empty - O(1)
// =============================================================================
bool Deque::isEmpty() const {
    // TODO: Return true if count is 0
    return true;
}

// =============================================================================
// Is Full - O(1)
// =============================================================================
bool Deque::isFull() const {
    // TODO: Return true if count equals capacity
    return false;
}

// =============================================================================
// Size - O(1)
// =============================================================================
int Deque::size() const {
    // TODO: Return count
    return 0;
}

// =============================================================================
// Get Capacity - O(1)
// =============================================================================
int Deque::getCapacity() const {
    // TODO: Return capacity
    return 0;
}

// =============================================================================
// Display - O(n)
// =============================================================================
void Deque::display() const {
    // TODO: Print deque from front to rear
    // TODO: Handle empty deque case
    // TODO: Handle circular nature - use count and start from frontIndex
}

// =============================================================================
// Clear - O(1)
// =============================================================================
void Deque::clear() {
    // TODO: Reset frontIndex to 0
    // TODO: Reset rearIndex to capacity - 1
    // TODO: Reset count to 0
}

// =============================================================================
// Stack Operations (using front end)
// =============================================================================
void Deque::push(int value) {
    // TODO: Call insertFront
}

int Deque::pop() {
    // TODO: Call deleteFront
    return 0;
}

int Deque::top() const {
    // TODO: Call getFront
    return 0;
}

// =============================================================================
// Queue Operations (rear in, front out)
// =============================================================================
void Deque::enqueue(int value) {
    // TODO: Call insertRear
}

int Deque::dequeue() {
    // TODO: Call deleteFront
    return 0;
}

int Deque::front() const {
    // TODO: Call getFront
    return 0;
}

// =============================================================================
// BONUS: Sliding Window Maximum
// =============================================================================
vector<int> slidingWindowMax(const vector<int>& nums, int k) {
    // TODO: Find maximum in every sliding window of size k
    // 
    // Naive approach: O(n*k) - check all k elements for each window
    // Optimal approach: O(n) - use deque to maintain candidates
    //
    // Algorithm:
    // 1. Use deque to store INDICES (not values)
    // 2. Deque stores indices in decreasing order of their values
    // 3. For each element:
    //    a. Remove indices outside current window from front
    //    b. Remove indices with smaller values from rear
    //    c. Add current index to rear
    //    d. Front of deque is always the maximum for current window
    //
    // Example: nums = [1,3,-1,-3,5,3,6,7], k = 3
    // Window [1,3,-1] -> max = 3
    // Window [3,-1,-3] -> max = 3
    // Window [-1,-3,5] -> max = 5
    // ...and so on
    
    vector<int> result;
    return result;
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 48: Double-Ended Queue (Deque) =====" << endl << endl;
    
    Deque deque(10);
    
    // Test basic operations
    cout << "--- Basic Operations ---" << endl;
    cout << "Is empty? " << (deque.isEmpty() ? "Yes" : "No") << endl;
    
    // Insert at both ends
    cout << "\nInsert front: 20, 10" << endl;
    deque.insertFront(20);
    deque.insertFront(10);
    
    cout << "Insert rear: 30, 40" << endl;
    deque.insertRear(30);
    deque.insertRear(40);
    
    cout << "Deque: ";
    deque.display();
    cout << "Size: " << deque.size() << endl;
    cout << "Front: " << deque.getFront() << ", Rear: " << deque.getRear() << endl;
    cout << endl;
    
    // Delete from both ends
    cout << "--- Delete Operations ---" << endl;
    cout << "Delete front: " << deque.deleteFront() << endl;
    cout << "Delete rear: " << deque.deleteRear() << endl;
    cout << "Deque after deletions: ";
    deque.display();
    cout << endl;
    
    // Demonstrate as Stack (LIFO)
    cout << "--- Using Deque as Stack ---" << endl;
    Deque stack(10);
    cout << "Push: 100, 200, 300" << endl;
    stack.push(100);
    stack.push(200);
    stack.push(300);
    
    cout << "Stack (deque): ";
    stack.display();
    
    cout << "Pop: " << stack.pop() << endl;
    cout << "Pop: " << stack.pop() << endl;
    cout << "Stack after pops: ";
    stack.display();
    cout << endl;
    
    // Demonstrate as Queue (FIFO)
    cout << "--- Using Deque as Queue ---" << endl;
    Deque queue(10);
    cout << "Enqueue: 100, 200, 300" << endl;
    queue.enqueue(100);
    queue.enqueue(200);
    queue.enqueue(300);
    
    cout << "Queue (deque): ";
    queue.display();
    
    cout << "Dequeue: " << queue.dequeue() << endl;
    cout << "Dequeue: " << queue.dequeue() << endl;
    cout << "Queue after dequeues: ";
    queue.display();
    cout << endl;
    
    // Test overflow
    cout << "--- Deque Overflow Test ---" << endl;
    Deque smallDeque(3);
    smallDeque.insertRear(1);
    smallDeque.insertRear(2);
    smallDeque.insertRear(3);
    
    cout << "Attempting to insert to full deque..." << endl;
    try {
        smallDeque.insertRear(4);
    } catch (const overflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Test underflow
    cout << "--- Deque Underflow Test ---" << endl;
    deque.clear();
    cout << "After clear - Is empty? " << (deque.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "Attempting to delete from empty deque..." << endl;
    try {
        deque.deleteFront();
    } catch (const underflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Bonus: Sliding Window Maximum
    cout << "--- Bonus: Sliding Window Maximum ---" << endl;
    vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    
    cout << "Array: ";
    for (int n : nums) cout << n << " ";
    cout << endl;
    cout << "Window size k = " << k << endl;
    
    vector<int> maxValues = slidingWindowMax(nums, k);
    cout << "Maximum in each window: ";
    for (int m : maxValues) cout << m << " ";
    cout << endl;
    cout << "\nExpected: 3 3 5 5 6 7" << endl;
    cout << "(Windows: [1,3,-1]=3, [3,-1,-3]=3, [-1,-3,5]=5, ...)" << endl;
    
    return 0;
}
