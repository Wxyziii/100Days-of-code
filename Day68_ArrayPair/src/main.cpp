/**
 * Day 68: std::array, std::pair & std::tuple
 * 
 * std::array - fixed-size array with STL interface
 * std::pair - two-element tuple
 * std::tuple - heterogeneous fixed-size collection
 */

#include <iostream>
#include <array>
#include <tuple>
#include <utility>  // for std::pair
#include <string>
#include <algorithm>
#include <numeric>

// ============== Task 1: std::array Basics ==============

// Function taking std::array by reference (size is part of type!)
template<size_t N>
double calculateAverage(const std::array<int, N>& arr) {
    // TODO: Calculate and return average
    // return static_cast<double>(std::accumulate(arr.begin(), arr.end(), 0)) / N;
    return 0.0;  // Placeholder
}

void demonstrateArray() {
    std::cout << "=== Task 1: std::array Basics ===\n";
    
    // --- Creating and initializing arrays ---
    std::cout << "--- Creating Arrays ---\n";
    // TODO: Create std::array with initialization
    // std::array<int, 5> arr1 = {1, 2, 3, 4, 5};
    // std::array<int, 5> arr2{10, 20, 30, 40, 50};
    // std::array<int, 5> arr3;  // Elements are uninitialized!
    // arr3.fill(0);  // Fill all with 0
    
    // TODO: Print arr1
    // std::cout << "arr1: ";
    // for (int n : arr1) {
    //     std::cout << n << " ";
    // }
    // std::cout << std::endl;
    
    // --- Array properties ---
    std::cout << "\n--- Array Properties ---\n";
    // TODO: Show size, front, back, at
    // std::cout << "Size: " << arr1.size() << std::endl;
    // std::cout << "Front: " << arr1.front() << std::endl;
    // std::cout << "Back: " << arr1.back() << std::endl;
    // std::cout << "Element at index 2: " << arr1.at(2) << std::endl;
    // std::cout << "Element [2]: " << arr1[2] << std::endl;
    // std::cout << "Is empty: " << (arr1.empty() ? "yes" : "no") << std::endl;
    
    // --- Using STL algorithms ---
    std::cout << "\n--- STL Algorithms with array ---\n";
    // TODO: Use algorithms with std::array
    // std::array<int, 6> numbers = {3, 1, 4, 1, 5, 9};
    // 
    // // Sort
    // std::sort(numbers.begin(), numbers.end());
    // std::cout << "Sorted: ";
    // for (int n : numbers) std::cout << n << " ";
    // std::cout << std::endl;
    // 
    // // Find
    // auto it = std::find(numbers.begin(), numbers.end(), 4);
    // if (it != numbers.end()) {
    //     std::cout << "Found 4 at index: " << std::distance(numbers.begin(), it) << std::endl;
    // }
    // 
    // // Accumulate
    // int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    // std::cout << "Sum: " << sum << std::endl;
    // 
    // // Min/Max
    // auto [minIt, maxIt] = std::minmax_element(numbers.begin(), numbers.end());
    // std::cout << "Min: " << *minIt << ", Max: " << *maxIt << std::endl;
    
    // --- Compare with C-style array ---
    std::cout << "\n--- std::array vs C Array ---\n";
    // int cArray[5] = {1, 2, 3, 4, 5};  // No .size(), no bounds checking
    // std::array<int, 5> stdArray = {1, 2, 3, 4, 5};
    // 
    // std::cout << "std::array advantages:\n";
    // std::cout << "  - Knows its size: " << stdArray.size() << std::endl;
    // std::cout << "  - Bounds checking with at()\n";
    // std::cout << "  - Works with STL algorithms\n";
    // std::cout << "  - Can be returned from functions\n";
    // std::cout << "  - Supports comparison operators\n";
    
    // TODO: Call template function with array
    // std::array<int, 4> grades = {85, 92, 78, 90};
    // std::cout << "\nAverage: " << calculateAverage(grades) << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 2: std::pair Usage ==============

// Function returning pair (success, result)
std::pair<bool, double> safeDivide(double a, double b) {
    // TODO: Return pair indicating success and result
    // if (b == 0) {
    //     return {false, 0.0};  // C++11 brace initialization
    // }
    // return std::make_pair(true, a / b);  // Alternative syntax
    
    return {false, 0.0};  // Placeholder
}

// Function returning min and max
std::pair<int, int> findMinMax(const std::vector<int>& vec) {
    // TODO: Return pair of min and max
    // auto [minIt, maxIt] = std::minmax_element(vec.begin(), vec.end());
    // return {*minIt, *maxIt};
    
    return {0, 0};  // Placeholder
}

void demonstratePair() {
    std::cout << "=== Task 2: std::pair Usage ===\n";
    
    // --- Creating pairs ---
    std::cout << "--- Creating Pairs ---\n";
    // TODO: Create pairs using different methods
    // std::pair<std::string, int> p1("Alice", 25);
    // auto p2 = std::make_pair("Bob", 30);
    // std::pair p3{"Charlie", 35};  // C++17 CTAD
    // 
    // std::cout << p1.first << " is " << p1.second << " years old" << std::endl;
    
    // --- Structured bindings (C++17) ---
    std::cout << "\n--- Structured Bindings ---\n";
    // TODO: Use structured bindings to unpack pair
    // auto [name, age] = p1;
    // std::cout << name << " is " << age << " years old" << std::endl;
    
    // --- Pairs in maps ---
    std::cout << "\n--- Pairs in Maps ---\n";
    // TODO: Work with map's value_type (which is pair)
    // std::map<std::string, int> scores = {{"Alice", 100}, {"Bob", 95}};
    // 
    // for (const std::pair<const std::string, int>& entry : scores) {
    //     std::cout << entry.first << ": " << entry.second << std::endl;
    // }
    // 
    // // Better with auto and structured bindings:
    // for (const auto& [name, score] : scores) {
    //     std::cout << name << ": " << score << std::endl;
    // }
    
    // --- Comparing and sorting pairs ---
    std::cout << "\n--- Comparing Pairs ---\n";
    // TODO: Compare pairs (lexicographic comparison)
    // std::pair<int, int> a = {1, 2};
    // std::pair<int, int> b = {1, 3};
    // std::pair<int, int> c = {2, 1};
    // 
    // std::cout << "a < b: " << (a < b) << std::endl;  // true (1,2) < (1,3)
    // std::cout << "a < c: " << (a < c) << std::endl;  // true (1,2) < (2,1)
    // 
    // // Sorting vector of pairs
    // std::vector<std::pair<int, std::string>> items = {
    //     {3, "three"}, {1, "one"}, {2, "two"}
    // };
    // std::sort(items.begin(), items.end());
    // std::cout << "Sorted by first: ";
    // for (const auto& [num, word] : items) {
    //     std::cout << "(" << num << "," << word << ") ";
    // }
    // std::cout << std::endl;
    
    // --- Function returning pair ---
    std::cout << "\n--- Function Returning Pair ---\n";
    // TODO: Use safeDivide function
    // auto [success, result] = safeDivide(10, 3);
    // if (success) {
    //     std::cout << "10 / 3 = " << result << std::endl;
    // }
    // 
    // auto [ok, _] = safeDivide(10, 0);  // Discard result with _
    // if (!ok) {
    //     std::cout << "Division by zero!" << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Task 3: std::tuple Operations ==============

// Function returning multiple values via tuple
std::tuple<int, double, std::string> getStudentInfo(int id) {
    // TODO: Return tuple of (id, gpa, name)
    // switch (id) {
    //     case 1: return {1, 3.8, "Alice"};
    //     case 2: return {2, 3.5, "Bob"};
    //     default: return {0, 0.0, "Unknown"};
    // }
    
    return {0, 0.0, "Unknown"};  // Placeholder
}

void demonstrateTuple() {
    std::cout << "=== Task 3: std::tuple Operations ===\n";
    
    // --- Creating tuples ---
    std::cout << "--- Creating Tuples ---\n";
    // TODO: Create tuples
    // std::tuple<int, double, std::string> t1(1, 3.14, "hello");
    // auto t2 = std::make_tuple(2, 2.71, "world");
    // std::tuple t3{3, 1.41, "foo"};  // C++17 CTAD
    
    // --- Accessing elements with get<> ---
    std::cout << "\n--- Accessing Elements ---\n";
    // TODO: Access tuple elements
    // std::cout << "t1: " << std::get<0>(t1) << ", " 
    //           << std::get<1>(t1) << ", "
    //           << std::get<2>(t1) << std::endl;
    // 
    // // Can also access by type (if unique):
    // std::cout << "String in t1: " << std::get<std::string>(t1) << std::endl;
    
    // --- Structured bindings ---
    std::cout << "\n--- Structured Bindings with Tuple ---\n";
    // TODO: Unpack tuple with structured bindings
    // auto [id, value, name] = t1;
    // std::cout << "Unpacked: id=" << id << ", value=" << value 
    //           << ", name=" << name << std::endl;
    
    // --- tie() for partial unpacking ---
    std::cout << "\n--- Using tie() ---\n";
    // TODO: Use tie for existing variables
    // int myId;
    // double myValue;
    // std::string myName;
    // 
    // std::tie(myId, myValue, myName) = t1;
    // std::cout << "Using tie: " << myId << ", " << myValue << ", " << myName << std::endl;
    // 
    // // Ignore some values with std::ignore
    // std::tie(std::ignore, myValue, std::ignore) = t2;
    // std::cout << "Only value: " << myValue << std::endl;
    
    // --- tuple_size and tuple_element ---
    std::cout << "\n--- Tuple Metadata ---\n";
    // TODO: Get tuple size at compile time
    // using MyTuple = std::tuple<int, double, std::string>;
    // std::cout << "Tuple size: " << std::tuple_size<MyTuple>::value << std::endl;
    // // Or with constexpr:
    // constexpr size_t size = std::tuple_size_v<MyTuple>;
    // std::cout << "Tuple size (v): " << size << std::endl;
    
    // --- Concatenating tuples ---
    std::cout << "\n--- Concatenating Tuples ---\n";
    // TODO: Concatenate tuples
    // auto combined = std::tuple_cat(t1, t2);
    // std::cout << "Combined tuple size: " << std::tuple_size_v<decltype(combined)> << std::endl;
    
    // --- Function returning tuple ---
    std::cout << "\n--- Function Returning Tuple ---\n";
    // TODO: Use getStudentInfo function
    // auto [studentId, gpa, studentName] = getStudentInfo(1);
    // std::cout << "Student: " << studentName 
    //           << " (ID: " << studentId << ", GPA: " << gpa << ")" << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 4: Structured Bindings ==============

struct Point3D {
    double x, y, z;
};

void demonstrateStructuredBindings() {
    std::cout << "=== Task 4: Structured Bindings (C++17) ===\n";
    
    // --- With pairs ---
    std::cout << "--- With Pairs ---\n";
    // TODO: Structured bindings with pair
    // std::pair<int, std::string> item{42, "answer"};
    // auto [number, text] = item;
    // std::cout << "Number: " << number << ", Text: " << text << std::endl;
    
    // --- With tuples ---
    std::cout << "\n--- With Tuples ---\n";
    // TODO: Structured bindings with tuple
    // auto tuple = std::make_tuple(1, 2.5, "test", 'X');
    // auto [a, b, c, d] = tuple;
    // std::cout << a << ", " << b << ", " << c << ", " << d << std::endl;
    
    // --- With arrays ---
    std::cout << "\n--- With Arrays ---\n";
    // TODO: Structured bindings with std::array
    // std::array<int, 3> arr = {10, 20, 30};
    // auto [first, second, third] = arr;
    // std::cout << first << ", " << second << ", " << third << std::endl;
    
    // --- With structs ---
    std::cout << "\n--- With Structs ---\n";
    // TODO: Structured bindings with custom struct
    // Point3D point{1.0, 2.0, 3.0};
    // auto [x, y, z] = point;
    // std::cout << "Point: (" << x << ", " << y << ", " << z << ")" << std::endl;
    
    // --- With reference ---
    std::cout << "\n--- With Reference (modify original) ---\n";
    // TODO: Use auto& to modify original
    // std::pair<int, int> coords{100, 200};
    // auto& [px, py] = coords;  // Reference!
    // px = 150;  // Modifies coords.first
    // std::cout << "Modified pair: " << coords.first << ", " << coords.second << std::endl;
    
    // --- In range-based for loops ---
    std::cout << "\n--- In Range-Based For Loops ---\n";
    // TODO: Use with map iteration
    // std::map<std::string, int> ages = {{"Alice", 25}, {"Bob", 30}};
    // for (const auto& [name, age] : ages) {
    //     std::cout << name << " is " << age << std::endl;
    // }
    
    std::cout << std::endl;
}

// ============== Bonus: Practical Examples ==============

// Result type pattern
template<typename T>
using Result = std::tuple<bool, std::string, T>;

Result<int> parseInteger(const std::string& str) {
    // TODO: Return (success, error_message, value)
    // try {
    //     int value = std::stoi(str);
    //     return {true, "", value};
    // } catch (const std::exception& e) {
    //     return {false, e.what(), 0};
    // }
    
    return {false, "Not implemented", 0};  // Placeholder
}

void demonstratePracticalExamples() {
    std::cout << "=== Bonus: Practical Examples ===\n";
    
    // TODO: Use the Result type pattern
    // auto [ok, error, value] = parseInteger("123");
    // if (ok) {
    //     std::cout << "Parsed: " << value << std::endl;
    // } else {
    //     std::cout << "Error: " << error << std::endl;
    // }
    // 
    // auto [ok2, error2, value2] = parseInteger("not a number");
    // if (!ok2) {
    //     std::cout << "Parse failed: " << error2 << std::endl;
    // }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 68: std::array, std::pair & std::tuple\n";
    std::cout << "==========================================\n\n";
    
    demonstrateArray();
    demonstratePair();
    demonstrateTuple();
    demonstrateStructuredBindings();
    demonstratePracticalExamples();
    
    return 0;
}
