#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <stdexcept>
#include <functional>
#include <iostream>

// ============================================================================
// MaxHeap - Parent is always greater than or equal to children
// ============================================================================
template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;
    
    // ========== INDEX HELPERS ==========
    
    // TODO: Get parent index of node at index i
    // Formula: (i - 1) / 2
    int parent(int i) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get left child index of node at index i
    // Formula: 2 * i + 1
    int leftChild(int i) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get right child index of node at index i
    // Formula: 2 * i + 2
    int rightChild(int i) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // Check if index has a parent
    bool hasParent(int i) const { return i > 0; }
    
    // Check if index has left child
    bool hasLeftChild(int i) const { return leftChild(i) < heap.size(); }
    
    // Check if index has right child
    bool hasRightChild(int i) const { return rightChild(i) < heap.size(); }
    
    // ========== HEAPIFY OPERATIONS ==========
    
    // TODO: Bubble Up (Sift Up) - used after insertion
    // Move element at index up until heap property is restored
    // For max-heap: if current > parent, swap and continue
    void bubbleUp(int index) {
        // YOUR CODE HERE
        // While has parent and current > parent:
        //   Swap with parent
        //   Move up to parent's index
    }
    
    // TODO: Bubble Down (Sift Down) - used after extraction
    // Move element at index down until heap property is restored
    // For max-heap: swap with larger child if current < child
    void bubbleDown(int index) {
        // YOUR CODE HERE
        // While has left child:
        //   Find larger child (compare left and right if both exist)
        //   If current >= larger child, we're done
        //   Otherwise, swap with larger child and continue down
    }
    
