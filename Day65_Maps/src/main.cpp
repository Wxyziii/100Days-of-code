/**
 * Day 65: std::map & std::multimap
 * 
 * std::map - key-value pairs with unique keys, sorted by key
 * std::multimap - key-value pairs allowing duplicate keys
 */

#include <iostream>
#include <map>
#include <string>
#include <algorithm>
#include <vector>

// ============== Task 1: Map Basics ==============

void demonstrateMapBasics() {
    std::cout << "=== Task 1: Map Basics ===\n";
    
    // TODO: Create a map of student names to grades
    // std::map<std::string, int> grades;
    
    // TODO: Insert using different methods
    // Method 1: Using []
    // grades["Alice"] = 85;
    // grades["Bob"] = 92;
    
    // Method 2: Using insert with pair
    // grades.insert(std::pair<std::string, int>("Charlie", 78));
    
    // Method 3: Using insert with make_pair
    // grades.insert(std::make_pair("Diana", 95));
    
    // Method 4: Using initializer list (C++11)
    // grades.insert({"Eve", 88});
    
    // Method 5: Using emplace
    // grades.emplace("Frank", 91);
    
    // TODO: Print all students and grades
    // std::cout << "All grades:\n";
    // for (const auto& [name, grade] : grades) {  // C++17 structured binding
    //     std::cout << "  " << name << ": " << grade << std::endl;
    // }
    
    // TODO: Update an existing grade
    // grades["Alice"] = 90;  // Updates existing value
    // std::cout << "Alice's updated grade: " << grades["Alice"] << std::endl;
    
    // TODO: Access with at() - safer, throws if not found
    // try {
    //     int grade = grades.at("Unknown");
    // } catch (const std::out_of_range& e) {
    //     std::cout << "Student not found: " << e.what() << std::endl;
    // }
    
    // TODO: Find a student
    // auto it = grades.find("Bob");
    // if (it != grades.end()) {
    //     std::cout << "Found Bob: " << it->second << std::endl;
    // }
    
    // TODO: Check existence without inserting
    // if (grades.count("Charlie") > 0) {
    //     std::cout << "Charlie exists" << std::endl;
    // }
    // 
    // C++20 alternative: if (grades.contains("Charlie"))
    
    // TODO: Erase a student
    // grades.erase("Eve");
    
    // TODO: C++17 insert_or_assign (always updates)
    // grades.insert_or_assign("Alice", 95);
    
    // TODO: C++17 try_emplace (only inserts if key doesn't exist)
    // grades.try_emplace("Alice", 50);  // Won't change existing Alice
    
    std::cout << std::endl;
}

// ============== Task 2: Map Iteration ==============

