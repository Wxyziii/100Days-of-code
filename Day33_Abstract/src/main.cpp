/**
 * Day 33: Abstract Classes & Pure Virtual Functions
 * 
 * This program demonstrates abstract classes, pure virtual functions,
 * and how to design interfaces in C++.
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================================================
// TASK 1: Create Abstract Shape Class
// ============================================================================
// TODO: Create an abstract Shape class with:
// - Pure virtual method: double area() const = 0
// - Pure virtual method: double perimeter() const = 0
// - Virtual method with implementation: void describe() const
//   (prints "This is a shape")
// - Virtual destructor
// - Protected member: std::string color

class Shape {
protected:
    std::string color;
    
public:
    Shape(const std::string& c = "white") : color(c) {}
    
    // TODO: Add pure virtual area() method
    // virtual double area() const = 0;
    
    // TODO: Add pure virtual perimeter() method
    // virtual double perimeter() const = 0;
    
    // TODO: Add virtual describe() with default implementation
    
    // TODO: Add virtual destructor
    
    std::string getColor() const { return color; }
    void setColor(const std::string& c) { color = c; }
};

// ============================================================================
// TASK 2: Implement Concrete Shape Classes
// ============================================================================
// TODO: Create a Circle class that:
// - Inherits from Shape
// - Has private member: double radius
// - Constructor takes radius and optional color
// - Implements area(): π * r²
// - Implements perimeter(): 2 * π * r
// - Overrides describe() to include "Circle" and radius


// TODO: Create a Rectangle class that:
// - Inherits from Shape
// - Has private members: double width, double height
// - Constructor takes width, height, and optional color
// - Implements area(): width * height
// - Implements perimeter(): 2 * (width + height)
// - Overrides describe() to include dimensions


// TODO: Create a Triangle class that:
// - Inherits from Shape
// - Has private members: double a, b, c (three sides)
// - Constructor takes three sides and optional color
// - Implements area() using Heron's formula:
//   s = (a+b+c)/2, area = sqrt(s*(s-a)*(s-b)*(s-c))
// - Implements perimeter(): a + b + c
// - Overrides describe() to include side lengths


// ============================================================================
// TASK 3: Create Drawable Interface
// ============================================================================
// TODO: Create an abstract Drawable interface with:
// - Pure virtual method: void draw() const = 0
// - Pure virtual method: void erase() const = 0
// - Virtual destructor

class Drawable {
public:
    // TODO: Add pure virtual draw() method
    // TODO: Add pure virtual erase() method
    // TODO: Add virtual destructor
};

// TODO: Create a DrawableCircle class that:
// - Inherits from BOTH Circle AND Drawable (multiple inheritance)
// - Implements draw() to print ASCII art or description
// - Implements erase() to print "Erasing circle"


// ============================================================================
// TASK 4: Demonstrate Abstract Class Cannot Be Instantiated
// ============================================================================
void demonstrateAbstract() {
    std::cout << "=== Abstract Class Demo ===\n";
    
    // TODO: Uncomment to see compiler error:
    // Shape s;  // Error: cannot instantiate abstract class
    
    // TODO: Uncomment when classes are implemented:
    // Circle circle(5.0, "red");
    // std::cout << "Circle area: " << circle.area() << "\n";
    
    // But we CAN have pointers/references to abstract types:
    // Shape* shapePtr = &circle;  // OK!
    // std::cout << "Via pointer: " << shapePtr->area() << "\n";
    
    std::cout << "[Shape cannot be instantiated directly]\n";
    std::cout << "[But Shape* and Shape& work fine]\n\n";
}

// ============================================================================
// TASK 5: Polymorphic Shape Processing
// ============================================================================
// TODO: Create a function printShapeInfo that:
// - Takes a const Shape& reference
// - Prints the shape's description, area, perimeter, and color

void printShapeInfo(/* TODO: const Shape& shape */) {
    std::cout << "--- Shape Information ---\n";
    // TODO: Call shape.describe()
    // TODO: Print "Area: " << shape.area()
    // TODO: Print "Perimeter: " << shape.perimeter()
    // TODO: Print "Color: " << shape.getColor()
    std::cout << "------------------------\n";
}

