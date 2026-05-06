/**
 * Day 31: Inheritance Types (Public, Protected, Private)
 * 
 * This program demonstrates the three types of inheritance in C++
 * and how they affect access levels in derived classes.
 */

#include <iostream>
#include <string>

// ============================================================================
// BASE CLASS: Vehicle
// ============================================================================

class Vehicle {
public:
    std::string brand;
    
    Vehicle(const std::string& b = "Unknown") : brand(b), mileage(0), serialNumber(0) {
        std::cout << "Vehicle constructor called\n";
    }
    
    void displayBrand() const {
        std::cout << "Brand: " << brand << std::endl;
    }
    
protected:
    int mileage;
    
    void addMileage(int miles) {
        mileage += miles;
    }
    
private:
    int serialNumber;
    
    void setSerialNumber(int sn) {
        serialNumber = sn;
    }
};

// ============================================================================
// TASK 1: Public Inheritance - Car class
// ============================================================================
// TODO: Create a Car class that inherits PUBLICLY from Vehicle
// - Add a member variable: int numDoors
// - Create a constructor that takes brand and numDoors
// - Create a method drive(int miles) that:
//   - Calls the protected addMileage() method
//   - Prints a message about driving
// - Create a method showInfo() that displays brand, doors, and mileage
// - Demonstrate that public members remain public
// - Note: You CANNOT access serialNumber (it's private in base)


// ============================================================================
// TASK 2: Protected Inheritance - Motorcycle class
// ============================================================================
// TODO: Create a Motorcycle class that inherits PROTECTEDLY from Vehicle
// - Add a member variable: bool hasSidecar
// - Create a constructor that takes brand and hasSidecar
// - Create a method ride(int miles) that uses addMileage()
// - Create a method showInfo() that displays motorcycle info
// - Note: The brand member becomes PROTECTED in Motorcycle
//   (cannot be accessed from outside the class or its children)


// ============================================================================
// TASK 3: Private Inheritance - Bicycle class  
// ============================================================================
// TODO: Create a Bicycle class that inherits PRIVATELY from Vehicle
// - Add a member variable: int numGears
// - Create a constructor that takes brand and numGears
// - Create a method pedal(int miles) that uses addMileage()
// - Create a method showInfo() that displays bicycle info
// - Provide a public method getBrand() to expose the brand
//   (since brand becomes private with private inheritance)


// ============================================================================
// TASK 4: Multi-level Inheritance - SportsCar from Car
// ============================================================================
// TODO: Create a SportsCar class that inherits PUBLICLY from Car
// - Add a member variable: int topSpeed
// - Create a constructor that takes brand, numDoors, and topSpeed
// - Create a method race() that:
//   - Uses addMileage() - should work because Car used public inheritance
//   - Prints racing info
// - Demonstrate that access levels are preserved through the hierarchy


// ============================================================================
// TASK 5: Demonstrate Access Differences
// ============================================================================
// TODO: Create a class ExtendedMotorcycle that inherits PUBLICLY from Motorcycle
// - Try to access 'brand' from Vehicle - it should be PROTECTED now
//   (because Motorcycle used protected inheritance)
// - Add a method that demonstrates which members are accessible
// - Compare this to SportsCar's access to Vehicle members


// ============================================================================
// Helper function to demonstrate access from outside class hierarchy
// ============================================================================
void demonstrateExternalAccess() {
    std::cout << "\n=== External Access Demonstration ===\n";
    
    // TODO: Uncomment and observe what works and what doesn't:
    
    // Car car("Toyota", 4);
    // car.brand = "Honda";        // Should work - public inheritance keeps public
    // car.displayBrand();         // Should work
    // car.mileage = 100;          // Won't compile - protected
    
    // Motorcycle moto("Harley", false);
    // moto.brand = "Honda";       // Won't compile - becomes protected
    // moto.displayBrand();        // Won't compile - becomes protected
    
    // Bicycle bike("Trek", 21);
    // bike.brand = "Giant";       // Won't compile - becomes private
    // bike.displayBrand();        // Won't compile - becomes private
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 31: Inheritance Types ===\n\n";
    
    // Test Task 1: Public Inheritance
    std::cout << "--- Task 1: Public Inheritance (Car) ---\n";
    // TODO: Create a Car object and test its methods
    // Car myCar("Toyota", 4);
    // myCar.drive(100);
    // myCar.showInfo();
    // myCar.brand = "Modified Toyota";  // This should work!
    // myCar.displayBrand();
    std::cout << "[Implement Car class and uncomment test code]\n\n";
    
    // Test Task 2: Protected Inheritance
    std::cout << "--- Task 2: Protected Inheritance (Motorcycle) ---\n";
    // TODO: Create a Motorcycle object and test its methods
    // Motorcycle myMoto("Harley", true);
    // myMoto.ride(50);
    // myMoto.showInfo();
    // myMoto.brand = "Honda";  // This will NOT compile!
    std::cout << "[Implement Motorcycle class and uncomment test code]\n\n";
    
    // Test Task 3: Private Inheritance
    std::cout << "--- Task 3: Private Inheritance (Bicycle) ---\n";
    // TODO: Create a Bicycle object and test its methods
    // Bicycle myBike("Trek", 21);
    // myBike.pedal(10);
    // myBike.showInfo();
    // std::cout << "Bike brand via getter: " << myBike.getBrand() << "\n";
    std::cout << "[Implement Bicycle class and uncomment test code]\n\n";
    
    // Test Task 4: Multi-level Inheritance
    std::cout << "--- Task 4: Multi-level Inheritance (SportsCar) ---\n";
    // TODO: Create a SportsCar object and test its methods
    // SportsCar mySportsCar("Ferrari", 2, 320);
    // mySportsCar.race();
    // mySportsCar.showInfo();
    std::cout << "[Implement SportsCar class and uncomment test code]\n\n";
    
    // Test Task 5: Access Level Propagation
    std::cout << "--- Task 5: Access Level Propagation ---\n";
    // TODO: Create ExtendedMotorcycle and demonstrate access differences
    std::cout << "[Implement ExtendedMotorcycle and demonstrate access]\n\n";
    
    // Demonstrate external access
    demonstrateExternalAccess();
    
    std::cout << "\n=== Summary ===\n";
    std::cout << "Public inheritance:    base public -> derived public\n";
    std::cout << "Protected inheritance: base public -> derived protected\n";
    std::cout << "Private inheritance:   base public -> derived private\n";
    std::cout << "Private members are NEVER accessible in derived classes!\n";
    
    return 0;
}
