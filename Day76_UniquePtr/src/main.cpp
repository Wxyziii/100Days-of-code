/**
 * Day 76: Smart Pointers - std::unique_ptr
 * 
 * Learn automatic memory management with unique_ptr.
 * Exclusive ownership ensures exactly one owner manages the resource.
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <fstream>

// ============================================================
// Helper Classes for Demonstration
// ============================================================

class Resource {
private:
    std::string name;
    
public:
    Resource(const std::string& n = "Unnamed") : name(n) {
        std::cout << "  [Resource '" << name << "' CREATED]" << std::endl;
    }
    
    ~Resource() {
        std::cout << "  [Resource '" << name << "' DESTROYED]" << std::endl;
    }
    
    void use() const {
        std::cout << "  Using resource: " << name << std::endl;
    }
    
    std::string getName() const { return name; }
};

// ============================================================
// TASK 1: Basic unique_ptr Usage
// ============================================================

void task1_basic_usage() {
    std::cout << "=== Task 1: Basic unique_ptr Usage ===" << std::endl;
    
    // --- Part A: Creating unique_ptr ---
    std::cout << "\nPart A: Creation" << std::endl;
    
    // Using make_unique (preferred)
    std::unique_ptr<int> p1 = std::make_unique<int>(42);
    std::cout << "p1 value: " << *p1 << std::endl;
    
    // TODO: Create a unique_ptr to a double with value 3.14159
    // std::unique_ptr<double> p2 = ...
    
    // TODO: Create a unique_ptr to a Resource with name "ResourceA"
    // std::unique_ptr<Resource> res = ...
    
    // --- Part B: Accessing the Managed Object ---
    std::cout << "\nPart B: Accessing" << std::endl;
    
    std::unique_ptr<Resource> r = std::make_unique<Resource>("Demo");
    
    // Dereference with *
    (*r).use();
    
    // Arrow operator ->
    r->use();
    
    // Get raw pointer (for C APIs or functions expecting raw pointers)
    Resource* rawPtr = r.get();
    std::cout << "Raw pointer name: " << rawPtr->getName() << std::endl;
    
    // --- Part C: Checking Validity ---
    std::cout << "\nPart C: Validity checks" << std::endl;
    
    std::unique_ptr<int> valid = std::make_unique<int>(100);
    std::unique_ptr<int> invalid;  // Default constructed = null
    
    // TODO: Use if statement to check if valid is not null
    // if (valid) { ... }
    
    // TODO: Check if invalid is null
    // if (!invalid) { ... }
    
    // --- Part D: reset() and release() ---
    std::cout << "\nPart D: reset() and release()" << std::endl;
    
    std::unique_ptr<Resource> res1 = std::make_unique<Resource>("ToBeReset");
    
    // reset() - deletes current and optionally takes new
    std::cout << "Calling reset()..." << std::endl;
    res1.reset();  // Deletes "ToBeReset"
    std::cout << "res1 is now " << (res1 ? "valid" : "null") << std::endl;
    
    // TODO: Create a new unique_ptr, then reset it with a different object
    // std::unique_ptr<Resource> res2 = std::make_unique<Resource>("First");
    // res2.reset(new Resource("Second"));  // First is deleted, now manages Second
    
    // release() - returns raw pointer and releases ownership
    std::unique_ptr<Resource> res3 = std::make_unique<Resource>("ToBeReleased");
    std::cout << "Calling release()..." << std::endl;
    Resource* raw = res3.release();  // unique_ptr no longer manages
    std::cout << "res3 is now " << (res3 ? "valid" : "null") << std::endl;
    std::cout << "raw still valid: " << raw->getName() << std::endl;
    delete raw;  // We're responsible now!
    
    std::cout << "\nEnd of task1 scope - automatic cleanup" << std::endl;
}

// ============================================================
// TASK 2: Ownership Transfer
// ============================================================

// TODO: Implement this function that takes ownership
void takeOwnership(std::unique_ptr<Resource> res) {
    std::cout << "  takeOwnership() received: " << res->getName() << std::endl;
    // res will be destroyed when function returns
}

// TODO: Implement this function that just uses (doesn't take ownership)
void justUse(Resource* res) {
    // TODO: Use the resource
    std::cout << "  justUse() working with: " << res->getName() << std::endl;
}

// TODO: Implement a factory function that creates and returns a unique_ptr
std::unique_ptr<Resource> createResource(const std::string& name) {
    // TODO: Create and return a unique_ptr<Resource>
    return std::make_unique<Resource>(name);
}

void task2_ownership_transfer() {
    std::cout << "\n=== Task 2: Ownership Transfer ===" << std::endl;
    
    // --- Part A: Move Between Variables ---
    std::cout << "\nPart A: Moving between variables" << std::endl;
    
    std::unique_ptr<Resource> owner1 = std::make_unique<Resource>("Movable");
    std::cout << "owner1 is " << (owner1 ? "valid" : "null") << std::endl;
    
    // Move ownership to owner2
    std::unique_ptr<Resource> owner2 = std::move(owner1);
    std::cout << "After move:" << std::endl;
    std::cout << "  owner1 is " << (owner1 ? "valid" : "null") << std::endl;
    std::cout << "  owner2 is " << (owner2 ? "valid" : "null") << std::endl;
    
    // --- Part B: Passing to Functions ---
    std::cout << "\nPart B: Passing to functions" << std::endl;
    
    std::unique_ptr<Resource> res = std::make_unique<Resource>("ForFunction");
    
    // Borrow - pass raw pointer
    justUse(res.get());
    std::cout << "After justUse: res is " << (res ? "valid" : "null") << std::endl;
    
    // Transfer - pass by move
    takeOwnership(std::move(res));
    std::cout << "After takeOwnership: res is " << (res ? "valid" : "null") << std::endl;
    
    // --- Part C: Returning from Functions ---
    std::cout << "\nPart C: Returning from functions" << std::endl;
    
    std::unique_ptr<Resource> created = createResource("FactoryMade");
    std::cout << "Received from factory: " << created->getName() << std::endl;
    
    // --- Part D: Swapping ---
    std::cout << "\nPart D: Swapping unique_ptrs" << std::endl;
    
    std::unique_ptr<Resource> a = std::make_unique<Resource>("A");
    std::unique_ptr<Resource> b = std::make_unique<Resource>("B");
    
    std::cout << "Before swap: a=" << a->getName() << ", b=" << b->getName() << std::endl;
    
    // TODO: Swap a and b
    // std::swap(a, b);
    // or: a.swap(b);
    
    // std::cout << "After swap: a=" << a->getName() << ", b=" << b->getName() << std::endl;
    
    std::cout << "\nEnd of task2 - all resources cleaned up" << std::endl;
}

// ============================================================
// TASK 3: unique_ptr with Classes and Exception Safety
// ============================================================

void mightThrow(bool shouldThrow) {
    if (shouldThrow) {
        throw std::runtime_error("Something went wrong!");
    }
}

void demonstrateExceptionSafety(bool throwException) {
    std::cout << "Creating resource before risky operation..." << std::endl;
    std::unique_ptr<Resource> res = std::make_unique<Resource>("ExceptionTest");
    
    try {
        res->use();
        mightThrow(throwException);
        res->use();  // Only reached if no exception
    } catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    
    std::cout << "Leaving function - resource will be cleaned up" << std::endl;
}

void task3_classes_and_exceptions() {
    std::cout << "\n=== Task 3: Classes and Exception Safety ===" << std::endl;
    
    // --- Part A: Automatic Cleanup ---
    std::cout << "\nPart A: Automatic cleanup in scope" << std::endl;
    {
        std::cout << "Entering inner scope..." << std::endl;
        std::unique_ptr<Resource> scoped = std::make_unique<Resource>("Scoped");
        scoped->use();
        std::cout << "Leaving inner scope..." << std::endl;
    }  // Resource destroyed here
    std::cout << "Back in outer scope" << std::endl;
    
    // --- Part B: Exception Safety ---
    std::cout << "\nPart B: Exception safety (no throw)" << std::endl;
    demonstrateExceptionSafety(false);
    
    std::cout << "\nPart B: Exception safety (with throw)" << std::endl;
    demonstrateExceptionSafety(true);
    
    // --- Part C: Container of unique_ptrs ---
    std::cout << "\nPart C: Container of unique_ptrs" << std::endl;
    
    std::vector<std::unique_ptr<Resource>> resources;
    
    // TODO: Add resources to the vector
    resources.push_back(std::make_unique<Resource>("Vec1"));
    resources.push_back(std::make_unique<Resource>("Vec2"));
    resources.emplace_back(new Resource("Vec3"));  // Also works
    
    std::cout << "Resources in vector:" << std::endl;
    for (const auto& r : resources) {
        r->use();
    }
    
    std::cout << "Clearing vector..." << std::endl;
    resources.clear();  // All resources destroyed
    std::cout << "Vector cleared" << std::endl;
}

// ============================================================
// TASK 4: Factory Pattern with unique_ptr
// ============================================================

// Base class
class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() const = 0;
    virtual std::string getType() const = 0;
};

// TODO: Implement derived classes
class Dog : public Animal {
public:
    void speak() const override {
        std::cout << "Woof!" << std::endl;
    }
    std::string getType() const override {
        return "Dog";
    }
};

class Cat : public Animal {
public:
    void speak() const override {
        std::cout << "Meow!" << std::endl;
    }
    std::string getType() const override {
        return "Cat";
    }
};

// TODO: Add more animals: Bird, Fish, etc.

// TODO: Implement the factory function
std::unique_ptr<Animal> createAnimal(const std::string& type) {
    if (type == "dog") {
        return std::make_unique<Dog>();
    } else if (type == "cat") {
        return std::make_unique<Cat>();
    }
    // TODO: Add more cases
    
    return nullptr;  // Unknown type
}

void task4_factory_pattern() {
    std::cout << "\n=== Task 4: Factory Pattern ===" << std::endl;
    
    // Create animals using factory
    std::vector<std::unique_ptr<Animal>> zoo;
    
    zoo.push_back(createAnimal("dog"));
    zoo.push_back(createAnimal("cat"));
    zoo.push_back(createAnimal("dog"));
    // TODO: Add more animals
    
    // Polymorphic behavior
    std::cout << "Animals in the zoo:" << std::endl;
    for (const auto& animal : zoo) {
        if (animal) {
            std::cout << "  " << animal->getType() << ": ";
            animal->speak();
        }
    }
    
    // All animals automatically cleaned up when zoo goes out of scope
}

// ============================================================
// BONUS: Custom Deleters
// ============================================================

void bonus_custom_deleters() {
    std::cout << "\n=== Bonus: Custom Deleters ===" << std::endl;
    
    // Custom deleter using lambda
    auto customDeleter = [](Resource* r) {
        std::cout << "Custom deleter called for " << r->getName() << std::endl;
        delete r;
    };
    
    std::unique_ptr<Resource, decltype(customDeleter)> res(
        new Resource("CustomDeleted"),
        customDeleter
    );
    
    res->use();
    
    // --- File Handle Example ---
    std::cout << "\nFile handle with custom deleter:" << std::endl;
    
    auto fileDeleter = [](std::ofstream* f) {
        if (f) {
            std::cout << "Closing file..." << std::endl;
            f->close();
            delete f;
        }
    };
    
    {
        std::unique_ptr<std::ofstream, decltype(fileDeleter)> file(
            new std::ofstream("test_output.txt"),
            fileDeleter
        );
        
        if (*file) {
            *file << "Hello from unique_ptr with custom deleter!" << std::endl;
            std::cout << "Wrote to file" << std::endl;
        }
    }  // File automatically closed
    
    // Clean up test file
    std::remove("test_output.txt");
}

// ============================================================
// DEMONSTRATION: Arrays with unique_ptr
// ============================================================

void demo_arrays() {
    std::cout << "\n=== Demo: Arrays with unique_ptr ===" << std::endl;
    
    // For arrays, use unique_ptr<T[]>
    std::unique_ptr<int[]> arr = std::make_unique<int[]>(5);
    
    // Initialize
    for (int i = 0; i < 5; ++i) {
        arr[i] = i * 10;
    }
    
    // Access
    std::cout << "Array contents: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
    
    // Note: prefer std::vector for most cases
    std::cout << "Tip: Use std::vector instead of unique_ptr<T[]> when possible!" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 76: Smart Pointers - unique_ptr       ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_basic_usage();
    task2_ownership_transfer();
    task3_classes_and_exceptions();
    task4_factory_pattern();
    
    bonus_custom_deleters();
    demo_arrays();
    
    std::cout << "\n=== Program End - All resources cleaned up ===" << std::endl;
    return 0;
}
