/**
 * Day 28: Operator Overloading Advanced (<<, [], ())
 * 
 * Learn advanced operator overloading for custom types.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>

// ============================================
// TODO 1: Overload << for Point Class
// Create a Point class with x, y coordinates
// Overload << to print as "(x, y)"
// ============================================

class Point {
private:
    double x, y;
    
public:
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    
    double getX() const { return x; }
    double getY() const { return y; }
    
    // TODO 1: Declare friend operator<<
    // Hint: friend std::ostream& operator<<(std::ostream& os, const Point& p);
    
};

// TODO 1: Implement operator<< outside class
// Should output: (x, y)
// Remember to return os for chaining!



// ============================================
// TODO 2: Overload << for Book Class
// Create a Book class with title, author, year
// Overload << to display formatted info
// ============================================

class Book {
private:
    std::string title;
    std::string author;
    int year;
    
public:
    Book(const std::string& t, const std::string& a, int y)
        : title(t), author(a), year(y) {}
    
    // TODO 2: Add friend declaration for operator<<
    
};

// TODO 2: Implement operator<<
// Format: "Title" by Author (Year)



// ============================================
// TODO 3: Overload [] for SafeArray
// Create a SafeArray class that:
// - Stores 10 integers
// - Provides bounds-checked [] access
// - Throws exception for invalid index
// - Has both const and non-const versions
// ============================================

class SafeArray {
private:
    static const int SIZE = 10;
    int data[SIZE];
    
public:
    SafeArray() {
        for (int i = 0; i < SIZE; i++) {
            data[i] = 0;
        }
    }
    
    int getSize() const { return SIZE; }
    
    // TODO 3: Implement non-const operator[]
    // - Check bounds (0 to SIZE-1)
    // - Throw std::out_of_range if invalid
    // - Return reference to allow modification
    int& operator[](int index) {
        // TODO 3: Add bounds checking and return element
        return data[0];  // Change this
    }
    
    // TODO 3: Implement const operator[]
    // Same as above but returns const reference
    const int& operator[](int index) const {
        // TODO 3: Add bounds checking and return element
        return data[0];  // Change this
    }
};

// ============================================
// TODO 4: Create a Functor (PowerOf)
// Create a functor that raises numbers to a power
// The power is set in constructor
// operator() takes a number and returns it raised to the power
// ============================================

class PowerOf {
private:
    int exponent;
    
public:
    PowerOf(int exp) : exponent(exp) {}
    
    // TODO 4: Implement operator()
    // Takes a double, returns it raised to exponent
    // Hint: Use std::pow from <cmath>
    double operator()(double value) const {
        // TODO 4: Implement
        return value;  // Change this
    }
};

// ============================================
// TODO 5: String-Indexed Container
// Create a SimpleMap class that:
// - Stores up to 10 key-value pairs (string -> int)
// - Overloads [] to access by string key
// - Creates new entry if key doesn't exist
// ============================================

class SimpleMap {
private:
    static const int MAX_SIZE = 10;
    std::string keys[MAX_SIZE];
    int values[MAX_SIZE];
    int count;
    
    // Helper to find index of key (-1 if not found)
    int findKey(const std::string& key) const {
        for (int i = 0; i < count; i++) {
            if (keys[i] == key) return i;
        }
        return -1;
    }
    
public:
    SimpleMap() : count(0) {}
    
    // TODO 5: Implement operator[]
    // - If key exists, return reference to its value
    // - If key doesn't exist, add it with value 0
    // - Return reference to allow assignment
    int& operator[](const std::string& key) {
        // TODO 5: Implement key lookup and insertion
        // Hint: First check if key exists using findKey()
        // If not, add new key-value pair
        
        static int dummy = 0;  // Remove this
        return dummy;          // Change this
    }
    
    // Read-only access
    int get(const std::string& key) const {
        int idx = findKey(key);
        if (idx == -1) return 0;
        return values[idx];
    }
    
    void display() const {
        std::cout << "{ ";
        for (int i = 0; i < count; i++) {
            if (i > 0) std::cout << ", ";
            std::cout << keys[i] << ": " << values[i];
        }
        std::cout << " }" << std::endl;
    }
};

int main() {
    std::cout << "=== Day 28: Advanced Operator Overloading ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Point << operator
    std::cout << "--- Testing Point << Operator ---" << std::endl;
    Point p1(3.5, 4.2);
    Point p2(-1, 7);
    // Uncomment after completing TODO 1:
    // std::cout << "p1 = " << p1 << std::endl;
    // std::cout << "p2 = " << p2 << std::endl;
    // std::cout << "Points: " << p1 << " and " << p2 << std::endl;  // Test chaining
    std::cout << std::endl;

    // Test TODO 2: Book << operator
    std::cout << "--- Testing Book << Operator ---" << std::endl;
    Book book1("1984", "George Orwell", 1949);
    Book book2("The Hobbit", "J.R.R. Tolkien", 1937);
    // Uncomment after completing TODO 2:
    // std::cout << book1 << std::endl;
    // std::cout << book2 << std::endl;
    std::cout << std::endl;

    // Test TODO 3: SafeArray [] operator
    std::cout << "--- Testing SafeArray [] Operator ---" << std::endl;
    SafeArray arr;
    arr[0] = 10;
    arr[5] = 50;
    arr[9] = 90;
    std::cout << "arr[0] = " << arr[0] << std::endl;
    std::cout << "arr[5] = " << arr[5] << std::endl;
    std::cout << "arr[9] = " << arr[9] << std::endl;
    
    // Test bounds checking (uncomment to test exception)
    // try {
    //     arr[10] = 100;  // Should throw
    // } catch (const std::out_of_range& e) {
    //     std::cout << "Exception caught: " << e.what() << std::endl;
    // }
    std::cout << std::endl;

    // Test TODO 4: PowerOf functor
    std::cout << "--- Testing PowerOf Functor ---" << std::endl;
    PowerOf square(2);
    PowerOf cube(3);
    
    std::cout << "square(5) = " << square(5) << std::endl;   // Expected: 25
    std::cout << "cube(3) = " << cube(3) << std::endl;       // Expected: 27
    std::cout << "square(1.5) = " << square(1.5) << std::endl; // Expected: 2.25
    std::cout << std::endl;

    // Test TODO 5: SimpleMap [] operator
    std::cout << "--- Testing SimpleMap [] Operator ---" << std::endl;
    SimpleMap scores;
    scores["Alice"] = 95;
    scores["Bob"] = 87;
    scores["Charlie"] = 92;
    
    std::cout << "Alice's score: " << scores["Alice"] << std::endl;
    std::cout << "Bob's score: " << scores["Bob"] << std::endl;
    
    // Modify existing
    scores["Bob"] = 89;
    std::cout << "Bob's new score: " << scores["Bob"] << std::endl;
    
    // Access non-existent (should create with 0)
    std::cout << "David's score: " << scores["David"] << std::endl;
    
    scores.display();
    std::cout << std::endl;

    return 0;
}
