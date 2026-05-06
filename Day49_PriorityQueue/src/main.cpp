#include "PriorityQueue.h"
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// =============================================================================
// MaxHeap - Helper Index Methods
// =============================================================================
int MaxHeap::parent(int index) const {
    // TODO: Return parent index: (index - 1) / 2
    return 0;
}

int MaxHeap::leftChild(int index) const {
    // TODO: Return left child index: 2 * index + 1
    return 0;
}

int MaxHeap::rightChild(int index) const {
    // TODO: Return right child index: 2 * index + 2
    return 0;
}

void MaxHeap::swap(int i, int j) {
    // TODO: Swap elements at indices i and j
}

// =============================================================================
// MaxHeap - Bubble Up (used after insertion)
// =============================================================================
void MaxHeap::bubbleUp(int index) {
    // TODO: While index > 0 AND heap[index] > heap[parent(index)]:
    //       - Swap with parent
    //       - Move index to parent
    //
    // This restores heap property after insertion at the end
}

// =============================================================================
// MaxHeap - Bubble Down (used after extraction)
// =============================================================================
void MaxHeap::bubbleDown(int index) {
    // TODO: While index has at least one child:
    //       - Find the larger child
    //       - If heap[index] >= larger child, we're done
    //       - Otherwise, swap with larger child and continue
    //
    // Algorithm:
    // 1. Calculate left and right child indices
    // 2. Find largest among current, left child, right child
    // 3. If largest is not current, swap and recurse/continue
}

// =============================================================================
// MaxHeap - Constructor
// =============================================================================
MaxHeap::MaxHeap() {
    // TODO: Initialize empty heap (vector starts empty automatically)
}

// =============================================================================
// MaxHeap - Build from Array (Bonus: O(n) method)
// =============================================================================
MaxHeap::MaxHeap(const vector<int>& arr) {
    // TODO: Copy array to heap
    // TODO: Build heap using bottom-up approach:
    //       - Start from last non-leaf node: (size/2 - 1)
    //       - Call bubbleDown for each node going backward to 0
    //
    // This builds heap in O(n) time instead of O(n log n)
}

// =============================================================================
// MaxHeap - Insert - O(log n)
// =============================================================================
void MaxHeap::insert(int value) {
    // TODO: Add value at end of heap (push_back)
    // TODO: Call bubbleUp on the new element's index
}

// =============================================================================
// MaxHeap - Extract Max - O(log n)
// =============================================================================
int MaxHeap::extractMax() {
    // TODO: Check if heap is empty - throw underflow_error if so
    // TODO: Store max value (heap[0])
    // TODO: Move last element to root
    // TODO: Remove last element (pop_back)
    // TODO: If heap not empty, call bubbleDown(0)
    // TODO: Return the stored max value
    return 0;
}

// =============================================================================
// MaxHeap - Get Max / Peek - O(1)
// =============================================================================
int MaxHeap::getMax() const {
    // TODO: Check if heap is empty - throw underflow_error if so
    // TODO: Return heap[0]
    return 0;
}

int MaxHeap::peek() const {
    // TODO: Call getMax()
    return getMax();
}

// =============================================================================
// MaxHeap - Status Checks
// =============================================================================
bool MaxHeap::isEmpty() const {
    // TODO: Return true if heap is empty
    return true;
}

int MaxHeap::size() const {
    // TODO: Return heap size
    return 0;
}

// =============================================================================
// MaxHeap - Display
// =============================================================================
void MaxHeap::display() const {
    // TODO: Print heap array
    // Format: "Heap: 50 30 40 10 20 35 15"
}

void MaxHeap::displayTree() const {
    // TODO: Print heap as a tree (bonus visual)
    // This is tricky - need to calculate spacing based on tree height
    // 
    // Example output for [50, 30, 40, 10, 20]:
    //      50
    //    /    \
    //   30    40
    //  /  \
    // 10  20
}

// =============================================================================
// MaxHeap - Clear
// =============================================================================
void MaxHeap::clear() {
    // TODO: Clear the heap vector
}

// =============================================================================
// MaxHeap - BONUS: Change Key
// =============================================================================
void MaxHeap::changeKey(int index, int newValue) {
    // TODO: Check if index is valid
    // TODO: Get old value
    // TODO: Set new value at index
    // TODO: If newValue > oldValue, bubbleUp(index)
    // TODO: If newValue < oldValue, bubbleDown(index)
}

// =============================================================================
// MaxHeap - BONUS: Delete Key
// =============================================================================
void MaxHeap::deleteKey(int index) {
    // TODO: Check if index is valid
    // TODO: Increase key to infinity (INT_MAX)
    // TODO: BubbleUp to bring it to root
    // TODO: ExtractMax to remove it
}

// =============================================================================
// MaxHeap - BONUS: Heap Sort
// =============================================================================
void MaxHeap::heapSort(vector<int>& arr) {
    // TODO: Implement heap sort
    // 
    // Algorithm:
    // 1. Build a max-heap from the array
    // 2. Repeatedly extract max and place at end:
    //    - Swap heap[0] with heap[size-1]
    //    - Reduce heap size by 1
    //    - BubbleDown on root
    // 3. Array is now sorted in ascending order
}

