/**
 * Day 71: STL Algorithms - transform, accumulate, for_each
 * 
 * Learn to use powerful STL algorithms that replace raw loops
 * with expressive, efficient, and safer alternatives.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <iomanip>

// ============================================================
// TASK 1: Data Transformation with std::transform
// ============================================================

void task1_transform() {
    std::cout << "=== Task 1: std::transform ===" << std::endl;
    
    // --- Part A: Temperature Conversion ---
    std::vector<double> celsius = {0.0, 20.0, 37.0, 100.0};
    std::vector<double> fahrenheit(celsius.size());
    
    // TODO: Use std::transform to convert Celsius to Fahrenheit
    // Formula: F = C * 9/5 + 32
    // Store results in fahrenheit vector
    
    std::cout << "Celsius to Fahrenheit:" << std::endl;
    for (size_t i = 0; i < celsius.size(); ++i) {
        std::cout << celsius[i] << "C = " << fahrenheit[i] << "F" << std::endl;
    }
    
    // --- Part B: String to Uppercase ---
    std::vector<std::string> words = {"hello", "world", "cpp"};
    std::vector<std::string> uppercased(words.size());
    
    // TODO: Use std::transform to convert each string to uppercase
    // Hint: You'll need another transform inside for each character
    // Or use a helper lambda that transforms a single string
    
    std::cout << "\nUppercased words:" << std::endl;
    for (const auto& word : uppercased) {
        std::cout << word << " ";
    }
    std::cout << std::endl;
    
    // --- Part C: Combining Two Vectors ---
    std::vector<int> prices = {100, 200, 150};
    std::vector<double> discounts = {0.1, 0.2, 0.15};  // 10%, 20%, 15% off
    std::vector<double> finalPrices(prices.size());
    
    // TODO: Use binary std::transform to calculate final prices
    // final = price * (1 - discount)
    
    std::cout << "\nFinal prices after discount:" << std::endl;
    for (size_t i = 0; i < prices.size(); ++i) {
        std::cout << "Original: $" << prices[i] 
                  << " -> Final: $" << finalPrices[i] << std::endl;
    }
}

// ============================================================
// TASK 2: Statistical Calculations with std::accumulate
// ============================================================

void task2_accumulate() {
    std::cout << "\n=== Task 2: std::accumulate ===" << std::endl;
    
    std::vector<int> numbers = {10, 25, 30, 45, 50};
    
    // --- Part A: Sum and Average ---
    // TODO: Use std::accumulate to calculate sum
    int sum = 0;  // Replace with accumulate
    
    // TODO: Calculate average (be careful with integer division!)
    double average = 0.0;
    
    std::cout << "Numbers: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\nSum: " << sum << std::endl;
    std::cout << "Average: " << average << std::endl;
    
    // --- Part B: Product ---
    std::vector<int> factors = {2, 3, 4, 5};
    
    // TODO: Use std::accumulate with custom binary operation to find product
    // Hint: initial value should be 1, not 0
    long long product = 0;  // Replace with accumulate
    
    std::cout << "\nProduct of factors: " << product << std::endl;
    
    // --- Part C: String Concatenation with Delimiter ---
    std::vector<std::string> items = {"apple", "banana", "cherry", "date"};
    
    // TODO: Use std::accumulate to join strings with ", " delimiter
    // Expected: "apple, banana, cherry, date"
    // Hint: Be careful with the first element (no leading delimiter)
    std::string joined = "";  // Replace with accumulate
    
    std::cout << "\nJoined string: " << joined << std::endl;
    
    // --- Part D: Find Maximum Using Accumulate ---
    std::vector<int> values = {42, 17, 93, 28, 65};
    
    // TODO: Use std::accumulate to find maximum value
    // Hint: Use std::max in the binary operation
    int maximum = 0;  // Replace with accumulate
    
    std::cout << "\nMaximum value: " << maximum << std::endl;
}

// ============================================================
// TASK 3: Processing with std::for_each
// ============================================================

struct Student {
    std::string name;
    int score;
};

void task3_for_each() {
    std::cout << "\n=== Task 3: std::for_each ===" << std::endl;
    
    std::vector<Student> students = {
        {"Alice", 85},
        {"Bob", 72},
        {"Charlie", 91},
        {"Diana", 68}
    };
    
    // --- Part A: Formatted Output ---
    std::cout << "Student Report:" << std::endl;
    std::cout << std::string(30, '-') << std::endl;
    
    // TODO: Use std::for_each to print each student's info
    // Format: "Name: Alice      | Score: 85"
    
    // --- Part B: Grade Curve (Modify in Place) ---
    int curvePoints = 5;
    
    // TODO: Use std::for_each to add curvePoints to each student's score
    // Remember: capture curvePoints and use reference to modify
    
    std::cout << "\nAfter " << curvePoints << " point curve:" << std::endl;
    for (const auto& s : students) {
        std::cout << s.name << ": " << s.score << std::endl;
    }
    
    // --- Part C: Count with Side Effect ---
    int passingCount = 0;
    int passingThreshold = 75;
    
    // TODO: Use std::for_each to count students with score >= threshold
    // Capture passingCount by reference
    
    std::cout << "\nStudents passing (>= " << passingThreshold << "): " 
              << passingCount << std::endl;
}

// ============================================================
// TASK 4: Chaining Operations
// ============================================================

void task4_chaining() {
    std::cout << "\n=== Task 4: Chaining Operations ===" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // Goal: Find the sum of squares of even numbers
    // Steps: 1) Copy even numbers  2) Square them  3) Sum them
    
    // TODO: Step 1 - Use std::copy_if to get even numbers
    std::vector<int> evens;
    // Hint: use std::back_inserter(evens) as output iterator
    
    // TODO: Step 2 - Use std::transform to square the even numbers
    
    // TODO: Step 3 - Use std::accumulate to sum the squared values
    int sumOfSquaresOfEvens = 0;
    
    std::cout << "Original numbers: ";
    for (int n : numbers) std::cout << n << " ";
    
    std::cout << "\nEven numbers: ";
    for (int n : evens) std::cout << n << " ";
    
    std::cout << "\nSum of squares of evens: " << sumOfSquaresOfEvens << std::endl;
    // Expected: 2² + 4² + 6² + 8² + 10² = 4 + 16 + 36 + 64 + 100 = 220
}

// ============================================================
// BONUS: Advanced Accumulate - Min and Max in Single Pass
// ============================================================

void bonus_minmax_accumulate() {
    std::cout << "\n=== Bonus: Min/Max with accumulate ===" << std::endl;
    
    std::vector<int> data = {42, 17, 93, 8, 65, 28, 51};
    
    // TODO: Use std::accumulate to find both min and max in a single pass
    // Hint: Use std::pair<int, int> as the accumulator type
    // Initial value: {first_element, first_element} or {INT_MAX, INT_MIN}
    
    // auto result = std::accumulate(...);
    
    std::cout << "Data: ";
    for (int n : data) std::cout << n << " ";
    std::cout << std::endl;
    
    // std::cout << "Minimum: " << result.first << std::endl;
    // std::cout << "Maximum: " << result.second << std::endl;
}

// ============================================================
// DEMONSTRATION: Transform with back_inserter
// ============================================================

void demo_back_inserter() {
    std::cout << "\n=== Demo: Transform with back_inserter ===" << std::endl;
    
    std::vector<int> source = {1, 2, 3, 4, 5};
    std::vector<int> destination;  // Empty - no need to pre-size!
    
    // Using back_inserter - automatically grows the vector
    std::transform(source.begin(), source.end(),
                   std::back_inserter(destination),
                   [](int n) { return n * 10; });
    
    std::cout << "Source: ";
    for (int n : source) std::cout << n << " ";
    std::cout << "\nDestination: ";
    for (int n : destination) std::cout << n << " ";
    std::cout << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 71: STL Algorithms                    ║" << std::endl;
    std::cout << "║  transform, accumulate, for_each           ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_transform();
    task2_accumulate();
    task3_for_each();
    task4_chaining();
    
    demo_back_inserter();
    bonus_minmax_accumulate();
    
    return 0;
}
