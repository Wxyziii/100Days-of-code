#ifndef SORT_STRATEGY_HPP
#define SORT_STRATEGY_HPP

#include <vector>
#include <string>
#include <memory>
#include <algorithm>

// ============================================
// Strategy Interface
// ============================================

class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(std::vector<int>& data) = 0;
    virtual std::string getName() const = 0;
};

// ============================================
// Concrete Strategies
// ============================================

// TODO: Implement BubbleSort strategy
class BubbleSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) override {
        // TODO: Implement bubble sort algorithm
        // Time complexity: O(n²)
        // Space complexity: O(1)
        // 
        // Algorithm:
        // 1. Compare adjacent elements
        // 2. Swap if in wrong order
        // 3. Repeat until no swaps needed
    }
    
    std::string getName() const override {
        return "Bubble Sort";
    }
};

// TODO: Implement QuickSort strategy
class QuickSort : public SortStrategy {
private:
    int partition(std::vector<int>& data, int low, int high) {
        // TODO: Implement partition function
        // 1. Choose pivot (last element)
        // 2. Place smaller elements left, larger right
        // 3. Return pivot's final position
        return low; // Placeholder
    }
    
    void quickSortHelper(std::vector<int>& data, int low, int high) {
        // TODO: Implement recursive quicksort
        // 1. Base case: low >= high
        // 2. Partition the array
        // 3. Recursively sort left and right partitions
    }
    
public:
    void sort(std::vector<int>& data) override {
        if (!data.empty()) {
            quickSortHelper(data, 0, static_cast<int>(data.size()) - 1);
        }
    }
    
    std::string getName() const override {
        return "Quick Sort";
    }
};

// TODO: Implement MergeSort strategy
class MergeSort : public SortStrategy {
private:
    void merge(std::vector<int>& data, int left, int mid, int right) {
        // TODO: Implement merge function
        // 1. Create temporary arrays for left and right halves
        // 2. Merge them back in sorted order
    }
    
    void mergeSortHelper(std::vector<int>& data, int left, int right) {
        // TODO: Implement recursive merge sort
        // 1. Base case: left >= right
        // 2. Find middle point
        // 3. Recursively sort both halves
        // 4. Merge the sorted halves
    }
    
public:
    void sort(std::vector<int>& data) override {
        if (!data.empty()) {
            mergeSortHelper(data, 0, static_cast<int>(data.size()) - 1);
        }
    }
    
    std::string getName() const override {
        return "Merge Sort";
    }
};

// TODO: Implement InsertionSort strategy (bonus)
class InsertionSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) override {
        // TODO: Implement insertion sort algorithm
        // Good for small or nearly sorted arrays
    }
    
    std::string getName() const override {
        return "Insertion Sort";
    }
};

// ============================================
// Context Class
// ============================================

class Sorter {
private:
    std::unique_ptr<SortStrategy> strategy;
    
public:
    void setStrategy(std::unique_ptr<SortStrategy> s) {
        // TODO: Set the sorting strategy
    }
    
    void sort(std::vector<int>& data) {
        // TODO: Sort using current strategy
        // Handle case where no strategy is set
    }
    
    std::string getCurrentStrategyName() const {
        // TODO: Return name of current strategy or "None"
        return "None";
    }
};

#endif // SORT_STRATEGY_HPP
