/**
 * Day 24: Access Modifiers (public/private/protected)
 * 
 * Learn to use encapsulation to protect data.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Make Balance Private
// Modify this BankAccount class:
// - Make balance private
// - Add public getBalance() method
// - Keep deposit() and withdraw() public
// ============================================

class BankAccount {
    // TODO 1: Change access level and add getter
public:  // Change this section as needed
    double balance;
    
    BankAccount(double initial) : balance(initial) {}
    
    void deposit(double amount) {
        balance += amount;
    }
    
    void withdraw(double amount) {
        balance -= amount;
    }
};

// ============================================
// TODO 2: Add Validation
// Create a Temperature class that:
// - Has private member 'celsius'
// - Has public setCelsius() that rejects values below -273.15
// - Has public getCelsius() and getFahrenheit()
// ============================================

class Temperature {
    // TODO 2: Implement with validation
public:
    
    
    void display() {
        // TODO 2: Display both Celsius and Fahrenheit
        std::cout << "Temperature display not implemented" << std::endl;
    }
};

// ============================================
// TODO 3: Use Protected Members
// Create a base class 'Vehicle' with:
// - protected: int speed
// - public: constructor, getSpeed()
// 
// Create derived class 'Car' that:
// - Can access and modify the protected speed
// - Has public accelerate() method
// ============================================

class Vehicle {
    // TODO 3: Add protected speed and public interface

public:
    Vehicle() {}
    
    int getSpeed() {
        return 0;  // TODO 3: Return actual speed
    }
};

class Car : public Vehicle {
public:
    // TODO 3: Add accelerate() that uses protected speed
    
    void accelerate(int amount) {
        // TODO 3: Increase speed by amount
        std::cout << "Accelerate not implemented" << std::endl;
    }
};

// ============================================
// TODO 4: Demonstrate Access Levels
// Create a class 'AccessDemo' with:
// - private: int privateVar
// - protected: int protectedVar  
// - public: int publicVar
// - public method showAll() that prints all three
// ============================================

class AccessDemo {
    // TODO 4: Add all three access levels
    
public:
    AccessDemo() {}
    
    void showAll() {
        // TODO 4: Print all variables
        std::cout << "AccessDemo not implemented" << std::endl;
    }
};

// ============================================
// TODO 5: Refactor This Struct
// Convert this struct to a properly encapsulated class:
// - Make members private
// - Add constructor
// - Add appropriate getters/setters
// ============================================

struct PersonBefore {
    std::string name;
    int age;
    std::string email;
};

class Person {
    // TODO 5: Refactor with proper encapsulation
    
public:
    Person() {}
    
    void display() {
        // TODO 5: Print person info
        std::cout << "Person display not implemented" << std::endl;
    }
};

int main() {
    std::cout << "=== Day 24: Access Modifiers ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Private Balance
    std::cout << "--- Testing Private Balance ---" << std::endl;
    BankAccount account(1000.0);
    account.deposit(500.0);
    account.withdraw(200.0);
    // Uncomment after completing TODO 1:
    // std::cout << "Balance: $" << account.getBalance() << std::endl;
    // account.balance = -1000;  // This should cause compiler error after TODO 1!
    std::cout << std::endl;

    // Test TODO 2: Temperature Validation
    std::cout << "--- Testing Temperature Validation ---" << std::endl;
    Temperature temp;
    // Uncomment after completing TODO 2:
    // temp.setCelsius(25.0);
    // temp.display();
    // temp.setCelsius(-300.0);  // Should be rejected
    // temp.display();  // Should still show previous valid value
    std::cout << std::endl;

    // Test TODO 3: Protected Members
    std::cout << "--- Testing Protected Members ---" << std::endl;
    Car myCar;
    std::cout << "Initial speed: " << myCar.getSpeed() << std::endl;
    myCar.accelerate(30);
    std::cout << "After accelerate: " << myCar.getSpeed() << std::endl;
    // myCar.speed = 100;  // This would fail - protected not accessible outside
    std::cout << std::endl;

    // Test TODO 4: Access Levels Demo
    std::cout << "--- Testing Access Levels ---" << std::endl;
    AccessDemo demo;
    // Uncomment after completing TODO 4:
    // demo.publicVar = 10;  // OK - public
    // demo.showAll();
    // demo.privateVar = 5;  // ERROR - private
    // demo.protectedVar = 7;  // ERROR - protected
    std::cout << std::endl;

    // Test TODO 5: Refactored Person
    std::cout << "--- Testing Refactored Person ---" << std::endl;
    // Uncomment after completing TODO 5:
    // Person p("Alice", 25, "alice@email.com");
    // p.display();
    // std::cout << "Name: " << p.getName() << std::endl;
    std::cout << std::endl;

    return 0;
}