public:
    MaxHeap() = default;
    
    // Construct heap from vector (heapify)
    explicit MaxHeap(const std::vector<T>& elements) {
        heap = elements;
        buildHeap();
    }
    
    // TODO: Build heap from existing array - O(n) operation
    // Start from last non-leaf node and bubble down each node
    void buildHeap() {
        // YOUR CODE HERE
        // Last non-leaf index = (size / 2) - 1
        // For i from last non-leaf down to 0:
        //   bubbleDown(i)
    }
    
    // TODO: Insert element into heap
    // Add to end, then bubble up
    void insert(const T& value) {
        // YOUR CODE HERE
        // 1. Add to end of vector
        // 2. Bubble up from last index
    }
    
    // TODO: Remove and return maximum element
    // Replace root with last element, then bubble down
    T extractMax() {
        if (isEmpty()) {
            throw std::runtime_error("Heap is empty");
        }
        
        // YOUR CODE HERE
        // 1. Store root value
        // 2. Move last element to root
        // 3. Remove last element
        // 4. Bubble down from root
        // 5. Return stored root value
        
        return T{};
    }
    
    // Return maximum element without removing
    T peek() const {
        if (isEmpty()) {
            throw std::runtime_error("Heap is empty");
        }
        return heap[0];
    }
    
    // Check if heap is empty
    bool isEmpty() const { return heap.empty(); }
    
    // Get number of elements
    size_t size() const { return heap.size(); }
    
    // Clear the heap
    void clear() { heap.clear(); }
    
    // Display heap as array
    void printArray() const {
        std::cout << "[";
        for (size_t i = 0; i < heap.size(); ++i) {
            std::cout << heap[i];
            if (i < heap.size() - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
    
    // Display heap as tree (visual representation)
    void printTree() const {
        if (isEmpty()) {
            std::cout << "(empty heap)" << std::endl;
            return;
        }
        printTreeHelper(0, "", false);
    }
    
private:
    void printTreeHelper(int index, std::string prefix, bool isLeft) const {
        if (index >= heap.size()) return;
        
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << heap[index] << std::endl;
        
        int left = leftChild(index);
        int right = rightChild(index);
        
        if (left < heap.size()) {
            printTreeHelper(left, prefix + (isLeft ? "│   " : "    "), right < heap.size());
        }
        if (right < heap.size()) {
            printTreeHelper(right, prefix + (isLeft ? "│   " : "    "), false);
        }
    }
};

// ============================================================================
// MinHeap - Parent is always less than or equal to children
// ============================================================================
template <typename T>
class MinHeap {
private:
    std::vector<T> heap;
    
    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return 2 * i + 1; }
    int rightChild(int i) const { return 2 * i + 2; }
    
    bool hasParent(int i) const { return i > 0; }
    bool hasLeftChild(int i) const { return leftChild(i) < heap.size(); }
    bool hasRightChild(int i) const { return rightChild(i) < heap.size(); }
    
    // TODO: Bubble Up for min-heap
    // For min-heap: if current < parent, swap and continue
    void bubbleUp(int index) {
        // YOUR CODE HERE
    }
    
    // TODO: Bubble Down for min-heap
    // For min-heap: swap with smaller child if current > child
    void bubbleDown(int index) {
        // YOUR CODE HERE
    }
    
public:
    MinHeap() = default;
    
    explicit MinHeap(const std::vector<T>& elements) {
        heap = elements;
        buildHeap();
    }
    
    void buildHeap() {
        for (int i = (heap.size() / 2) - 1; i >= 0; --i) {
            bubbleDown(i);
        }
    }
    
    // TODO: Insert into min-heap
    void insert(const T& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Extract minimum element
    T extractMin() {
        if (isEmpty()) {
            throw std::runtime_error("Heap is empty");
        }
        // YOUR CODE HERE
        return T{};
    }
    
    T peek() const {
        if (isEmpty()) throw std::runtime_error("Heap is empty");
        return heap[0];
    }
    
    bool isEmpty() const { return heap.empty(); }
    size_t size() const { return heap.size(); }
    void clear() { heap.clear(); }
    
    void printArray() const {
        std::cout << "[";
        for (size_t i = 0; i < heap.size(); ++i) {
            std::cout << heap[i];
            if (i < heap.size() - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
};

// ============================================================================
// Priority Queue using Heap (with custom comparator support)
// ============================================================================
template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
private:
    std::vector<T> heap;
    Compare comp;  // Comparator for priority
    
    int parent(int i) const { return (i - 1) / 2; }
    int leftChild(int i) const { return 2 * i + 1; }
    int rightChild(int i) const { return 2 * i + 2; }
    
    void bubbleUp(int index) {
        while (index > 0 && comp(heap[parent(index)], heap[index])) {
            std::swap(heap[index], heap[parent(index)]);
            index = parent(index);
        }
    }
    
    void bubbleDown(int index) {
        int size = heap.size();
        while (leftChild(index) < size) {
            int highestPriority = index;
            int left = leftChild(index);
            int right = rightChild(index);
            
            if (comp(heap[highestPriority], heap[left])) {
                highestPriority = left;
            }
            if (right < size && comp(heap[highestPriority], heap[right])) {
                highestPriority = right;
            }
            
            if (highestPriority == index) break;
            
            std::swap(heap[index], heap[highestPriority]);
            index = highestPriority;
        }
    }
    
public:
    PriorityQueue() = default;
    explicit PriorityQueue(Compare c) : comp(c) {}
    
    void push(const T& value) {
        heap.push_back(value);
        bubbleUp(heap.size() - 1);
    }
    
    T pop() {
        if (isEmpty()) throw std::runtime_error("Queue is empty");
        T result = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!isEmpty()) bubbleDown(0);
        return result;
    }
    
    const T& top() const {
        if (isEmpty()) throw std::runtime_error("Queue is empty");
        return heap[0];
    }
    
    bool isEmpty() const { return heap.empty(); }
    size_t size() const { return heap.size(); }
};

// ============================================================================
// Heap Sort Implementation
// ============================================================================

// TODO: Implement heapSort
// 1. Build max-heap from array
// 2. Repeatedly extract max and place at end
template <typename T>
void heapSort(std::vector<T>& arr) {
    // YOUR CODE HERE
    // Hint: You can use MaxHeap class or implement in-place
}

// TODO: Find k largest elements using min-heap of size k
template <typename T>
std::vector<T> kLargest(const std::vector<T>& arr, int k) {
    std::vector<T> result;
    // YOUR CODE HERE
    // Use a min-heap of size k
    // The heap will contain the k largest elements seen so far
    return result;
}

// TODO: Find k smallest elements using max-heap of size k
template <typename T>
std::vector<T> kSmallest(const std::vector<T>& arr, int k) {
    std::vector<T> result;
    // YOUR CODE HERE
    return result;
}

#endif // HEAP_H
