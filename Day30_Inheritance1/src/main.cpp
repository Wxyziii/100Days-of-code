/**
 * Day 30: Inheritance Basics
 * 
 * Learn to create class hierarchies using inheritance.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Basic Inheritance
// Create an Animal base class with:
// - protected: std::string name
// - public: constructor, getName(), eat(), sleep()
//
// Create a Dog derived class that:
// - Inherits publicly from Animal
// - Adds bark() method
// - Adds fetch() method
// ============================================

class Animal {
protected:
    std::string name;
    
public:
    Animal(const std::string& n) : name(n) {
        std::cout << "Animal constructor: " << name << std::endl;
    }
    
    std::string getName() const { return name; }
    
    void eat() {
        std::cout << name << " is eating." << std::endl;
    }
    
    void sleep() {
        std::cout << name << " is sleeping." << std::endl;
    }
};

// TODO 1: Create Dog class that inherits from Animal
// class Dog : public Animal {
//     // Add bark() and fetch() methods
// };



// ============================================
// TODO 2: Constructor Inheritance
// Create a Person base class with name and age
// Create a Student derived class that adds school
// Student constructor must call Person constructor
// ============================================

class Person {
protected:
    std::string name;
    int age;
    
public:
    Person(const std::string& n, int a) : name(n), age(a) {
        std::cout << "Person constructor: " << name << std::endl;
    }
    
    void introduce() {
        std::cout << "Hi, I'm " << name << ", " << age << " years old." << std::endl;
    }
};

// TODO 2: Create Student class that inherits from Person
// - Add private member: std::string school
// - Constructor takes name, age, and school
// - Call Person constructor in initializer list
// - Add study() method
// - Override introduce() to also mention school

class Student : public Person {
private:
    // TODO 2: Add school member
    
public:
    // TODO 2: Add constructor that calls Person constructor
    Student(const std::string& n, int a) : Person(n, a) {
        // Change this to accept school parameter
    }
    
    // TODO 2: Add study() method
    
    
    // TODO 2: Override introduce() to include school
};

// ============================================
// TODO 3: Method Overriding
// Create a Shape base class with:
// - virtual void draw() - prints "Drawing a shape"
// - virtual double area() - returns 0
//
// Create Circle derived class that:
// - Has private radius
// - Overrides draw() to print "Drawing a circle"
// - Overrides area() to return correct area
// ============================================

class Shape {
public:
    Shape() {
        std::cout << "Shape constructor" << std::endl;
    }
    
    void draw() {
        std::cout << "Drawing a shape" << std::endl;
    }
    
    double area() {
        return 0.0;
    }
};

// TODO 3: Create Circle class that inherits from Shape
// - Add private: double radius
// - Constructor takes radius
// - Override draw() to print "Drawing a circle with radius X"
// - Override area() to return PI * radius * radius

class Circle : public Shape {
private:
    double radius;
    static constexpr double PI = 3.14159265358979;
    
public:
    Circle(double r) : Shape(), radius(r) {}
    
    // TODO 3: Override draw()
    
    
    // TODO 3: Override area()
    
};

// ============================================
// TODO 4: Using Protected Members
// Create an Employee base class with:
// - protected: name, baseSalary
// - public: constructor, getName(), calculatePay()
//
// Create Manager derived class that:
// - Accesses protected baseSalary
// - Adds bonus
// - Overrides calculatePay() to include bonus
// ============================================

class Employee {
protected:
    std::string name;
    double baseSalary;
    
public:
    Employee(const std::string& n, double salary) 
        : name(n), baseSalary(salary) {}
    
    std::string getName() const { return name; }
    
    double calculatePay() {
        return baseSalary;
    }
    
    void displayInfo() {
        std::cout << name << " - Pay: $" << calculatePay() << std::endl;
    }
};

// TODO 4: Create Manager class that inherits from Employee
// - Add private: double bonus
// - Constructor takes name, salary, bonus
// - Override calculatePay() to return baseSalary + bonus
// Hint: Manager can access baseSalary directly (it's protected)

class Manager : public Employee {
private:
    // TODO 4: Add bonus member
    
public:
    // TODO 4: Add constructor
    Manager(const std::string& n, double salary) : Employee(n, salary) {
        // Change to accept bonus parameter
    }
    
    // TODO 4: Override calculatePay()
    
};

// ============================================
// TODO 5: Multi-Level Inheritance
// Create a three-level hierarchy:
// Vehicle (base) -> Car (derived) -> SportsCar (derived from Car)
//
// Vehicle: brand, year, start(), stop()
// Car: adds numDoors, honk()
// SportsCar: adds topSpeed, turboBoost()
// ============================================

class Vehicle {
protected:
    std::string brand;
    int year;
    
public:
    Vehicle(const std::string& b, int y) : brand(b), year(y) {}
    
    void start() {
        std::cout << brand << " starting..." << std::endl;
    }
    
    void stop() {
        std::cout << brand << " stopping..." << std::endl;
    }
    
    void displayInfo() {
        std::cout << year << " " << brand << std::endl;
    }
};

// TODO 5: Create Car class that inherits from Vehicle
// - Add protected: int numDoors
// - Constructor calls Vehicle constructor
// - Add honk() method

class Car : public Vehicle {
protected:
    // TODO 5: Add numDoors
    int numDoors;
    
public:
    // TODO 5: Add constructor
    Car(const std::string& b, int y, int doors) 
        : Vehicle(b, y), numDoors(doors) {}
    
    // TODO 5: Add honk() method
    
};

// TODO 5: Create SportsCar class that inherits from Car
// - Add private: int topSpeed
// - Constructor calls Car constructor
// - Add turboBoost() method
// - Override displayInfo() to show all details

class SportsCar : public Car {
private:
    // TODO 5: Add topSpeed
    
public:
    // TODO 5: Add constructor
    SportsCar(const std::string& b, int y, int doors, int speed)
        : Car(b, y, doors) {
        // TODO 5: Initialize topSpeed
    }
    
    // TODO 5: Add turboBoost() method
    
    
    // TODO 5: Override displayInfo()
    
};

int main() {
    std::cout << "=== Day 30: Inheritance Basics ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Basic Inheritance
    std::cout << "--- Testing Animal/Dog ---" << std::endl;
    Animal generic("Generic Animal");
    generic.eat();
    generic.sleep();
    std::cout << std::endl;
    
    // Uncomment after completing TODO 1:
    // Dog buddy("Buddy");
    // buddy.eat();      // Inherited
    // buddy.sleep();    // Inherited
    // buddy.bark();     // Dog's own method
    // buddy.fetch();    // Dog's own method
    std::cout << std::endl;

    // Test TODO 2: Constructor Inheritance
    std::cout << "--- Testing Person/Student ---" << std::endl;
    Person person("Alice", 30);
    person.introduce();
    std::cout << std::endl;
    
    // Uncomment after completing TODO 2:
    // Student student("Bob", 20, "MIT");
    // student.introduce();  // Should mention school
    // student.study();
    std::cout << std::endl;

    // Test TODO 3: Method Overriding
    std::cout << "--- Testing Shape/Circle ---" << std::endl;
    Shape shape;
    shape.draw();
    std::cout << "Area: " << shape.area() << std::endl;
    std::cout << std::endl;
    
    Circle circle(5.0);
    circle.draw();  // Should say "Drawing a circle..."
    std::cout << "Area: " << circle.area() << std::endl;  // Should be ~78.54
    std::cout << std::endl;

    // Test TODO 4: Protected Members
    std::cout << "--- Testing Employee/Manager ---" << std::endl;
    Employee emp("John", 50000);
    emp.displayInfo();
    
    // Uncomment after completing TODO 4:
    // Manager mgr("Sarah", 70000, 15000);
    // mgr.displayInfo();  // Should show 85000
    std::cout << std::endl;

    // Test TODO 5: Multi-Level Inheritance
    std::cout << "--- Testing Vehicle/Car/SportsCar ---" << std::endl;
    Vehicle vehicle("Generic", 2020);
    vehicle.start();
    vehicle.displayInfo();
    std::cout << std::endl;
    
    Car car("Toyota", 2022, 4);
    car.start();
    car.displayInfo();
    // Uncomment after completing TODO 5:
    // car.honk();
    std::cout << std::endl;
    
    SportsCar sports("Ferrari", 2023, 2, 320);
    sports.start();
    sports.displayInfo();
    // Uncomment after completing TODO 5:
    // sports.honk();
    // sports.turboBoost();
    std::cout << std::endl;

    return 0;
}
