/**
 * Day 23: Constructors & Destructors
 * 
 * Learn to properly initialize and clean up objects.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Create Default Constructor
// Create a Rectangle class with:
// - double width, height
// - Default constructor that sets width=1, height=1
// - double area() method that returns width * height
// ============================================

class Rectangle {
public:
    double width;
    double height;
    
    // TODO 1: Add default constructor here
    
    
    // ============================================
    // TODO 2: Create Parameterized Constructor
    // Add a constructor that takes width and height
    // Use parameter names w and h
    // ============================================
    
    
    double area() {
        return width * height;
    }
    
    void display() {
        std::cout << "Rectangle: " << width << " x " << height 
                  << " (Area: " << area() << ")" << std::endl;
    }
};

// ============================================
// TODO 3: Create Student Class with Initializer List
// Create a Student class with:
// - std::string name
// - const int id (must use initializer list!)
// - Constructor taking name and id using initializer list
// - void display() method
// ============================================

class Student {
public:
    // TODO 3: Add members and constructor with initializer list
    // Remember: const members MUST be initialized via initializer list
    
    
    void display() {
        // TODO 3: Print student info
        std::cout << "Student display not implemented" << std::endl;
    }
};

// ============================================
// TODO 4: Add a Destructor to Logger
// Create a Logger class that:
// - Prints "Logger created: <name>" in constructor
// - Prints "Logger destroyed: <name>" in destructor
// - Has a std::string name member
// ============================================

class Logger {
public:
    std::string name;
    
    Logger(std::string n) : name(n) {
        std::cout << "Logger created: " << name << std::endl;
    }
    
    // TODO 4: Add destructor here
    
};

// ============================================
// TODO 5: Track Object Count
// Create a Counter class that tracks how many instances exist:
// - static int count (class variable shared by all objects)
// - Constructor increments count
// - Destructor decrements count
// - static int getCount() returns current count
// ============================================

class Counter {
public:
    // TODO 5: Add static count variable
    
    
    // TODO 5: Add constructor that increments count
    
    
    // TODO 5: Add destructor that decrements count
    
    
    // TODO 5: Add static getCount() method
    
};

// TODO 5: Initialize static member outside class
// int Counter::count = 0;

int main() {
    std::cout << "=== Day 23: Constructors & Destructors ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Default Constructor
    std::cout << "--- Testing Default Constructor ---" << std::endl;
    Rectangle r1;
    r1.display();  // Should show 1 x 1
    std::cout << std::endl;

    // Test TODO 2: Parameterized Constructor
    std::cout << "--- Testing Parameterized Constructor ---" << std::endl;
    // Uncomment after completing TODO 2:
    // Rectangle r2(5.0, 3.0);
    // r2.display();  // Should show 5 x 3
    std::cout << std::endl;

    // Test TODO 3: Student with Initializer List
    std::cout << "--- Testing Student Class ---" << std::endl;
    // Uncomment after completing TODO 3:
    // Student s1("Alice", 1001);
    // s1.display();
    // Student s2("Bob", 1002);
    // s2.display();
    std::cout << std::endl;

    // Test TODO 4: Logger Destructor
    std::cout << "--- Testing Logger (watch for destructor) ---" << std::endl;
    {
        Logger log1("MainLog");
        Logger log2("DebugLog");
        std::cout << "Inside block..." << std::endl;
    }  // Destructors called here when scope ends
    std::cout << "Outside block - loggers should be destroyed" << std::endl;
    std::cout << std::endl;

    // Test TODO 5: Object Counter
    std::cout << "--- Testing Object Counter ---" << std::endl;
    // Uncomment after completing TODO 5:
    // std::cout << "Initial count: " << Counter::getCount() << std::endl;
    // Counter c1;
    // std::cout << "After c1: " << Counter::getCount() << std::endl;
    // Counter c2;
    // Counter c3;
    // std::cout << "After c2, c3: " << Counter::getCount() << std::endl;
    // {
    //     Counter c4;
    //     std::cout << "Inside block: " << Counter::getCount() << std::endl;
    // }
    // std::cout << "After block: " << Counter::getCount() << std::endl;
    std::cout << std::endl;

    return 0;
}
