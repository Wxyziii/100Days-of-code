/**
 * Day 61: std::vector - Dynamic Array
 * 
 * std::vector is the most commonly used STL container.
 * It provides dynamic array functionality with automatic memory management.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>  // for std::accumulate

// ============== Task 1: Vector Fundamentals ==============

void demonstrateVectorBasics() {
    std::cout << "=== Task 1: Vector Fundamentals ===\n";
    
    // TODO: Create a vector of integers
    // std::vector<int> numbers;
    
    // TODO: Add elements using push_back (add 10, 20, 30, 40, 50)
    
    // TODO: Print all elements using a range-based for loop
    
    // TODO: Access and print the first element using []
    
    // TODO: Access and print the third element using at()
    
    // TODO: Try accessing an out-of-bounds element with at() 
    // (wrap in try-catch to handle std::out_of_range)
    
    // TODO: Remove the last element with pop_back()
    
    // TODO: Print the vector size
    
    std::cout << std::endl;
}

// ============== Task 2: Capacity Management ==============

void demonstrateCapacity() {
    std::cout << "=== Task 2: Capacity Management ===\n";
    
    // TODO: Create an empty vector of doubles
    
    // TODO: Print initial size and capacity
    
    // TODO: Add 10 elements one by one, printing size and capacity after each
    // Notice how capacity grows (typically doubles)
    
    // TODO: Use reserve() to pre-allocate space for 100 elements
    // Print the new capacity
    
    // TODO: Use shrink_to_fit() to reduce capacity to match size
    // Print the final capacity
    
    std::cout << std::endl;
}

// ============== Task 3: Vector Operations ==============

// TODO: Implement function to calculate sum of vector elements
// double calculateSum(const std::vector<double>& vec) {
//     // Use std::accumulate or a loop
// }

// TODO: Implement function to find minimum value
// double findMin(const std::vector<double>& vec) {
//     // Use std::min_element or a loop
// }

// TODO: Implement function to find maximum value
// double findMax(const std::vector<double>& vec) {
//     // Use std::max_element or a loop
// }

// TODO: Implement function to remove all occurrences of a value
// void removeAll(std::vector<int>& vec, int value) {
//     // Use erase-remove idiom: vec.erase(std::remove(...), vec.end())
// }

// TODO: Implement function to reverse a vector
// void reverseVector(std::vector<int>& vec) {
//     // Use std::reverse or swap elements manually
// }

void demonstrateOperations() {
    std::cout << "=== Task 3: Vector Operations ===\n";
    
    // TODO: Create a vector with values: 5.5, 2.3, 8.1, 1.9, 6.7
    
    // TODO: Call calculateSum and print result
    
    // TODO: Calculate and print average
    
    // TODO: Find and print min and max
    
    // TODO: Create an integer vector: 1, 2, 3, 2, 4, 2, 5
    // Remove all 2s and print result
    
    // TODO: Reverse the vector and print result
    
    std::cout << std::endl;
}

// ============== Task 4: 2D Vector ==============

void demonstrate2DVector() {
    std::cout << "=== Task 4: 2D Vector (Matrix) ===\n";
    
    // TODO: Define matrix dimensions (e.g., 3 rows, 4 columns)
    // int rows = 3, cols = 4;
    
    // TODO: Create a 2D vector (vector of vectors)
    // std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols));
    
    // TODO: Fill the matrix with values (e.g., row*cols + col)
    
    // TODO: Print the matrix in a formatted way
    // Example output:
    //  0  1  2  3
    //  4  5  6  7
    //  8  9 10 11
    
    // TODO: Access and print a specific element (e.g., matrix[1][2])
    
    std::cout << std::endl;
}

// ============== Bonus: emplace_back vs push_back ==============

struct Person {
    std::string name;
    int age;
    
    Person(const std::string& n, int a) : name(n), age(a) {
        std::cout << "  Constructor called for " << name << std::endl;
    }
    
    Person(const Person& other) : name(other.name), age(other.age) {
        std::cout << "  Copy constructor called for " << name << std::endl;
    }
    
    Person(Person&& other) noexcept : name(std::move(other.name)), age(other.age) {
        std::cout << "  Move constructor called for " << name << std::endl;
    }
};

void demonstrateEmplaceBack() {
    std::cout << "=== Bonus: emplace_back vs push_back ===\n";
    
    std::vector<Person> people;
    people.reserve(4);  // Prevent reallocation
    
    std::cout << "Using push_back:\n";
    // TODO: Add a Person using push_back (creates temp, then moves)
    // people.push_back(Person("Alice", 30));
    
    std::cout << "\nUsing emplace_back:\n";
    // TODO: Add a Person using emplace_back (constructs in-place)
    // people.emplace_back("Bob", 25);
    
    // Notice: emplace_back avoids the temporary object creation
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 61: std::vector - Dynamic Array\n";
    std::cout << "====================================\n\n";
    
    demonstrateVectorBasics();
    demonstrateCapacity();
    demonstrateOperations();
    demonstrate2DVector();
    demonstrateEmplaceBack();
    
    return 0;
}
