/**
 * Day 62: std::list & std::forward_list
 * 
 * std::list - doubly-linked list with bidirectional iteration
 * std::forward_list - singly-linked list with forward-only iteration
 */

#include <iostream>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>

// Helper function to print any container
template<typename Container>
void printContainer(const std::string& label, const Container& c) {
    std::cout << label << ": ";
    for (const auto& elem : c) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

// ============== Task 1: std::list Basics ==============

void demonstrateListBasics() {
    std::cout << "=== Task 1: std::list Basics ===\n";
    
    // TODO: Create a list of strings
    // std::list<std::string> fruits;
    
    // TODO: Add elements at the back: "Apple", "Banana"
    // fruits.push_back(...);
    
    // TODO: Add elements at the front: "Orange"
    // fruits.push_front(...);
    
    // TODO: Print the list
    
    // TODO: Iterate forward and print each element with index
    // Use: for (auto it = fruits.begin(); it != fruits.end(); ++it)
    
    // TODO: Iterate backward and print
    // Use: for (auto it = fruits.rbegin(); it != fruits.rend(); ++it)
    
    // TODO: Insert "Mango" after "Orange" (in the middle)
    // Find "Banana" first, then use insert()
    // auto it = std::find(fruits.begin(), fruits.end(), "Banana");
    // fruits.insert(it, "Mango");
    
    // TODO: Remove "Apple" using remove()
    // fruits.remove("Apple");
    
    // TODO: Print final list
    
    std::cout << std::endl;
}

// ============== Task 2: std::forward_list Operations ==============

void demonstrateForwardList() {
    std::cout << "=== Task 2: std::forward_list Operations ===\n";
    
    // TODO: Create a forward_list of integers
    // std::forward_list<int> flist = {1, 2, 3, 4, 5};
    
    // TODO: Print the list
    
    // TODO: Insert 0 at the beginning using before_begin()
    // flist.insert_after(flist.before_begin(), 0);
    
    // TODO: Insert 10 after the element 2
    // First find 2, then use insert_after
    // auto it = std::find(flist.begin(), flist.end(), 2);
    // if (it != flist.end()) {
    //     flist.insert_after(it, 10);
    // }
    
    // TODO: Erase the element after 3 (which would be 4)
    // auto it3 = std::find(flist.begin(), flist.end(), 3);
    // flist.erase_after(it3);
    
    // TODO: Print final forward_list
    
    // Note: forward_list has no size() method (to save memory)
    // TODO: Count elements manually using std::distance
    // size_t count = std::distance(flist.begin(), flist.end());
    
    std::cout << std::endl;
}

// ============== Task 3: List-Specific Algorithms ==============

void demonstrateListAlgorithms() {
    std::cout << "=== Task 3: List-Specific Algorithms ===\n";
    
    // ----- Sorting -----
    std::cout << "--- Sorting ---\n";
    // TODO: Create a list: {5, 2, 8, 1, 9, 3}
    // std::list<int> nums = {5, 2, 8, 1, 9, 3};
    
    // TODO: Sort the list using list's member sort()
    // nums.sort();  // NOT std::sort - that requires random access!
    
    // TODO: Sort in descending order
    // nums.sort(std::greater<int>());
    
    // ----- Merging -----
    std::cout << "\n--- Merging ---\n";
    // TODO: Create two SORTED lists
    // std::list<int> list1 = {1, 3, 5, 7};
    // std::list<int> list2 = {2, 4, 6, 8};
    
    // TODO: Merge list2 into list1 (list2 becomes empty)
    // list1.merge(list2);
    
    // TODO: Print list1 (should be: 1 2 3 4 5 6 7 8)
    // TODO: Print list2 (should be empty)
    
    // ----- Splicing -----
    std::cout << "\n--- Splicing ---\n";
    // TODO: Create two lists
    // std::list<int> source = {10, 20, 30, 40, 50};
    // std::list<int> dest = {1, 2, 3};
    
    // TODO: Splice element 30 from source into dest (after 2)
    // auto destPos = std::find(dest.begin(), dest.end(), 2);
    // auto srcElem = std::find(source.begin(), source.end(), 30);
    // dest.splice(std::next(destPos), source, srcElem);
    
    // TODO: Print both lists
    
    // ----- Unique -----
    std::cout << "\n--- Unique (remove consecutive duplicates) ---\n";
    // TODO: Create a list with consecutive duplicates
    // std::list<int> dups = {1, 1, 2, 2, 2, 3, 3, 4, 4, 4, 4};
    
    // TODO: Remove consecutive duplicates
    // dups.unique();
    
    // TODO: Print result (should be: 1 2 3 4)
    
    std::cout << std::endl;
}

// ============== Task 4: List vs Vector Comparison ==============

void demonstrateComparison() {
    std::cout << "=== Task 4: When to Use List vs Vector ===\n";
    
    // Key differences:
    std::cout << "\nstd::vector:\n";
    std::cout << "  + Fast random access O(1)\n";
    std::cout << "  + Cache-friendly (contiguous memory)\n";
    std::cout << "  + Fast push_back (amortized O(1))\n";
    std::cout << "  - Slow insert/erase in middle O(n)\n";
    std::cout << "  - Iterators invalidated on reallocation\n";
    
    std::cout << "\nstd::list:\n";
    std::cout << "  + Fast insert/erase anywhere O(1)\n";
    std::cout << "  + Iterators remain valid after modifications\n";
    std::cout << "  + No reallocation ever\n";
    std::cout << "  - No random access\n";
    std::cout << "  - Poor cache locality\n";
    std::cout << "  - More memory overhead (prev/next pointers)\n";
    
    std::cout << "\nstd::forward_list:\n";
    std::cout << "  + Minimal memory overhead\n";
    std::cout << "  + Fast insert_after/erase_after O(1)\n";
    std::cout << "  - Forward iteration only\n";
    std::cout << "  - No size() method\n";
    
    // TODO: Demonstrate iterator stability
    std::cout << "\n--- Iterator Stability Demo ---\n";
    // std::list<int> myList = {1, 2, 3, 4, 5};
    // auto it = std::find(myList.begin(), myList.end(), 3);
    // 
    // // Insert before the iterator - iterator still valid!
    // myList.insert(it, 100);
    // std::cout << "After insert, *it = " << *it << std::endl;  // Still 3
    // 
    // // With vector, this could crash after reallocation!
    
    std::cout << std::endl;
}

// ============== Bonus: Simple LRU Cache Concept ==============

void demonstrateLRUConcept() {
    std::cout << "=== Bonus: LRU Cache Concept with List ===\n";
    
    // LRU Cache uses a list for O(1) move-to-front operation
    // Most recently used items are at the front
    // Least recently used items are at the back
    
    // TODO: Create a list to simulate cache
    // std::list<std::string> cache;
    // const size_t maxSize = 3;
    
    // TODO: Simulate accessing items: "A", "B", "C", "D", "B"
    // For each access:
    //   1. If item exists, move it to front (splice)
    //   2. If not exists, add to front
    //   3. If cache exceeds maxSize, remove from back
    
    // Example implementation:
    // auto access = [&](const std::string& item) {
    //     auto it = std::find(cache.begin(), cache.end(), item);
    //     if (it != cache.end()) {
    //         // Move to front
    //         cache.splice(cache.begin(), cache, it);
    //     } else {
    //         // Add to front
    //         cache.push_front(item);
    //         // Evict if necessary
    //         if (cache.size() > maxSize) {
    //             cache.pop_back();
    //         }
    //     }
    //     // Print current cache state
    // };
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 62: std::list & std::forward_list\n";
    std::cout << "======================================\n\n";
    
    demonstrateListBasics();
    demonstrateForwardList();
    demonstrateListAlgorithms();
    demonstrateComparison();
    demonstrateLRUConcept();
    
    return 0;
}
