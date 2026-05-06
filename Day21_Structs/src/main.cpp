/**
 * Day 21: Structs - Grouping Related Data
 * 
 * Learn to create and use structs to organize related data.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Define a Point struct
// Create a struct called Point with:
// - double x
// - double y
// ============================================



// ============================================
// TODO 2: Define a Rectangle struct
// Create a struct called Rectangle with:
// - Point topLeft
// - Point bottomRight
// ============================================



// ============================================
// TODO 3: Calculate Rectangle Area
// Write a function: double calculateArea(const Rectangle& rect)
// Returns the area of the rectangle
// Area = width * height
// Hint: width = bottomRight.x - topLeft.x
//       height = bottomRight.y - topLeft.y (use absolute value)
// ============================================



// Example struct provided for reference
struct Product {
    std::string name;
    double price;
    int quantity;
};

// ============================================
// TODO 4: Create an array of Products
// In main(), create an array of 3 Product structs
// Initialize with sample data (e.g., "Laptop", 999.99, 5)
// ============================================



// ============================================
// TODO 5: Find Most Expensive Product
// Write a function: Product findMostExpensive(const Product products[], int size)
// Returns the product with the highest price
// ============================================



void printProduct(const Product& p) {
    std::cout << p.name << " - $" << p.price 
              << " (Qty: " << p.quantity << ")" << std::endl;
}

int main() {
    std::cout << "=== Day 21: Structs ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1 & 2: Point and Rectangle
    std::cout << "--- Testing Point and Rectangle ---" << std::endl;
    // Uncomment after completing TODO 1 & 2:
    // Point p1 = {0.0, 10.0};
    // Point p2 = {5.0, 0.0};
    // Rectangle rect = {p1, p2};
    // std::cout << "Rectangle from (" << rect.topLeft.x << ", " << rect.topLeft.y << ")";
    // std::cout << " to (" << rect.bottomRight.x << ", " << rect.bottomRight.y << ")" << std::endl;
    std::cout << std::endl;

    // Test TODO 3: Calculate Area
    std::cout << "--- Testing Calculate Area ---" << std::endl;
    // Uncomment after completing TODO 3:
    // double area = calculateArea(rect);
    // std::cout << "Area: " << area << " square units" << std::endl;
    std::cout << std::endl;

    // Test TODO 4: Array of Products
    std::cout << "--- Testing Product Array ---" << std::endl;
    // TODO 4: Create and initialize your products array here
    // Then print each product using printProduct()
    std::cout << std::endl;

    // Test TODO 5: Find Most Expensive
    std::cout << "--- Testing Find Most Expensive ---" << std::endl;
    // Uncomment after completing TODO 4 & 5:
    // Product expensive = findMostExpensive(products, 3);
    // std::cout << "Most expensive: ";
    // printProduct(expensive);
    std::cout << std::endl;

    return 0;
}
