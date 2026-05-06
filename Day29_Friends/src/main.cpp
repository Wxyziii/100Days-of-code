/**
 * Day 29: Friend Functions & Classes
 * 
 * Learn to grant special access to external functions and classes.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>
#include <cmath>

// ============================================
// TODO 1: Basic Friend Function
// Create a Rectangle class with private width and height
// Create a friend function calculateArea that computes area
// ============================================

class Rectangle {
private:
    double width;
    double height;
    
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    
    // TODO 1: Declare friend function
    // friend double calculateArea(const Rectangle& r);
    
};

// TODO 1: Implement friend function
// double calculateArea(const Rectangle& r) {
//     // Can access r.width and r.height directly
// }



// ============================================
// TODO 2: Friend for Comparison
// Create a BankAccount class with private balance
// Create a friend function hasMoreMoney(acc1, acc2) 
// that returns true if acc1 has more money than acc2
// ============================================

class BankAccount {
private:
    std::string owner;
    double balance;
    
public:
    BankAccount(const std::string& o, double b) : owner(o), balance(b) {}
    
    std::string getOwner() const { return owner; }
    
    // TODO 2: Declare friend function for comparison
    // friend bool hasMoreMoney(const BankAccount& a, const BankAccount& b);
    
};

// TODO 2: Implement friend comparison function



// ============================================
// TODO 3: Friend Class
// Create Engine class with private horsepower
// Create Car class as a friend that can access Engine internals
// ============================================

// Forward declaration needed
class Car;

class Engine {
private:
    int horsepower;
    int rpm;
    
public:
    Engine(int hp, int r) : horsepower(hp), rpm(r) {}
    
    // TODO 3: Declare Car as a friend class
    // friend class Car;
    
};

class Car {
private:
    std::string model;
    Engine engine;
    
public:
    Car(const std::string& m, int hp, int rpm) 
        : model(m), engine(hp, rpm) {}
    
    // TODO 3: Implement displaySpecs() that accesses Engine's private members
    void displaySpecs() const {
        std::cout << model << std::endl;
        // TODO 3: Print engine.horsepower and engine.rpm
        // This only works if Car is a friend of Engine!
    }
};

// ============================================
// TODO 4: Friend and Operator Overloading
// Create a Vector2D class with private x, y
// Use friend functions to overload << and ==
// ============================================

class Vector2D {
private:
    double x, y;
    
public:
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}
    
    // TODO 4: Declare friend operator<<
    // friend std::ostream& operator<<(std::ostream& os, const Vector2D& v);
    
    // TODO 4: Declare friend operator==
    // friend bool operator==(const Vector2D& a, const Vector2D& b);
    
    // TODO 4: Declare friend operator+
    // friend Vector2D operator+(const Vector2D& a, const Vector2D& b);
};

// TODO 4: Implement friend operators outside class
// std::ostream& operator<<(std::ostream& os, const Vector2D& v) { ... }
// bool operator==(const Vector2D& a, const Vector2D& b) { ... }
// Vector2D operator+(const Vector2D& a, const Vector2D& b) { ... }



// ============================================
// TODO 5: Mutual Friendship
// Create Temperature class (stores Celsius)
// Create Thermometer class (can read and set Temperature)
// Make them friends of each other
// ============================================

// Forward declaration
class Thermometer;

class Temperature {
private:
    double celsius;
    
public:
    Temperature(double c = 0) : celsius(c) {}
    
    // TODO 5: Declare Thermometer as friend
    
    
    // Method that might need Thermometer access
    void display() const {
        std::cout << celsius << "°C (" << (celsius * 9/5 + 32) << "°F)" << std::endl;
    }
};

class Thermometer {
private:
    std::string location;
    
public:
    Thermometer(const std::string& loc) : location(loc) {}
    
    // TODO 5: Declare Temperature as friend
    
    
    // TODO 5: Implement readTemperature() - reads private celsius
    double readTemperature(const Temperature& t) const {
        // TODO 5: Access t.celsius directly (friend access)
        return 0;  // Change this
    }
    
    // TODO 5: Implement setTemperature() - sets private celsius  
    void setTemperature(Temperature& t, double newCelsius) {
        // TODO 5: Set t.celsius directly (friend access)
    }
    
    std::string getLocation() const { return location; }
};

int main() {
    std::cout << "=== Day 29: Friend Functions & Classes ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Basic Friend Function
    std::cout << "--- Testing Friend Function ---" << std::endl;
    Rectangle rect(5.0, 3.0);
    // Uncomment after completing TODO 1:
    // double area = calculateArea(rect);
    // std::cout << "Rectangle area: " << area << std::endl;  // Expected: 15
    std::cout << std::endl;

    // Test TODO 2: Friend Comparison
    std::cout << "--- Testing Friend Comparison ---" << std::endl;
    BankAccount alice("Alice", 5000.0);
    BankAccount bob("Bob", 3000.0);
    // Uncomment after completing TODO 2:
    // std::cout << alice.getOwner() << " has more money than " << bob.getOwner() 
    //           << ": " << (hasMoreMoney(alice, bob) ? "Yes" : "No") << std::endl;
    // std::cout << bob.getOwner() << " has more money than " << alice.getOwner()
    //           << ": " << (hasMoreMoney(bob, alice) ? "Yes" : "No") << std::endl;
    std::cout << std::endl;

    // Test TODO 3: Friend Class
    std::cout << "--- Testing Friend Class ---" << std::endl;
    Car myCar("Tesla Model S", 670, 18000);
    myCar.displaySpecs();  // Should show model and engine details
    std::cout << std::endl;

    // Test TODO 4: Friend Operators
    std::cout << "--- Testing Friend Operators ---" << std::endl;
    Vector2D v1(3.0, 4.0);
    Vector2D v2(1.0, 2.0);
    Vector2D v3(3.0, 4.0);
    // Uncomment after completing TODO 4:
    // std::cout << "v1 = " << v1 << std::endl;
    // std::cout << "v2 = " << v2 << std::endl;
    // std::cout << "v1 + v2 = " << (v1 + v2) << std::endl;
    // std::cout << "v1 == v3: " << (v1 == v3 ? "true" : "false") << std::endl;
    // std::cout << "v1 == v2: " << (v1 == v2 ? "true" : "false") << std::endl;
    std::cout << std::endl;

    // Test TODO 5: Mutual Friendship
    std::cout << "--- Testing Mutual Friendship ---" << std::endl;
    Temperature roomTemp(22.5);
    Thermometer sensor("Living Room");
    
    std::cout << "Sensor location: " << sensor.getLocation() << std::endl;
    std::cout << "Current temperature: ";
    roomTemp.display();
    
    // Uncomment after completing TODO 5:
    // std::cout << "Reading via thermometer: " << sensor.readTemperature(roomTemp) << "°C" << std::endl;
    // sensor.setTemperature(roomTemp, 25.0);
    // std::cout << "After adjustment: ";
    // roomTemp.display();
    std::cout << std::endl;

    return 0;
}