// TODO: Create a function calculateTotalArea that:
// - Takes a vector of Shape pointers
// - Returns the sum of all areas

double calculateTotalArea(const std::vector<Shape*>& shapes) {
    double total = 0.0;
    // TODO: Loop through shapes and sum their areas
    // for (const Shape* shape : shapes) {
    //     if (shape) total += shape->area();
    // }
    return total;
}

// ============================================================================
// Abstract Class with Default Pure Virtual Implementation (Advanced)
// ============================================================================
class Logger {
public:
    // Pure virtual with default implementation
    virtual void log(const std::string& message) const = 0;
    virtual ~Logger() = default;
};

// Default implementation for pure virtual (must be defined outside class)
// void Logger::log(const std::string& message) const {
//     std::cout << "[LOG] " << message << "\n";
// }

// Derived class can use the default:
// void FileLogger::log(const std::string& message) const {
//     Logger::log(message);  // Call base implementation
//     // ... also write to file
// }

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 33: Abstract Classes & Pure Virtual Functions ===\n\n";
    
    // Task 4: Demonstrate abstract class
    demonstrateAbstract();
    
    // Test Task 1 & 2: Create concrete shapes
    std::cout << "--- Creating Shapes ---\n";
    // TODO: Create Circle, Rectangle, and Triangle objects
    // Circle circle(5.0, "red");
    // Rectangle rectangle(4.0, 6.0, "blue");
    // Triangle triangle(3.0, 4.0, 5.0, "green");
    std::cout << "[Create Circle, Rectangle, and Triangle objects]\n\n";
    
    // Test Task 5: Polymorphic processing
    std::cout << "--- Polymorphic Processing ---\n";
    // TODO: Use printShapeInfo with each shape
    // printShapeInfo(circle);
    // printShapeInfo(rectangle);
    // printShapeInfo(triangle);
    std::cout << "[Call printShapeInfo with each shape]\n\n";
    
    // Collection of shapes
    std::cout << "--- Shape Collection ---\n";
    // TODO: Create vector of Shape pointers
    // std::vector<Shape*> shapes = {&circle, &rectangle, &triangle};
    // 
    // std::cout << "All shapes:\n";
    // for (const Shape* s : shapes) {
    //     printShapeInfo(*s);
    // }
    // 
    // std::cout << "Total area: " << calculateTotalArea(shapes) << "\n";
    std::cout << "[Create vector of Shape* and process]\n\n";
    
    // Test Task 3: Multiple inheritance with Drawable
    std::cout << "--- Drawable Interface ---\n";
    // TODO: Create DrawableCircle and use both interfaces
    // DrawableCircle dc(3.0, "purple");
    // dc.describe();
    // dc.draw();
    // 
    // // Use as Shape
    // Shape* shapePtr = &dc;
    // std::cout << "Area via Shape*: " << shapePtr->area() << "\n";
    // 
    // // Use as Drawable
    // Drawable* drawPtr = &dc;
    // drawPtr->draw();
    std::cout << "[Create DrawableCircle and use both interfaces]\n\n";
    
    // Smart pointers with abstract classes
    std::cout << "--- Smart Pointers with Abstract Classes ---\n";
    // TODO: Use unique_ptr with abstract base
    // std::vector<std::unique_ptr<Shape>> smartShapes;
    // smartShapes.push_back(std::make_unique<Circle>(2.0));
    // smartShapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    // 
    // for (const auto& s : smartShapes) {
    //     printShapeInfo(*s);
    // }
    std::cout << "[Use unique_ptr<Shape> for safe polymorphism]\n\n";
    
    std::cout << "=== Key Points ===\n";
    std::cout << "1. Pure virtual: virtual func() = 0\n";
    std::cout << "2. Class with pure virtual = abstract\n";
    std::cout << "3. Cannot instantiate abstract classes\n";
    std::cout << "4. Must implement ALL pure virtuals\n";
    std::cout << "5. Interfaces = all pure virtual methods\n";
    
    return 0;
}
