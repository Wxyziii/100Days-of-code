/**
 * Day 25: Getters & Setters Design Pattern
 * 
 * Learn controlled access to private data.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>
#include <cmath>

// ============================================
// TODO 1: Basic Getter/Setter
// Create a Product class with:
// - private: std::string name, double price
// - public: getters and setters for both
// - Constructor that initializes both
// ============================================

class Product {
private:
    // TODO 1: Add private members
    
public:
    // TODO 1: Add constructor
    Product() {}
    
    // TODO 1: Add getters (use const!)
    
    
    // TODO 1: Add setters
    
    
    void display() const {
        // TODO 1: Display product info
        std::cout << "Product display not implemented" << std::endl;
    }
};

// ============================================
// TODO 2: Validation in Setter
// Create an Email class with:
// - private: std::string address
// - Setter that only accepts emails containing '@'
// - Getter that returns the address
// - isValid() method
// ============================================

class Email {
private:
    std::string address;
    bool valid;
    
public:
    Email() : address(""), valid(false) {}
    
    // TODO 2: Implement setAddress() with validation
    // Check if email contains '@' character
    void setAddress(const std::string& addr) {
        // TODO 2: Validate and set
    }
    
    // TODO 2: Implement getter
    std::string getAddress() const {
        return address;
    }
    
    // TODO 2: Implement isValid()
    bool isValid() const {
        return valid;
    }
};

// ============================================
// TODO 3: Read-Only Property
// Create a Counter class with:
// - private: int count
// - public: getCount() - getter only, NO setter
// - public: increment() and reset() methods
// ============================================

class Counter {
private:
    int count;
    
public:
    Counter() : count(0) {}
    
    // TODO 3: Add read-only getter (no setter!)
    
    
    // TODO 3: Add increment() method
    
    
    // TODO 3: Add reset() method
    
};

// ============================================
// TODO 4: Computed Properties
// Create a Circle class with:
// - private: double radius
// - Getter/setter for radius
// - getArea() - computed, not stored (π * r²)
// - getCircumference() - computed (2 * π * r)
// - getDiameter() - computed (2 * r)
// ============================================

class Circle {
private:
    double radius;
    static constexpr double PI = 3.14159265358979;
    
public:
    Circle(double r = 1.0) : radius(r) {}
    
    // TODO 4: Add getter/setter for radius
    
    
    // TODO 4: Add computed getArea()
    
    
    // TODO 4: Add computed getCircumference()
    
    
    // TODO 4: Add computed getDiameter()
    
    
    void display() const {
        // TODO 4: Display all properties
        std::cout << "Circle display not implemented" << std::endl;
    }
};

// ============================================
// TODO 5: Chained Setters
// Create a Person class with:
// - private: name, age, city
// - Setters that return Person& for chaining
// - Example usage: p.setName("Bob").setAge(25).setCity("Oslo");
// ============================================

class Person {
private:
    std::string name;
    int age;
    std::string city;
    
public:
    Person() : name(""), age(0), city("") {}
    
    // TODO 5: Implement chained setters (return *this)
    
    Person& setName(const std::string& n) {
        name = n;
        return *this;  // Example - implement others similarly
    }
    
    // TODO 5: Add setAge() with chaining
    
    
    // TODO 5: Add setCity() with chaining
    
    
    // Getters
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getCity() const { return city; }
    
    void display() const {
        std::cout << name << ", " << age << " years old, from " << city << std::endl;
    }
};

int main() {
    std::cout << "=== Day 25: Getters & Setters ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Basic Getter/Setter
    std::cout << "--- Testing Product Class ---" << std::endl;
    // Uncomment after completing TODO 1:
    // Product laptop("Laptop", 999.99);
    // laptop.display();
    // laptop.setPrice(899.99);
    // std::cout << "After price change: $" << laptop.getPrice() << std::endl;
    std::cout << std::endl;

    // Test TODO 2: Email Validation
    std::cout << "--- Testing Email Validation ---" << std::endl;
    Email email1;
    email1.setAddress("user@example.com");
    std::cout << "Email: " << email1.getAddress() 
              << " - Valid: " << (email1.isValid() ? "Yes" : "No") << std::endl;
    
    Email email2;
    email2.setAddress("invalid-email");
    std::cout << "Email: " << email2.getAddress() 
              << " - Valid: " << (email2.isValid() ? "Yes" : "No") << std::endl;
    std::cout << std::endl;

    // Test TODO 3: Read-Only Counter
    std::cout << "--- Testing Read-Only Counter ---" << std::endl;
    Counter counter;
    // Uncomment after completing TODO 3:
    // std::cout << "Initial: " << counter.getCount() << std::endl;
    // counter.increment();
    // counter.increment();
    // counter.increment();
    // std::cout << "After 3 increments: " << counter.getCount() << std::endl;
    // counter.reset();
    // std::cout << "After reset: " << counter.getCount() << std::endl;
    // counter.setCount(10);  // This should NOT compile - no setter!
    std::cout << std::endl;

    // Test TODO 4: Computed Properties
    std::cout << "--- Testing Circle Computed Properties ---" << std::endl;
    Circle circle(5.0);
    // Uncomment after completing TODO 4:
    // std::cout << "Radius: " << circle.getRadius() << std::endl;
    // std::cout << "Diameter: " << circle.getDiameter() << std::endl;
    // std::cout << "Area: " << circle.getArea() << std::endl;
    // std::cout << "Circumference: " << circle.getCircumference() << std::endl;
    std::cout << std::endl;

    // Test TODO 5: Chained Setters
    std::cout << "--- Testing Chained Setters ---" << std::endl;
    Person person;
    // Uncomment after completing TODO 5:
    // person.setName("Alice").setAge(30).setCity("Bergen");
    // person.display();
    std::cout << std::endl;

    return 0;
}
