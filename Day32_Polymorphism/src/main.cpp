/**
 * Day 32: Polymorphism & Virtual Functions
 * 
 * This program demonstrates runtime polymorphism using virtual functions,
 * the importance of virtual destructors, and the override/final keywords.
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ============================================================================
// TASK 1: Create Animal Base Class with Virtual Methods
// ============================================================================
// TODO: Create an Animal class with:
// - Protected member: std::string name
// - Constructor that takes name
// - Virtual method: void makeSound() const - prints generic sound
// - Virtual method: void move() const - prints generic movement
// - Virtual method: void displayInfo() const - shows name and type
// - Virtual destructor (IMPORTANT!)
// - A non-virtual method: std::string getName() const

class Animal {
protected:
    std::string name;
    
public:
    Animal(const std::string& n) : name(n) {
        std::cout << "Animal constructor: " << name << "\n";
    }
    
    // TODO: Add virtual destructor
    // Hint: virtual ~Animal() { std::cout << "Animal destructor: " << name << "\n"; }
    
    // TODO: Add virtual makeSound() method
    // virtual void makeSound() const { ... }
    
    // TODO: Add virtual move() method
    // virtual void move() const { ... }
    
    // TODO: Add virtual displayInfo() method
    // virtual void displayInfo() const { ... }
    
    std::string getName() const { return name; }
};

// ============================================================================
// TASK 2: Create Derived Animal Classes
// ============================================================================
// TODO: Create a Dog class that:
// - Inherits publicly from Animal
// - Has additional member: std::string breed
// - Constructor takes name and breed
// - Overrides makeSound() to print "Woof! Woof!"
// - Overrides move() to print "Dog runs on four legs"
// - Overrides displayInfo() to also show breed
// - Uses 'override' keyword for all overridden methods


// TODO: Create a Cat class that:
// - Inherits publicly from Animal
// - Has additional member: bool isIndoor
// - Constructor takes name and isIndoor flag
// - Overrides makeSound() to print "Meow!"
// - Overrides move() to print "Cat walks gracefully"
// - Overrides displayInfo() to show indoor/outdoor status
// - Uses 'override' keyword


// TODO: Create a Bird class that:
// - Inherits publicly from Animal
// - Has additional member: double wingspan
// - Constructor takes name and wingspan
// - Overrides makeSound() to print "Tweet! Tweet!"
// - Overrides move() to print "Bird flies through the air"
// - Overrides displayInfo() to show wingspan
// - Uses 'override' keyword


// ============================================================================
// TASK 3: Demonstrate Polymorphism with Base Pointers
// ============================================================================
// TODO: Create a function called introduceAnimal that:
// - Takes a const Animal& (reference to base class)
// - Calls displayInfo(), makeSound(), and move() on the animal
// - This demonstrates polymorphism - the correct derived method is called!

void introduceAnimal(/* TODO: const Animal& animal */) {
    std::cout << "--- Introducing an Animal ---\n";
    // TODO: Call animal.displayInfo()
    // TODO: Call animal.makeSound()
    // TODO: Call animal.move()
    std::cout << "----------------------------\n\n";
}

// ============================================================================
// TASK 4: Virtual Destructor Demonstration
// ============================================================================
// TODO: Create a ResourceHolder base class that:
// - Has a virtual destructor that prints "~ResourceHolder"
// - Has a virtual method: void release()

// TODO: Create a FileResource class that:
// - Inherits from ResourceHolder
// - Simulates holding a file handle
// - Destructor prints "~FileResource: closing file"
// - Overrides release() to print "Releasing file resource"

// Uncomment this class to see what happens WITHOUT virtual destructor:
/*
class BadBase {
public:
    ~BadBase() { std::cout << "~BadBase\n"; }  // NOT virtual - BAD!
};

class BadDerived : public BadBase {
    int* data;
public:
    BadDerived() : data(new int[100]) { std::cout << "BadDerived allocated\n"; }
    ~BadDerived() { 
        delete[] data; 
        std::cout << "~BadDerived freed memory\n"; 
    }
};
*/

// ============================================================================
// TASK 5: Using final Keyword
// ============================================================================
// TODO: Create a Penguin class that:
// - Inherits from Bird
// - Overrides move() to print "Penguin waddles" and marks it as 'final'
// - Cannot fly, so override move() differently than Bird

