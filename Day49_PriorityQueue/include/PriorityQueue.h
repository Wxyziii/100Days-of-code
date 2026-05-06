#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <iostream>
#include <vector>
#include <stdexcept>

class MaxHeap {
private:
    std::vector<int> heap;
    
    // Helper methods
    int parent(int index) const;
    int leftChild(int index) const;
    int rightChild(int index) const;
    
    void bubbleUp(int index);
    void bubbleDown(int index);
    void swap(int i, int j);

public:
    // Constructor
    MaxHeap();
    
    // Build heap from array
    MaxHeap(const std::vector<int>& arr);
    
    // Core operations
    void insert(int value);
    int extractMax();
    int getMax() const;
    int peek() const;  // Alias for getMax
    
    // Status checks
    bool isEmpty() const;
    int size() const;
    
    // Display
    void display() const;
    void displayTree() const;  // Visual tree representation
    
    // Clear
    void clear();
    
    // Bonus methods
    void changeKey(int index, int newValue);
    void deleteKey(int index);
    static void heapSort(std::vector<int>& arr);
};

// Min-Heap variant
class MinHeap {
private:
    std::vector<int> heap;
    
    int parent(int index) const;
    int leftChild(int index) const;
    int rightChild(int index) const;
    
    void bubbleUp(int index);
    void bubbleDown(int index);
    void swap(int i, int j);

public:
    MinHeap();
    MinHeap(const std::vector<int>& arr);
    
    void insert(int value);
    int extractMin();
    int getMin() const;
    
    bool isEmpty() const;
    int size() const;
    void display() const;
};

#endif // PRIORITY_QUEUE_H
