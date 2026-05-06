/**
 * Day 63: std::deque - Double-Ended Queue
 * 
 * std::deque provides fast insertion/deletion at both ends
 * while still supporting random access like vector.
 */

#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
#include <string>

// Helper function to print a deque
template<typename T>
void printDeque(const std::string& label, const std::deque<T>& dq) {
    std::cout << label << ": [ ";
    for (const auto& elem : dq) {
        std::cout << elem << " ";
    }
    std::cout << "]" << std::endl;
}

// ============== Task 1: Deque Basics ==============

void demonstrateDequeBasics() {
    std::cout << "=== Task 1: Deque Basics ===\n";
    
    // TODO: Create a deque of integers with initial values {3, 4, 5}
    // std::deque<int> dq = {3, 4, 5};
    
    // TODO: Add elements to the front: 2, then 1
    // dq.push_front(2);
    // dq.push_front(1);
    
    // TODO: Add elements to the back: 6, then 7
    // dq.push_back(6);
    // dq.push_back(7);
    
    // TODO: Print the deque (should be: 1 2 3 4 5 6 7)
    
    // TODO: Access elements using [] and at()
    // std::cout << "First element: " << dq[0] << std::endl;
    // std::cout << "Element at index 3: " << dq.at(3) << std::endl;
    
    // TODO: Access front and back
    // std::cout << "Front: " << dq.front() << std::endl;
    // std::cout << "Back: " << dq.back() << std::endl;
    
    // TODO: Remove from front and back
    // dq.pop_front();
    // dq.pop_back();
    
    // TODO: Print size
    // std::cout << "Size: " << dq.size() << std::endl;
    
    // TODO: Print final deque
    
    std::cout << std::endl;
}

// ============== Task 2: Deque as a Fixed-Size Buffer ==============

class FixedBuffer {
private:
    std::deque<int> buffer;
    size_t maxSize;
    
public:
    // TODO: Implement constructor
    // FixedBuffer(size_t size) : maxSize(size) {}
    
    // TODO: Implement add() - adds to front, removes oldest from back if full
    // void add(int value) {
    //     buffer.push_front(value);
    //     if (buffer.size() > maxSize) {
    //         buffer.pop_back();
    //     }
    // }
    
    // TODO: Implement print()
    // void print() const {
    //     std::cout << "Buffer: [ ";
    //     for (const auto& elem : buffer) {
    //         std::cout << elem << " ";
    //     }
    //     std::cout << "]" << std::endl;
    // }
    
    // TODO: Implement getOldest() and getNewest()
    // int getOldest() const { return buffer.back(); }
    // int getNewest() const { return buffer.front(); }
    
    // TODO: Implement size()
    // size_t size() const { return buffer.size(); }
};

