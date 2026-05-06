#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include "Heap.h"

// Test MaxHeap basic operations
void testMaxHeapBasics() {
    std::cout << "=== Test MaxHeap Basic Operations ===" << std::endl;
    
    MaxHeap<int> heap;
    
    // Test insert
    std::cout << "Inserting: 40, 70, 50, 90, 60, 30, 80" << std::endl;
    heap.insert(40);
    heap.insert(70);
    heap.insert(50);
    heap.insert(90);
    heap.insert(60);
    heap.insert(30);
    heap.insert(80);
    
    std::cout << "Heap as array: ";
    heap.printArray();
    
    std::cout << "Heap as tree:" << std::endl;
    heap.printTree();
    
    std::cout << "Size: " << heap.size() << std::endl;
    std::cout << "Peek (max): " << heap.peek() << std::endl;
    
    std::cout << std::endl;
}

// Test extractMax
void testExtractMax() {
    std::cout << "=== Test Extract Max ===" << std::endl;
    
    MaxHeap<int> heap;
    std::vector<int> values = {40, 70, 50, 90, 60, 30, 80};
    
    for (int v : values) {
        heap.insert(v);
    }
    
    std::cout << "Initial heap: ";
    heap.printArray();
    
    std::cout << "\nExtracting all elements:" << std::endl;
    while (!heap.isEmpty()) {
        int max = heap.extractMax();
        std::cout << "Extracted: " << max << ", Remaining: ";
        heap.printArray();
    }
    
    // Should be in descending order: 90, 80, 70, 60, 50, 40, 30
    
    std::cout << std::endl;
}

