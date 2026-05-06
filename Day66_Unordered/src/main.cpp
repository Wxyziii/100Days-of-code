/**
 * Day 66: std::unordered_set & std::unordered_map
 * 
 * Hash-based containers offering O(1) average lookup time.
 * Elements are stored in buckets based on their hash value.
 */

#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <set>
#include <map>
#include <string>
#include <vector>
#include <functional>  // for std::hash

// ============== Task 1: Unordered Set vs Set ==============

void demonstrateUnorderedSet() {
    std::cout << "=== Task 1: Unordered Set vs Ordered Set ===\n";
    
    // TODO: Create both ordered and unordered sets with same elements
    // std::set<int> orderedSet = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    // std::unordered_set<int> unorderedSet = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    
    // TODO: Print ordered set (will be sorted)
    // std::cout << "std::set (ordered): ";
    // for (int n : orderedSet) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    
    // TODO: Print unordered set (order depends on hash)
    // std::cout << "std::unordered_set: ";
    // for (int n : unorderedSet) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    
    // TODO: Common operations work the same
    // unorderedSet.insert(10);
    // unorderedSet.erase(5);
    // 
    // if (unorderedSet.find(8) != unorderedSet.end()) {
    //     std::cout << "Found 8 in unordered_set" << std::endl;
    // }
    // 
    // if (unorderedSet.count(3) > 0) {
    //     std::cout << "3 exists in unordered_set" << std::endl;
    // }
    
    // TODO: Demonstrate string set
    // std::unordered_set<std::string> words = {"apple", "banana", "cherry"};
    // words.insert("date");
    // 
    // // Fast O(1) lookup
    // if (words.count("banana")) {
    //     std::cout << "banana is in the set" << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Task 2: Unordered Map Operations ==============

void demonstrateUnorderedMap() {
    std::cout << "=== Task 2: Unordered Map - Simple Cache ===\n";
    
    // TODO: Create a cache using unordered_map
    // std::unordered_map<std::string, int> cache;
    
    // TODO: Insert values
    // cache["user_1"] = 100;
    // cache["user_2"] = 200;
    // cache.insert({"user_3", 300});
    // cache.emplace("user_4", 400);
    
    // TODO: Fast O(1) lookup
    // std::cout << "user_1 value: " << cache["user_1"] << std::endl;
    
    // TODO: Safe lookup with find()
    // auto it = cache.find("user_5");
    // if (it != cache.end()) {
    //     std::cout << "Found: " << it->second << std::endl;
    // } else {
    //     std::cout << "user_5 not found" << std::endl;
    // }
    
    // TODO: Check existence without creating entry
    // DANGER: cache["unknown"] would CREATE an entry with value 0!
    // if (cache.count("unknown") == 0) {
    //     std::cout << "unknown not in cache (not created)" << std::endl;
    // }
    
    // TODO: Update existing value
    // cache["user_1"] = 150;  // Update
    
    // TODO: Insert only if not exists (C++17 try_emplace)
    // cache.try_emplace("user_1", 999);  // Won't change - key exists
    // cache.try_emplace("user_5", 500);  // Will insert - key new
    
    // TODO: Print all cache entries
    // std::cout << "\nCache contents:\n";
    // for (const auto& [key, value] : cache) {
    //     std::cout << "  " << key << " -> " << value << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Task 3: Bucket Interface ==============

void demonstrateBuckets() {
    std::cout << "=== Task 3: Hash Table Bucket Interface ===\n";
    
    // TODO: Create an unordered_set and examine its structure
    // std::unordered_set<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // TODO: Print bucket information
    // std::cout << "Size: " << numbers.size() << std::endl;
    // std::cout << "Bucket count: " << numbers.bucket_count() << std::endl;
    // std::cout << "Load factor: " << numbers.load_factor() << std::endl;
    // std::cout << "Max load factor: " << numbers.max_load_factor() << std::endl;
    
    // TODO: Show which bucket each element is in
    // std::cout << "\nElement -> Bucket mapping:\n";
    // for (int n : numbers) {
    //     std::cout << "  " << n << " -> bucket " << numbers.bucket(n) << std::endl;
    // }
    
    // TODO: Show elements in each bucket
    // std::cout << "\nBucket contents:\n";
    // for (size_t i = 0; i < numbers.bucket_count(); ++i) {
    //     std::cout << "  Bucket " << i << " (" << numbers.bucket_size(i) << " elements): ";
    //     for (auto it = numbers.begin(i); it != numbers.end(i); ++it) {
    //         std::cout << *it << " ";
    //     }
    //     std::cout << std::endl;
    // }
    
    // TODO: Force rehashing
    // numbers.reserve(100);  // Reserve space for 100 elements
    // std::cout << "\nAfter reserve(100):\n";
    // std::cout << "Bucket count: " << numbers.bucket_count() << std::endl;
    // std::cout << "Load factor: " << numbers.load_factor() << std::endl;
    
    // TODO: Manually rehash
    // numbers.rehash(50);  // Set bucket count to at least 50
    
    std::cout << std::endl;
}

// ============== Task 4: Custom Hash Function ==============

// Custom struct that we want to use as a key
struct Point {
    int x, y;
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// Method 1: Specialize std::hash
namespace std {
    template<>
    struct hash<Point> {
        size_t operator()(const Point& p) const {
            // Combine hashes of x and y
            size_t h1 = hash<int>{}(p.x);
            size_t h2 = hash<int>{}(p.y);
            // Common hash combining technique
            return h1 ^ (h2 << 1);
        }
    };
}

// Method 2: Custom hash functor
struct PointHash {
    size_t operator()(const Point& p) const {
        // Better hash combining (from boost)
        size_t seed = 0;
        seed ^= std::hash<int>{}(p.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        seed ^= std::hash<int>{}(p.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        return seed;
    }
};

// Case-insensitive string hash
struct CaseInsensitiveHash {
    size_t operator()(const std::string& s) const {
        std::string lower;
        lower.reserve(s.size());
        for (char c : s) {
            lower += std::tolower(c);
        }
        return std::hash<std::string>{}(lower);
    }
};

struct CaseInsensitiveEqual {
    bool operator()(const std::string& a, const std::string& b) const {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i) {
            if (std::tolower(a[i]) != std::tolower(b[i])) return false;
        }
        return true;
    }
};

void demonstrateCustomHash() {
    std::cout << "=== Task 4: Custom Hash Functions ===\n";
    
    // --- Using std::hash specialization ---
    std::cout << "--- Point with std::hash specialization ---\n";
    // TODO: Create an unordered_set of Points
    // std::unordered_set<Point> points;
    // points.insert({0, 0});
    // points.insert({1, 2});
    // points.insert({3, 4});
    // points.insert({1, 2});  // Duplicate, won't be added
    // 
    // std::cout << "Points count: " << points.size() << std::endl;
    // 
    // if (points.count({1, 2})) {
    //     std::cout << "Point (1,2) found" << std::endl;
    // }
    
    // --- Using custom hash functor ---
    std::cout << "\n--- Point with custom hash functor ---\n";
    // TODO: Use PointHash instead of std::hash<Point>
    // std::unordered_map<Point, std::string, PointHash> locations;
    // locations[{0, 0}] = "Origin";
    // locations[{1, 0}] = "East";
    // locations[{0, 1}] = "North";
    // 
    // for (const auto& [point, name] : locations) {
    //     std::cout << "(" << point.x << "," << point.y << ") -> " 
    //               << name << std::endl;
    // }
    
    // --- Case-insensitive string map ---
    std::cout << "\n--- Case-insensitive string map ---\n";
    // TODO: Create case-insensitive unordered_map
    // std::unordered_map<std::string, int, 
    //                    CaseInsensitiveHash, 
    //                    CaseInsensitiveEqual> scores;
    // 
    // scores["Alice"] = 100;
    // scores["ALICE"] = 200;  // Updates same entry!
    // scores["alice"] = 300;  // Updates same entry!
    // 
    // std::cout << "scores[\"Alice\"] = " << scores["Alice"] << std::endl;
    // std::cout << "Total entries: " << scores.size() << std::endl;  // Should be 1
    
    std::cout << std::endl;
}

// ============== Bonus: Two Sum Problem ==============

// Classic interview problem: find two numbers that add up to target
std::vector<int> twoSum(const std::vector<int>& nums, int target) {
    // TODO: Implement using unordered_map for O(n) solution
    // std::unordered_map<int, int> seen;  // value -> index
    // 
    // for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
    //     int complement = target - nums[i];
    //     
    //     if (seen.count(complement)) {
    //         return {seen[complement], i};
    //     }
    //     
    //     seen[nums[i]] = i;
    // }
    
    return {};  // No solution found
}

void demonstrateTwoSum() {
    std::cout << "=== Bonus: Two Sum Problem ===\n";
    
    // TODO: Test the two sum solution
    // std::vector<int> nums = {2, 7, 11, 15};
    // int target = 9;
    // 
    // auto result = twoSum(nums, target);
    // 
    // if (!result.empty()) {
    //     std::cout << "Found: nums[" << result[0] << "] + nums[" << result[1] 
    //               << "] = " << nums[result[0]] << " + " << nums[result[1]]
    //               << " = " << target << std::endl;
    // } else {
    //     std::cout << "No solution found" << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Bonus: Group Anagrams ==============

void demonstrateGroupAnagrams() {
    std::cout << "=== Bonus: Group Anagrams ===\n";
    
    // TODO: Group words that are anagrams of each other
    // std::vector<std::string> words = {
    //     "eat", "tea", "tan", "ate", "nat", "bat"
    // };
    // 
    // // Key: sorted word, Value: list of anagrams
    // std::unordered_map<std::string, std::vector<std::string>> groups;
    // 
    // for (const auto& word : words) {
    //     std::string key = word;
    //     std::sort(key.begin(), key.end());  // Sorted letters as key
    //     groups[key].push_back(word);
    // }
    // 
    // std::cout << "Anagram groups:\n";
    // for (const auto& [key, group] : groups) {
    //     std::cout << "  [";
    //     for (size_t i = 0; i < group.size(); ++i) {
    //         std::cout << group[i];
    //         if (i < group.size() - 1) std::cout << ", ";
    //     }
    //     std::cout << "]" << std::endl;
    // }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 66: std::unordered_set & std::unordered_map\n";
    std::cout << "================================================\n\n";
    
    demonstrateUnorderedSet();
    demonstrateUnorderedMap();
    demonstrateBuckets();
    demonstrateCustomHash();
    demonstrateTwoSum();
    demonstrateGroupAnagrams();
    
    return 0;
}
