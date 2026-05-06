/**
 * Day 64: std::set & std::multiset
 * 
 * std::set - stores unique elements in sorted order
 * std::multiset - stores elements in sorted order, allows duplicates
 */

#include <iostream>
#include <set>
#include <string>
#include <algorithm>
#include <vector>

// Helper function to print a set
template<typename T>
void printSet(const std::string& label, const std::set<T>& s) {
    std::cout << label << ": { ";
    for (const auto& elem : s) {
        std::cout << elem << " ";
    }
    std::cout << "}" << std::endl;
}

template<typename T>
void printMultiset(const std::string& label, const std::multiset<T>& ms) {
    std::cout << label << ": { ";
    for (const auto& elem : ms) {
        std::cout << elem << " ";
    }
    std::cout << "}" << std::endl;
}

// ============== Task 1: Set Basics ==============

void demonstrateSetBasics() {
    std::cout << "=== Task 1: Set Basics ===\n";
    
    // TODO: Create a set of integers
    // std::set<int> numbers;
    
    // TODO: Insert elements: 5, 2, 8, 2, 1, 9, 5 (note duplicates)
    // numbers.insert(5);
    // numbers.insert(2);
    // ... etc
    
    // TODO: Print the set (should only have unique values, sorted)
    // printSet("Numbers", numbers);
    
    // TODO: Check insert return value
    // auto [iter, success] = numbers.insert(5);  // C++17 structured binding
    // if (success) {
    //     std::cout << "5 was inserted" << std::endl;
    // } else {
    //     std::cout << "5 already exists" << std::endl;
    // }
    
    // TODO: Find an element
    // auto it = numbers.find(8);
    // if (it != numbers.end()) {
    //     std::cout << "Found: " << *it << std::endl;
    // } else {
    //     std::cout << "Not found" << std::endl;
    // }
    
    // TODO: Check if element exists using count()
    // if (numbers.count(5) > 0) {
    //     std::cout << "5 is in the set" << std::endl;
    // }
    
    // TODO: Erase an element
    // numbers.erase(2);
    
    // TODO: Iterate and print (already sorted!)
    // std::cout << "Sorted: ";
    // for (int n : numbers) {
    //     std::cout << n << " ";
    // }
    
    std::cout << std::endl;
}

// ============== Task 2: Set Operations ==============

void demonstrateSetOperations() {
    std::cout << "=== Task 2: Set Operations ===\n";
    
    // TODO: Create two sets
    // std::set<int> set1 = {1, 2, 3, 4, 5};
    // std::set<int> set2 = {4, 5, 6, 7, 8};
    
    // TODO: Print both sets
    // printSet("Set 1", set1);
    // printSet("Set 2", set2);
    
    // TODO: Union (all elements from both sets)
    // std::set<int> unionSet;
    // std::set_union(set1.begin(), set1.end(),
    //                set2.begin(), set2.end(),
    //                std::inserter(unionSet, unionSet.begin()));
    // printSet("Union", unionSet);
    
    // TODO: Intersection (elements in both sets)
    // std::set<int> intersectSet;
    // std::set_intersection(set1.begin(), set1.end(),
    //                       set2.begin(), set2.end(),
    //                       std::inserter(intersectSet, intersectSet.begin()));
    // printSet("Intersection", intersectSet);
    
    // TODO: Difference (elements in set1 but not in set2)
    // std::set<int> diffSet;
    // std::set_difference(set1.begin(), set1.end(),
    //                     set2.begin(), set2.end(),
    //                     std::inserter(diffSet, diffSet.begin()));
    // printSet("Difference (set1 - set2)", diffSet);
    
    // TODO: Symmetric Difference (elements in either but not both)
    // std::set<int> symDiffSet;
    // std::set_symmetric_difference(set1.begin(), set1.end(),
    //                               set2.begin(), set2.end(),
    //                               std::inserter(symDiffSet, symDiffSet.begin()));
    // printSet("Symmetric Difference", symDiffSet);
    
    std::cout << std::endl;
}

// ============== Task 3: Multiset Usage ==============

void demonstrateMultiset() {
    std::cout << "=== Task 3: Multiset Usage ===\n";
    
    // TODO: Create a multiset with duplicates
    // std::multiset<int> grades = {85, 92, 78, 85, 90, 85, 78, 92, 88};
    
    // TODO: Print the multiset (all elements, sorted)
    // printMultiset("Grades", grades);
    
    // TODO: Count occurrences of a value
    // int target = 85;
    // std::cout << "Count of " << target << ": " << grades.count(target) << std::endl;
    
    // TODO: Find range of duplicates using equal_range()
    // auto [lower, upper] = grades.equal_range(85);  // C++17
    // std::cout << "All 85s: ";
    // for (auto it = lower; it != upper; ++it) {
    //     std::cout << *it << " ";
    // }
    // std::cout << std::endl;
    
    // TODO: Erase single occurrence vs all occurrences
    // grades.erase(grades.find(85));  // Erase one 85
    // printMultiset("After erasing one 85", grades);
    
    // grades.erase(85);  // Erase ALL remaining 85s
    // printMultiset("After erasing all 85s", grades);
    
    // TODO: Use lower_bound and upper_bound
    // auto lb = grades.lower_bound(85);  // First element >= 85
    // auto ub = grades.upper_bound(90);  // First element > 90
    // std::cout << "Elements from 85 to 90: ";
    // for (auto it = lb; it != ub; ++it) {
    //     std::cout << *it << " ";
    // }
    
    std::cout << std::endl;
}

