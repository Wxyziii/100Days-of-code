/**
 * Day 69: Iterators - Types and Usage
 * 
 * Iterators are the glue between containers and algorithms.
 * They provide a uniform way to access elements regardless of container type.
 */

#include <iostream>
#include <vector>
#include <list>
#include <forward_list>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <iterator>  // for iterator utilities
#include <numeric>
#include <sstream>

// ============== Task 1: Iterator Categories ==============

void demonstrateIteratorCategories() {
    std::cout << "=== Task 1: Iterator Categories ===\n";
    
    std::cout << "Iterator hierarchy (weakest to strongest):\n";
    std::cout << "  Input/Output -> Forward -> Bidirectional -> Random Access\n\n";
    
    // --- Random Access Iterator (vector, deque, array) ---
    std::cout << "--- Random Access Iterator (vector) ---\n";
    // TODO: Demonstrate random access capabilities
    // std::vector<int> vec = {10, 20, 30, 40, 50};
    // 
    // auto it = vec.begin();
    // std::cout << "it[0]: " << it[0] << std::endl;      // Subscript
    // std::cout << "it + 2: " << *(it + 2) << std::endl; // Addition
    // std::cout << "it[3]: " << it[3] << std::endl;      // Jump anywhere
    // 
    // auto it2 = vec.end();
    // std::cout << "Distance: " << (it2 - it) << std::endl;  // Subtraction
    // std::cout << "it < it2: " << (it < it2) << std::endl;  // Comparison
    
    // --- Bidirectional Iterator (list, set, map) ---
    std::cout << "\n--- Bidirectional Iterator (list) ---\n";
    // TODO: Show bidirectional but not random access
    // std::list<int> lst = {10, 20, 30, 40, 50};
    // 
    // auto lit = lst.begin();
    // ++lit;  // Move forward - OK
    // --lit;  // Move backward - OK
    // // lit + 2;  // ERROR! No random access
    // // lit[2];   // ERROR! No subscript
    // 
    // // To move multiple positions, use std::advance
    // std::advance(lit, 3);  // Move 3 positions forward
    // std::cout << "After advance(3): " << *lit << std::endl;
    
    // --- Forward Iterator (forward_list, unordered containers) ---
    std::cout << "\n--- Forward Iterator (forward_list) ---\n";
    // TODO: Show forward-only iteration
    // std::forward_list<int> flist = {10, 20, 30, 40, 50};
    // 
    // auto fit = flist.begin();
    // ++fit;  // Forward - OK
    // // --fit;  // ERROR! No backward movement
    // 
    // std::cout << "Forward-only traversal: ";
    // for (auto it = flist.begin(); it != flist.end(); ++it) {
    //     std::cout << *it << " ";
    // }
    // std::cout << std::endl;
    
    // --- Input/Output Iterator (streams) ---
    std::cout << "\n--- Input/Output Iterator (streams) ---\n";
    std::cout << "  Input: Can read, single-pass only\n";
    std::cout << "  Output: Can write, single-pass only\n";
    
    std::cout << std::endl;
}

// ============== Task 2: Basic Iterator Operations ==============