// =============================================================================
// MinHeap Implementation
// =============================================================================
int MinHeap::parent(int index) const {
    // TODO: Return parent index
    return 0;
}

int MinHeap::leftChild(int index) const {
    // TODO: Return left child index
    return 0;
}

int MinHeap::rightChild(int index) const {
    // TODO: Return right child index
    return 0;
}

void MinHeap::swap(int i, int j) {
    // TODO: Swap elements
}

void MinHeap::bubbleUp(int index) {
    // TODO: Similar to MaxHeap, but compare with < instead of >
}

void MinHeap::bubbleDown(int index) {
    // TODO: Similar to MaxHeap, but find SMALLER child
}

MinHeap::MinHeap() {
    // TODO: Initialize
}

MinHeap::MinHeap(const vector<int>& arr) {
    // TODO: Build min-heap from array
}

void MinHeap::insert(int value) {
    // TODO: Insert and bubbleUp
}

int MinHeap::extractMin() {
    // TODO: Extract minimum element
    return 0;
}

int MinHeap::getMin() const {
    // TODO: Return minimum (root)
    return 0;
}

bool MinHeap::isEmpty() const {
    return heap.empty();
}

int MinHeap::size() const {
    return heap.size();
}

void MinHeap::display() const {
    // TODO: Display heap
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 49: Priority Queue using Heap =====" << endl << endl;
    
    // Test MaxHeap
    cout << "--- Max-Heap Operations ---" << endl;
    MaxHeap maxHeap;
    
    cout << "Inserting: 10, 20, 15, 30, 5, 25" << endl;
    maxHeap.insert(10);
    maxHeap.insert(20);
    maxHeap.insert(15);
    maxHeap.insert(30);
    maxHeap.insert(5);
    maxHeap.insert(25);
    
    maxHeap.display();
    cout << "Max element: " << maxHeap.getMax() << endl;
    cout << "Size: " << maxHeap.size() << endl;
    cout << endl;
    
    // Extract max elements
    cout << "--- Extract Max Operations ---" << endl;
    cout << "Extract max: " << maxHeap.extractMax() << endl;
    maxHeap.display();
    
    cout << "Extract max: " << maxHeap.extractMax() << endl;
    maxHeap.display();
    cout << endl;
    
    // Test building heap from array
    cout << "--- Build Heap from Array ---" << endl;
    vector<int> arr = {3, 1, 6, 5, 2, 4};
    cout << "Original array: ";
    for (int x : arr) cout << x << " ";
    cout << endl;
    
    MaxHeap builtHeap(arr);
    cout << "Built heap: ";
    builtHeap.display();
    cout << endl;
    
    // Test MinHeap
    cout << "--- Min-Heap Operations ---" << endl;
    MinHeap minHeap;
    
    cout << "Inserting: 10, 20, 15, 30, 5, 25" << endl;
    minHeap.insert(10);
    minHeap.insert(20);
    minHeap.insert(15);
    minHeap.insert(30);
    minHeap.insert(5);
    minHeap.insert(25);
    
    minHeap.display();
    cout << "Min element: " << minHeap.getMin() << endl;
    
    cout << "Extract min: " << minHeap.extractMin() << endl;
    minHeap.display();
    cout << endl;
    
    // Test underflow
    cout << "--- Underflow Test ---" << endl;
    MaxHeap emptyHeap;
    cout << "Attempting to extract from empty heap..." << endl;
    try {
        emptyHeap.extractMax();
    } catch (const underflow_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Bonus: Heap Sort
    cout << "--- Bonus: Heap Sort ---" << endl;
    vector<int> unsorted = {64, 34, 25, 12, 22, 11, 90};
    cout << "Unsorted array: ";
    for (int x : unsorted) cout << x << " ";
    cout << endl;
    
    MaxHeap::heapSort(unsorted);
    cout << "Sorted array:   ";
    for (int x : unsorted) cout << x << " ";
    cout << endl << endl;
    
    // Priority Queue simulation
    cout << "--- Priority Queue Simulation ---" << endl;
    cout << "Hospital Emergency Room (higher number = higher priority)" << endl;
    
    MaxHeap emergencyQueue;
    
    // Priority: 1=Low, 5=Critical
    cout << "Patient A arrives (priority 3)" << endl;
    emergencyQueue.insert(3);
    
    cout << "Patient B arrives (priority 5 - critical!)" << endl;
    emergencyQueue.insert(5);
    
    cout << "Patient C arrives (priority 1)" << endl;
    emergencyQueue.insert(1);
    
    cout << "Patient D arrives (priority 4)" << endl;
    emergencyQueue.insert(4);
    
    cout << "\nQueue: ";
    emergencyQueue.display();
    
    cout << "\nServing patients in priority order:" << endl;
    while (!emergencyQueue.isEmpty()) {
        int priority = emergencyQueue.extractMax();
        string urgency;
        if (priority == 5) urgency = "CRITICAL";
        else if (priority == 4) urgency = "High";
        else if (priority == 3) urgency = "Medium";
        else urgency = "Low";
        
        cout << "  Serving patient with priority " << priority 
             << " (" << urgency << ")" << endl;
    }
    
    return 0;
}