void demonstrateFixedBuffer() {
    std::cout << "=== Task 2: Deque as Fixed-Size Buffer ===\n";
    
    // TODO: Create a buffer with max size 5
    // FixedBuffer buffer(5);
    
    // TODO: Add values 1 through 8, printing buffer after each add
    // for (int i = 1; i <= 8; ++i) {
    //     buffer.add(i);
    //     std::cout << "After adding " << i << ": ";
    //     buffer.print();
    // }
    
    // TODO: Print newest and oldest values
    // std::cout << "Newest: " << buffer.getNewest() << std::endl;
    // std::cout << "Oldest: " << buffer.getOldest() << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 3: Sliding Window Maximum ==============

// Given an array and window size k, find maximum in each window position
// Example: arr = {1, 3, -1, -3, 5, 3, 6, 7}, k = 3
// Window positions:    Max:
// [1  3  -1] -3  5  3  6  7    3
//  1 [3  -1  -3] 5  3  6  7    3
//  1  3 [-1  -3  5] 3  6  7    5
//  1  3  -1 [-3  5  3] 6  7    5
//  1  3  -1  -3 [5  3  6] 7    6
//  1  3  -1  -3  5 [3  6  7]   7
// Result: {3, 3, 5, 5, 6, 7}

std::vector<int> slidingWindowMax(const std::vector<int>& nums, int k) {
    std::vector<int> result;
    
    // TODO: Implement sliding window maximum using deque
    // The deque will store indices of potentially maximum elements
    // std::deque<int> dq;  // stores indices
    
    // for (int i = 0; i < nums.size(); ++i) {
    //     // Remove indices that are out of the window
    //     while (!dq.empty() && dq.front() <= i - k) {
    //         dq.pop_front();
    //     }
    //     
    //     // Remove indices whose values are smaller than current
    //     // (they can never be maximum while current element is in window)
    //     while (!dq.empty() && nums[dq.back()] < nums[i]) {
    //         dq.pop_back();
    //     }
    //     
    //     dq.push_back(i);
    //     
    //     // Start recording results once we have a full window
    //     if (i >= k - 1) {
    //         result.push_back(nums[dq.front()]);
    //     }
    // }
    
    return result;
}

void demonstrateSlidingWindow() {
    std::cout << "=== Task 3: Sliding Window Maximum ===\n";
    
    // TODO: Create test array
    // std::vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    // int k = 3;
    
    // TODO: Print the array
    // std::cout << "Array: ";
    // for (int n : nums) std::cout << n << " ";
    // std::cout << "\nWindow size: " << k << std::endl;
    
    // TODO: Call slidingWindowMax and print results
    // auto maxValues = slidingWindowMax(nums, k);
    // std::cout << "Maximums: ";
    // for (int m : maxValues) std::cout << m << " ";
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 4: Deque vs Vector Performance ==============

void demonstrateComparison() {
    std::cout << "=== Task 4: Deque vs Vector Comparison ===\n";
    
    std::cout << "\nKey Differences:\n";
    std::cout << "┌─────────────────────┬──────────────────┬──────────────────┐\n";
    std::cout << "│ Operation           │ std::vector      │ std::deque       │\n";
    std::cout << "├─────────────────────┼──────────────────┼──────────────────┤\n";
    std::cout << "│ push_back()         │ O(1) amortized   │ O(1)             │\n";
    std::cout << "│ push_front()        │ O(n) - SLOW!     │ O(1) - FAST!     │\n";
    std::cout << "│ Random access       │ O(1) - fastest   │ O(1) - slower    │\n";
    std::cout << "│ Memory              │ Contiguous       │ Chunked          │\n";
    std::cout << "│ reserve()/capacity()│ Yes              │ No               │\n";
    std::cout << "│ Iterator invalidation│ On reallocation │ Only middle ops  │\n";
    std::cout << "└─────────────────────┴──────────────────┴──────────────────┘\n";
    
    // TODO: Demonstrate push_front performance difference
    // const int N = 100000;
    // 
    // // Vector - push_front (slow)
    // auto start = std::chrono::high_resolution_clock::now();
    // std::vector<int> vec;
    // for (int i = 0; i < 1000; ++i) {
    //     vec.insert(vec.begin(), i);  // O(n) each time!
    // }
    // auto vec_time = std::chrono::high_resolution_clock::now() - start;
    // 
    // // Deque - push_front (fast)
    // start = std::chrono::high_resolution_clock::now();
    // std::deque<int> dq;
    // for (int i = 0; i < 1000; ++i) {
    //     dq.push_front(i);  // O(1)
    // }
    // auto dq_time = std::chrono::high_resolution_clock::now() - start;
    
    std::cout << std::endl;
}

// ============== Bonus: Palindrome Checker ==============

bool isPalindrome(const std::string& str) {
    // TODO: Implement using deque
    // 1. Push all characters to deque
    // 2. Compare and pop from both ends
    
    // std::deque<char> dq;
    // 
    // // Add all alphanumeric characters (lowercase) to deque
    // for (char c : str) {
    //     if (std::isalnum(c)) {
    //         dq.push_back(std::tolower(c));
    //     }
    // }
    // 
    // // Compare from both ends
    // while (dq.size() > 1) {
    //     if (dq.front() != dq.back()) {
    //         return false;
    //     }
    //     dq.pop_front();
    //     dq.pop_back();
    // }
    // 
    // return true;
    
    return false;  // Placeholder
}

void demonstratePalindrome() {
    std::cout << "=== Bonus: Palindrome Checker ===\n";
    
    // TODO: Test with various strings
    // std::vector<std::string> tests = {
    //     "A man a plan a canal Panama",
    //     "race a car",
    //     "Was it a car or a cat I saw",
    //     "hello"
    // };
    // 
    // for (const auto& s : tests) {
    //     std::cout << "\"" << s << "\" is "
    //               << (isPalindrome(s) ? "" : "NOT ")
    //               << "a palindrome" << std::endl;
    // }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 63: std::deque - Double-Ended Queue\n";
    std::cout << "========================================\n\n";
    
    demonstrateDequeBasics();
    demonstrateFixedBuffer();
    demonstrateSlidingWindow();
    demonstrateComparison();
    demonstratePalindrome();
    
    return 0;
}