void demonstrateIteratorOperations() {
    std::cout << "=== Task 2: Basic Iterator Operations ===\n";
    
    // --- Basic traversal ---
    std::cout << "--- Forward Traversal ---\n";
    // TODO: Traverse with iterators
    // std::vector<int> numbers = {1, 2, 3, 4, 5};
    // 
    // std::cout << "Forward: ";
    // for (auto it = numbers.begin(); it != numbers.end(); ++it) {
    //     std::cout << *it << " ";
    // }
    // std::cout << std::endl;
    
    // --- Reverse traversal ---
    std::cout << "\n--- Reverse Traversal ---\n";
    // TODO: Use reverse iterators
    // std::cout << "Reverse: ";
    // for (auto rit = numbers.rbegin(); rit != numbers.rend(); ++rit) {
    //     std::cout << *rit << " ";
    // }
    // std::cout << std::endl;
    
    // --- std::next() and std::prev() ---
    std::cout << "\n--- std::next() and std::prev() ---\n";
    // TODO: Use next and prev
    // auto it = numbers.begin();
    // auto next2 = std::next(it, 2);  // 2 positions forward
    // std::cout << "begin + 2: " << *next2 << std::endl;
    // 
    // auto it2 = numbers.end();
    // auto prev2 = std::prev(it2, 2);  // 2 positions backward
    // std::cout << "end - 2: " << *prev2 << std::endl;
    
    // --- std::advance() ---
    std::cout << "\n--- std::advance() ---\n";
    // TODO: Modify iterator in-place
    // auto it3 = numbers.begin();
    // std::advance(it3, 3);  // Moves it3 forward 3 positions
    // std::cout << "After advance(3): " << *it3 << std::endl;
    // 
    // std::advance(it3, -2);  // Can go backward too (for bidirectional)
    // std::cout << "After advance(-2): " << *it3 << std::endl;
    
    // --- std::distance() ---
    std::cout << "\n--- std::distance() ---\n";
    // TODO: Calculate distance between iterators
    // auto first = numbers.begin();
    // auto last = numbers.end();
    // std::cout << "Distance begin to end: " << std::distance(first, last) << std::endl;
    // 
    // auto it4 = std::find(numbers.begin(), numbers.end(), 3);
    // std::cout << "Distance to 3: " << std::distance(numbers.begin(), it4) << std::endl;
    
    // --- Modifying through iterators ---
    std::cout << "\n--- Modifying Through Iterators ---\n";
    // TODO: Modify elements via iterators
    // std::vector<int> data = {1, 2, 3, 4, 5};
    // 
    // // Double each element
    // for (auto it = data.begin(); it != data.end(); ++it) {
    //     *it *= 2;
    // }
    // 
    // std::cout << "After doubling: ";
    // for (int n : data) std::cout << n << " ";
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 3: Insert Iterators ==============

void demonstrateInsertIterators() {
    std::cout << "=== Task 3: Insert Iterators ===\n";
    
    // --- back_inserter ---
    std::cout << "--- back_inserter (calls push_back) ---\n";
    // TODO: Use back_inserter with algorithm
    // std::vector<int> src = {1, 2, 3, 4, 5};
    // std::vector<int> dest;
    // 
    // // Copy using back_inserter (adds to back)
    // std::copy(src.begin(), src.end(), std::back_inserter(dest));
    // 
    // std::cout << "Copied to dest: ";
    // for (int n : dest) std::cout << n << " ";
    // std::cout << std::endl;
    // 
    // // Transform and insert
    // std::vector<int> squared;
    // std::transform(src.begin(), src.end(), std::back_inserter(squared),
    //                [](int x) { return x * x; });
    // 
    // std::cout << "Squared: ";
    // for (int n : squared) std::cout << n << " ";
    // std::cout << std::endl;
    
    // --- front_inserter ---
    std::cout << "\n--- front_inserter (calls push_front) ---\n";
    // TODO: Use front_inserter (requires deque or list)
    // std::list<int> lst;
    // std::vector<int> nums = {1, 2, 3, 4, 5};
    // 
    // std::copy(nums.begin(), nums.end(), std::front_inserter(lst));
    // 
    // std::cout << "Front-inserted (reversed): ";
    // for (int n : lst) std::cout << n << " ";  // 5 4 3 2 1
    // std::cout << std::endl;
    
    // --- inserter ---
    std::cout << "\n--- inserter (calls insert at position) ---\n";
    // TODO: Use inserter at specific position
    // std::vector<int> vec = {1, 2, 10, 11, 12};
    // std::vector<int> toInsert = {3, 4, 5, 6, 7, 8, 9};
    // 
    // // Insert at position 2 (before 10)
    // auto pos = vec.begin() + 2;
    // std::copy(toInsert.begin(), toInsert.end(), std::inserter(vec, pos));
    // 
    // std::cout << "After inserting at position 2: ";
    // for (int n : vec) std::cout << n << " ";
    // std::cout << std::endl;
    
    // --- Insert iterator with set ---
    std::cout << "\n--- inserter with set ---\n";
    // TODO: Copy to set using inserter
    // std::set<int> s;
    // std::vector<int> values = {3, 1, 4, 1, 5, 9, 2, 6};
    // 
    // std::copy(values.begin(), values.end(), std::inserter(s, s.begin()));
    // 
    // std::cout << "Set (sorted, unique): ";
    // for (int n : s) std::cout << n << " ";
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 4: Stream Iterators ==============

void demonstrateStreamIterators() {
    std::cout << "=== Task 4: Stream Iterators ===\n";
    
    // --- ostream_iterator (output) ---
    std::cout << "--- ostream_iterator ---\n";
    // TODO: Write to cout using iterator
    // std::vector<int> numbers = {1, 2, 3, 4, 5};
    // 
    // std::cout << "Using ostream_iterator: ";
    // std::copy(numbers.begin(), numbers.end(),
    //           std::ostream_iterator<int>(std::cout, " "));
    // std::cout << std::endl;
    // 
    // // With different delimiter
    // std::cout << "With comma delimiter: ";
    // std::copy(numbers.begin(), numbers.end(),
    //           std::ostream_iterator<int>(std::cout, ", "));
    // std::cout << std::endl;
    
    // --- istream_iterator (input) ---
    std::cout << "\n--- istream_iterator ---\n";
    // TODO: Read from stringstream using iterator
    // std::istringstream iss("10 20 30 40 50");
    // std::vector<int> values;
    // 
    // std::copy(std::istream_iterator<int>(iss),
    //           std::istream_iterator<int>(),  // End iterator (default)
    //           std::back_inserter(values));
    // 
    // std::cout << "Read from stream: ";
    // for (int n : values) std::cout << n << " ";
    // std::cout << std::endl;
    
    // --- Reading strings ---
    std::cout << "\n--- Reading Words from Stream ---\n";
    // TODO: Read words
    // std::istringstream words("hello world from stream iterator");
    // std::vector<std::string> wordVec(
    //     std::istream_iterator<std::string>(words),
    //     std::istream_iterator<std::string>()
    // );
    // 
    // std::cout << "Words: ";
    // for (const auto& w : wordVec) std::cout << "[" << w << "] ";
    // std::cout << std::endl;
    
    // --- Copy between streams ---
    std::cout << "\n--- Copy Stream to Stream ---\n";
    // TODO: Transform and output
    // std::istringstream input("1 2 3 4 5");
    // std::cout << "Doubled: ";
    // std::transform(std::istream_iterator<int>(input),
    //                std::istream_iterator<int>(),
    //                std::ostream_iterator<int>(std::cout, " "),
    //                [](int x) { return x * 2; });
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Bonus: Custom Iterator ==============

// Simple Range class with custom iterators
class Range {
    int start_, end_;
    
public:
    Range(int start, int end) : start_(start), end_(end) {}
    
    // Simple iterator for Range
    class Iterator {
        int current_;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = int*;
        using reference = int&;
        
        Iterator(int val) : current_(val) {}
        
        int operator*() const { return current_; }
        Iterator& operator++() { ++current_; return *this; }
        Iterator operator++(int) { Iterator tmp = *this; ++current_; return tmp; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };
    
    Iterator begin() const { return Iterator(start_); }
    Iterator end() const { return Iterator(end_); }
};

void demonstrateCustomIterator() {
    std::cout << "=== Bonus: Custom Iterator ===\n";
    
    // TODO: Use the Range class with custom iterator
    // Range range(1, 10);
    // 
    // std::cout << "Range 1 to 10: ";
    // for (int n : range) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    // 
    // // Works with algorithms!
    // std::cout << "Sum: " << std::accumulate(range.begin(), range.end(), 0) << std::endl;
    // 
    // // Copy to vector
    // std::vector<int> vec(range.begin(), range.end());
    // std::cout << "Copied to vector, size: " << vec.size() << std::endl;
    
    std::cout << std::endl;
}

// ============== Bonus: Move Iterators ==============

void demonstrateMoveIterators() {
    std::cout << "=== Bonus: Move Iterators (C++11) ===\n";
    
    // TODO: Use move_iterator to move elements instead of copy
    // std::vector<std::string> source = {"hello", "world", "move", "me"};
    // std::vector<std::string> dest;
    // 
    // std::cout << "Source before: ";
    // for (const auto& s : source) std::cout << "[" << s << "] ";
    // std::cout << std::endl;
    // 
    // // Move elements from source to dest
    // std::move(source.begin(), source.end(), std::back_inserter(dest));
    // 
    // // Or using make_move_iterator:
    // // std::copy(std::make_move_iterator(source.begin()),
    // //           std::make_move_iterator(source.end()),
    // //           std::back_inserter(dest));
    // 
    // std::cout << "Source after move: ";
    // for (const auto& s : source) std::cout << "[" << s << "] ";
    // std::cout << std::endl;
    // 
    // std::cout << "Destination: ";
    // for (const auto& s : dest) std::cout << "[" << s << "] ";
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 69: Iterators - Types and Usage\n";
    std::cout << "====================================\n\n";
    
    demonstrateIteratorCategories();
    demonstrateIteratorOperations();
    demonstrateInsertIterators();
    demonstrateStreamIterators();
    demonstrateCustomIterator();
    demonstrateMoveIterators();
    
    return 0;
}