// ============== Task 4: Custom Comparator ==============

// Custom struct for demonstration
struct Student {
    std::string name;
    int grade;
    
    // For printing
    friend std::ostream& operator<<(std::ostream& os, const Student& s) {
        return os << s.name << "(" << s.grade << ")";
    }
};

// Functor comparator - sort by grade descending
struct CompareByGradeDesc {
    bool operator()(const Student& a, const Student& b) const {
        return a.grade > b.grade;  // Higher grades first
    }
};

// Case-insensitive string comparator
struct CaseInsensitiveCompare {
    bool operator()(const std::string& a, const std::string& b) const {
        return std::lexicographical_compare(
            a.begin(), a.end(),
            b.begin(), b.end(),
            [](char c1, char c2) {
                return std::tolower(c1) < std::tolower(c2);
            }
        );
    }
};

void demonstrateCustomComparator() {
    std::cout << "=== Task 4: Custom Comparator ===\n";
    
    // --- Descending order for integers ---
    std::cout << "--- Descending Order Set ---\n";
    // TODO: Create a set with descending order
    // std::set<int, std::greater<int>> descSet = {5, 2, 8, 1, 9};
    // std::cout << "Descending: ";
    // for (int n : descSet) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    
    // --- Custom struct with functor ---
    std::cout << "\n--- Custom Struct Comparator ---\n";
    // TODO: Create a set of students sorted by grade (descending)
    // std::set<Student, CompareByGradeDesc> students;
    // students.insert({"Alice", 85});
    // students.insert({"Bob", 92});
    // students.insert({"Charlie", 78});
    // students.insert({"Diana", 95});
    // 
    // std::cout << "Students by grade (desc): ";
    // for (const auto& s : students) {
    //     std::cout << s << " ";
    // }
    // std::cout << std::endl;
    
    // --- Case-insensitive string set ---
    std::cout << "\n--- Case-Insensitive String Set ---\n";
    // TODO: Create a case-insensitive set
    // std::set<std::string, CaseInsensitiveCompare> words;
    // words.insert("Apple");
    // words.insert("APPLE");  // Won't be inserted - duplicate!
    // words.insert("banana");
    // words.insert("BANANA"); // Won't be inserted - duplicate!
    // words.insert("Cherry");
    // 
    // std::cout << "Words: ";
    // for (const auto& w : words) {
    //     std::cout << w << " ";
    // }
    // std::cout << std::endl;
    
    // --- Lambda comparator (C++11 style, set with lambda) ---
    std::cout << "\n--- Lambda Comparator ---\n";
    // TODO: Create set with lambda (requires passing to constructor)
    // auto cmp = [](int a, int b) { return a % 10 < b % 10; };  // Sort by last digit
    // std::set<int, decltype(cmp)> byLastDigit(cmp);
    // byLastDigit.insert(23);
    // byLastDigit.insert(15);
    // byLastDigit.insert(42);
    // byLastDigit.insert(31);
    // 
    // std::cout << "By last digit: ";
    // for (int n : byLastDigit) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Bonus: Frequency Counter ==============

void demonstrateFrequencyCounter() {
    std::cout << "=== Bonus: Frequency Counter ===\n";
    
    // TODO: Count word frequencies using multiset
    // std::vector<std::string> text = {
    //     "the", "quick", "brown", "fox", "jumps", "over",
    //     "the", "lazy", "dog", "the", "fox", "is", "quick"
    // };
    // 
    // std::multiset<std::string> wordCount(text.begin(), text.end());
    // 
    // // Get unique words and their counts
    // std::set<std::string> uniqueWords(text.begin(), text.end());
    // 
    // std::cout << "Word frequencies:\n";
    // for (const auto& word : uniqueWords) {
    //     std::cout << "  " << word << ": " << wordCount.count(word) << std::endl;
    // }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 64: std::set & std::multiset\n";
    std::cout << "=================================\n\n";
    
    demonstrateSetBasics();
    demonstrateSetOperations();
    demonstrateMultiset();
    demonstrateCustomComparator();
    demonstrateFrequencyCounter();
    
    return 0;
}