void demonstrateMapIteration() {
    std::cout << "=== Task 2: Map Iteration ===\n";
    
    // TODO: Create a map
    // std::map<std::string, double> prices = {
    //     {"Apple", 1.50},
    //     {"Banana", 0.75},
    //     {"Cherry", 2.25},
    //     {"Date", 3.00}
    // };
    
    // TODO: Method 1 - C++17 structured bindings (cleanest)
    // std::cout << "Using structured bindings:\n";
    // for (const auto& [item, price] : prices) {
    //     std::cout << "  " << item << ": $" << price << std::endl;
    // }
    
    // TODO: Method 2 - Traditional auto (C++11)
    // std::cout << "\nUsing auto with pair:\n";
    // for (const auto& pair : prices) {
    //     std::cout << "  " << pair.first << ": $" << pair.second << std::endl;
    // }
    
    // TODO: Method 3 - Explicit iterator
    // std::cout << "\nUsing explicit iterator:\n";
    // for (auto it = prices.begin(); it != prices.end(); ++it) {
    //     std::cout << "  " << it->first << ": $" << it->second << std::endl;
    // }
    
    // TODO: Method 4 - Reverse iteration
    // std::cout << "\nReverse order:\n";
    // for (auto it = prices.rbegin(); it != prices.rend(); ++it) {
    //     std::cout << "  " << it->first << ": $" << it->second << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Task 3: Multimap Usage ==============

void demonstrateMultimap() {
    std::cout << "=== Task 3: Multimap - Phone Book ===\n";
    
    // TODO: Create a phone book (person can have multiple numbers)
    // std::multimap<std::string, std::string> phoneBook;
    
    // TODO: Add entries (same person, multiple numbers)
    // phoneBook.insert({"Alice", "555-1234"});
    // phoneBook.insert({"Alice", "555-5678"});  // Second number for Alice
    // phoneBook.insert({"Bob", "555-9999"});
    // phoneBook.insert({"Alice", "555-0000"});  // Third number for Alice
    // phoneBook.insert({"Charlie", "555-1111"});
    
    // TODO: Print all entries
    // std::cout << "All entries:\n";
    // for (const auto& [name, phone] : phoneBook) {
    //     std::cout << "  " << name << ": " << phone << std::endl;
    // }
    
    // TODO: Find all numbers for a person using equal_range
    // std::string person = "Alice";
    // auto [lower, upper] = phoneBook.equal_range(person);
    // 
    // std::cout << "\nPhone numbers for " << person << ":\n";
    // for (auto it = lower; it != upper; ++it) {
    //     std::cout << "  " << it->second << std::endl;
    // }
    
    // TODO: Count entries for a person
    // std::cout << "\n" << person << " has " << phoneBook.count(person) 
    //           << " phone numbers" << std::endl;
    
    // TODO: Remove specific number (find it first, then erase)
    // for (auto it = phoneBook.begin(); it != phoneBook.end(); ++it) {
    //     if (it->first == "Alice" && it->second == "555-5678") {
    //         phoneBook.erase(it);
    //         break;
    //     }
    // }
    
    // TODO: Remove all entries for a person
    // phoneBook.erase("Bob");  // Removes ALL Bob entries
    
    std::cout << std::endl;
}

// ============== Task 4: Word Frequency Counter ==============

void demonstrateWordFrequency() {
    std::cout << "=== Task 4: Word Frequency Counter ===\n";
    
    // TODO: Sample text as vector of words
    // std::vector<std::string> words = {
    //     "the", "quick", "brown", "fox", "jumps", "over",
    //     "the", "lazy", "dog", "the", "fox", "is", "quick",
    //     "and", "the", "dog", "is", "lazy"
    // };
    
    // TODO: Count word frequencies
    // std::map<std::string, int> frequency;
    // for (const auto& word : words) {
    //     frequency[word]++;  // [] creates with 0 if not exists
    // }
    
    // TODO: Print frequency (sorted alphabetically by key)
    // std::cout << "Word frequencies (alphabetical):\n";
    // for (const auto& [word, count] : frequency) {
    //     std::cout << "  " << word << ": " << count << std::endl;
    // }
    
    // TODO: Find the most frequent word
    // auto mostFrequent = std::max_element(
    //     frequency.begin(), frequency.end(),
    //     [](const auto& a, const auto& b) {
    //         return a.second < b.second;
    //     }
    // );
    // std::cout << "\nMost frequent: \"" << mostFrequent->first 
    //           << "\" (" << mostFrequent->second << " times)" << std::endl;
    
    // TODO: Sort by frequency (need to copy to vector of pairs)
    // std::vector<std::pair<std::string, int>> freqVec(
    //     frequency.begin(), frequency.end()
    // );
    // std::sort(freqVec.begin(), freqVec.end(),
    //     [](const auto& a, const auto& b) {
    //         return a.second > b.second;  // Descending by count
    //     }
    // );
    // 
    // std::cout << "\nSorted by frequency:\n";
    // for (const auto& [word, count] : freqVec) {
    //     std::cout << "  " << word << ": " << count << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Bonus: Custom Key Type ==============

struct Point {
    int x, y;
    
    // Required: operator< for map key
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;  // If x equal, compare by y
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        return os << "(" << p.x << ", " << p.y << ")";
    }
};

void demonstrateCustomKey() {
    std::cout << "=== Bonus: Custom Key Type ===\n";
    
    // TODO: Create a map with custom struct as key
    // std::map<Point, std::string> locations;
    // 
    // locations[{0, 0}] = "Origin";
    // locations[{1, 0}] = "East";
    // locations[{0, 1}] = "North";
    // locations[{-1, 0}] = "West";
    // locations[{0, -1}] = "South";
    // 
    // std::cout << "Locations:\n";
    // for (const auto& [point, name] : locations) {
    //     std::cout << "  " << point << " -> " << name << std::endl;
    // }
    // 
    // // Find a point
    // Point target = {1, 0};
    // if (auto it = locations.find(target); it != locations.end()) {
    //     std::cout << "Found " << target << ": " << it->second << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Bonus: Group By with Multimap ==============

void demonstrateGroupBy() {
    std::cout << "=== Bonus: Group By with Multimap ===\n";
    
    // Group students by their grade level
    struct Student {
        std::string name;
        char gradeLevel;  // 'A', 'B', 'C', etc.
        int score;
    };
    
    // TODO: Create students and group by grade level
    // std::vector<Student> students = {
    //     {"Alice", 'A', 95}, {"Bob", 'B', 85},
    //     {"Charlie", 'A', 92}, {"Diana", 'C', 75},
    //     {"Eve", 'B', 88}, {"Frank", 'A', 91}
    // };
    // 
    // std::multimap<char, Student> byGrade;
    // for (const auto& s : students) {
    //     byGrade.insert({s.gradeLevel, s});
    // }
    // 
    // // Print students by grade level
    // for (char level : {'A', 'B', 'C'}) {
    //     auto [lower, upper] = byGrade.equal_range(level);
    //     std::cout << "Grade " << level << " students:\n";
    //     for (auto it = lower; it != upper; ++it) {
    //         std::cout << "  " << it->second.name 
    //                   << " (score: " << it->second.score << ")\n";
    //     }
    // }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 65: std::map & std::multimap\n";
    std::cout << "=================================\n\n";
    
    demonstrateMapBasics();
    demonstrateMapIteration();
    demonstrateMultimap();
    demonstrateWordFrequency();
    demonstrateCustomKey();
    demonstrateGroupBy();
    
    return 0;
}