// Test MinHeap
void testMinHeap() {
    std::cout << "=== Test MinHeap ===" << std::endl;
    
    MinHeap<int> heap;
    
    std::cout << "Inserting: 40, 70, 50, 10, 60, 30, 20" << std::endl;
    heap.insert(40);
    heap.insert(70);
    heap.insert(50);
    heap.insert(10);
    heap.insert(60);
    heap.insert(30);
    heap.insert(20);
    
    std::cout << "MinHeap as array: ";
    heap.printArray();
    
    std::cout << "Peek (min): " << heap.peek() << std::endl;
    
    std::cout << "\nExtracting all (should be ascending):" << std::endl;
    while (!heap.isEmpty()) {
        std::cout << heap.extractMin() << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// Test buildHeap (heapify)
void testBuildHeap() {
    std::cout << "=== Test Build Heap (Heapify) ===" << std::endl;
    
    std::vector<int> unsorted = {30, 10, 50, 40, 20, 60, 70};
    
    std::cout << "Unsorted array: ";
    for (int v : unsorted) std::cout << v << " ";
    std::cout << std::endl;
    
    // Build max-heap from unsorted array
    MaxHeap<int> heap(unsorted);
    
    std::cout << "After heapify: ";
    heap.printArray();
    
    std::cout << "Heap tree:" << std::endl;
    heap.printTree();
    
    std::cout << std::endl;
}

// Test heap sort
void testHeapSort() {
    std::cout << "=== Test Heap Sort ===" << std::endl;
    
    std::vector<int> arr = {64, 34, 25, 12, 22, 11, 90, 5};
    
    std::cout << "Before sorting: ";
    for (int v : arr) std::cout << v << " ";
    std::cout << std::endl;
    
    heapSort(arr);
    
    std::cout << "After heap sort: ";
    for (int v : arr) std::cout << v << " ";
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// Test priority queue
void testPriorityQueue() {
    std::cout << "=== Test Priority Queue ===" << std::endl;
    
    // Max priority queue (default with std::less gives max-queue behavior)
    PriorityQueue<int> maxPQ;
    
    std::cout << "Pushing: 30, 10, 50, 20, 40" << std::endl;
    maxPQ.push(30);
    maxPQ.push(10);
    maxPQ.push(50);
    maxPQ.push(20);
    maxPQ.push(40);
    
    std::cout << "Top: " << maxPQ.top() << std::endl;
    
    std::cout << "Popping all:" << std::endl;
    while (!maxPQ.isEmpty()) {
        std::cout << maxPQ.pop() << " ";
    }
    std::cout << std::endl;
    
    // Min priority queue using std::greater
    PriorityQueue<int, std::greater<int>> minPQ;
    
    std::cout << "\nMin priority queue:" << std::endl;
    minPQ.push(30);
    minPQ.push(10);
    minPQ.push(50);
    minPQ.push(20);
    minPQ.push(40);
    
    std::cout << "Popping all (should be ascending):" << std::endl;
    while (!minPQ.isEmpty()) {
        std::cout << minPQ.pop() << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// Test k largest/smallest elements
void testKElements() {
    std::cout << "=== Test K Largest/Smallest Elements ===" << std::endl;
    
    std::vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    
    std::cout << "Array: ";
    for (int v : arr) std::cout << v << " ";
    std::cout << std::endl;
    
    // Test k largest
    auto largest = kLargest(arr, 3);
    std::cout << "3 largest elements: ";
    for (int v : largest) std::cout << v << " ";
    std::cout << std::endl;
    
    // Test k smallest
    auto smallest = kSmallest(arr, 3);
    std::cout << "3 smallest elements: ";
    for (int v : smallest) std::cout << v << " ";
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    MaxHeap<int> heap;
    
    // Empty heap
    std::cout << "Empty heap:" << std::endl;
    std::cout << "  Is empty: " << (heap.isEmpty() ? "yes" : "no") << std::endl;
    std::cout << "  Size: " << heap.size() << std::endl;
    
    // Single element
    heap.insert(42);
    std::cout << "\nSingle element heap:" << std::endl;
    heap.printArray();
    std::cout << "  Extract max: " << heap.extractMax() << std::endl;
    std::cout << "  Is empty now: " << (heap.isEmpty() ? "yes" : "no") << std::endl;
    
    // Duplicate elements
    std::cout << "\nHeap with duplicates:" << std::endl;
    heap.insert(50);
    heap.insert(50);
    heap.insert(50);
    heap.insert(30);
    heap.insert(50);
    heap.printArray();
    
    std::cout << std::endl;
}

// Stress test
void stressTest() {
    std::cout << "=== Stress Test ===" << std::endl;
    
    MaxHeap<int> heap;
    
    // Generate random numbers
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 1000);
    
    const int N = 1000;
    std::vector<int> values;
    
    for (int i = 0; i < N; ++i) {
        values.push_back(dis(gen));
        heap.insert(values.back());
    }
    
    std::cout << "Inserted " << N << " random elements" << std::endl;
    std::cout << "Size: " << heap.size() << std::endl;
    std::cout << "Max: " << heap.peek() << std::endl;
    
    // Extract all and verify sorted order
    std::vector<int> extracted;
    while (!heap.isEmpty()) {
        extracted.push_back(heap.extractMax());
    }
    
    // Check if extracted in descending order
    bool sorted = std::is_sorted(extracted.begin(), extracted.end(), std::greater<int>());
    std::cout << "Extracted in correct order: " << (sorted ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Visual demonstration of heap operations
void visualDemo() {
    std::cout << "=== Visual Demo of Heap Operations ===" << std::endl;
    
    MaxHeap<int> heap;
    
    std::cout << "Building heap step by step:" << std::endl;
    
    std::vector<int> values = {10, 20, 15, 30, 25};
    for (int v : values) {
        std::cout << "\n--- Insert " << v << " ---" << std::endl;
        heap.insert(v);
        heap.printTree();
    }
    
    std::cout << "\n--- Extracting max ---" << std::endl;
    std::cout << "Extracted: " << heap.extractMax() << std::endl;
    heap.printTree();
    
    std::cout << "\n--- Extracting max again ---" << std::endl;
    std::cout << "Extracted: " << heap.extractMax() << std::endl;
    heap.printTree();
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 57: Heap Data Structure" << std::endl;
    std::cout << "===========================" << std::endl << std::endl;
    
    testMaxHeapBasics();
    testExtractMax();
    testMinHeap();
    testBuildHeap();
    testHeapSort();
    testPriorityQueue();
    testKElements();
    testEdgeCases();
    stressTest();
    visualDemo();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