// TODO: Create a FinalDog class that:
// - Inherits from Dog and is marked as 'final' (cannot be inherited from)


// ============================================================================
// Helper: Process a collection of animals polymorphically
// ============================================================================
void processAnimals(const std::vector<Animal*>& animals) {
    std::cout << "\n=== Processing Animal Collection ===\n";
    for (const Animal* animal : animals) {
        if (animal) {
            // TODO: Call introduceAnimal with dereferenced pointer
            // introduceAnimal(*animal);
            std::cout << "[Call introduceAnimal for: " << animal->getName() << "]\n";
        }
    }
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 32: Polymorphism & Virtual Functions ===\n\n";
    
    // Test Task 1 & 2: Create animals
    std::cout << "--- Creating Animals ---\n";
    // TODO: Create objects of Dog, Cat, and Bird
    // Dog dog("Buddy", "Golden Retriever");
    // Cat cat("Whiskers", true);
    // Bird bird("Tweety", 15.5);
    std::cout << "[Create Dog, Cat, and Bird objects]\n\n";
    
    // Test Task 3: Polymorphism with references
    std::cout << "--- Polymorphism Demo ---\n";
    // TODO: Call introduceAnimal with each animal
    // introduceAnimal(dog);
    // introduceAnimal(cat);
    // introduceAnimal(bird);
    std::cout << "[Call introduceAnimal with each animal]\n\n";
    
    // Test Task 3: Polymorphism with pointers
    std::cout << "--- Polymorphism with Pointers ---\n";
    // TODO: Create a vector of Animal pointers
    // std::vector<Animal*> zoo;
    // zoo.push_back(&dog);
    // zoo.push_back(&cat);
    // zoo.push_back(&bird);
    // processAnimals(zoo);
    std::cout << "[Create vector of Animal pointers and process]\n\n";
    
    // Test Task 3: Dynamic allocation with polymorphism
    std::cout << "--- Dynamic Polymorphism ---\n";
    // TODO: Create animals with new, store in base pointer
    // Animal* animalPtr = new Dog("Rex", "German Shepherd");
    // introduceAnimal(*animalPtr);
    // delete animalPtr;  // Virtual destructor ensures proper cleanup!
    std::cout << "[Create dynamic Dog through Animal pointer]\n\n";
    
    // Test Task 4: Virtual Destructor Importance
    std::cout << "--- Virtual Destructor Demo ---\n";
    // TODO: Create ResourceHolder* pointing to FileResource
    // ResourceHolder* resource = new FileResource();
    // delete resource;  // Should call both destructors
    std::cout << "[Demonstrate virtual destructor with ResourceHolder]\n\n";
    
    // Demonstrate the problem with non-virtual destructors
    std::cout << "--- Non-Virtual Destructor Problem ---\n";
    // Uncomment to see memory leak:
    // BadBase* bad = new BadDerived();
    // delete bad;  // Only calls ~BadBase, ~BadDerived is NEVER called!
    //              // Memory leak - data is never freed!
    std::cout << "[BadDerived example shows why virtual destructors matter]\n\n";
    
    // Test Task 5: final keyword
    std::cout << "--- Final Keyword Demo ---\n";
    // TODO: Create Penguin and show its unique move() behavior
    // Penguin penguin("Pingu", 0.5);  // Small wingspan
    // introduceAnimal(penguin);
    std::cout << "[Create Penguin and demonstrate final method]\n\n";
    
    // Using smart pointers (modern C++)
    std::cout << "--- Smart Pointer Polymorphism ---\n";
    // TODO: Use unique_ptr for automatic cleanup
    // std::unique_ptr<Animal> smartDog = std::make_unique<Dog>("Smart", "Poodle");
    // introduceAnimal(*smartDog);
    std::cout << "[Use unique_ptr<Animal> for safe polymorphism]\n\n";
    
    std::cout << "=== Key Points ===\n";
    std::cout << "1. Virtual functions enable runtime polymorphism\n";
    std::cout << "2. Always use 'override' when overriding\n";
    std::cout << "3. Base classes need virtual destructors\n";
    std::cout << "4. Use 'final' to prevent further overriding\n";
    std::cout << "5. Polymorphism works via pointers/references\n";
    
    return 0;
}
