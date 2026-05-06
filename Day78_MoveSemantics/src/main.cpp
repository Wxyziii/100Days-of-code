/**
 * Day 78: Move Semantics & Rvalue References
 * 
 * Learn to write efficient C++ code by understanding move semantics.
 * Avoid unnecessary copies by moving resources instead.
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <cstring>
#include <chrono>

// ============================================================
// TASK 1: Understanding Lvalues and Rvalues
// ============================================================

// Overloaded functions to demonstrate which is called
void processValue(int& x) {
    std::cout << "  Called with lvalue reference: " << x << std::endl;
}

void processValue(int&& x) {
    std::cout << "  Called with rvalue reference: " << x << std::endl;
}

// For const references
void processConst(const int& x) {
    std::cout << "  Called with const lvalue ref (accepts both): " << x << std::endl;
}

int createValue() {
    return 42;  // Returns an rvalue
}

void task1_lvalues_rvalues() {
    std::cout << "=== Task 1: Lvalues and Rvalues ===" << std::endl;
    
    // --- Part A: Basic lvalue vs rvalue ---
    std::cout << "\nPart A: Basic identification" << std::endl;
    
    int x = 10;            // x is an lvalue
    int y = x + 5;         // (x + 5) is an rvalue, y is an lvalue
    
    std::cout << "x = " << x << " (lvalue)" << std::endl;
    std::cout << "y = " << y << " (lvalue, assigned from rvalue)" << std::endl;
    
    // --- Part B: Function overloading based on value category ---
    std::cout << "\nPart B: Overload resolution" << std::endl;
    
    processValue(x);           // lvalue -> calls int& version
    processValue(42);          // rvalue -> calls int&& version
    processValue(x + 1);       // rvalue (expression result)
    processValue(createValue()); // rvalue (function return)
    
    // --- Part C: std::move casts lvalue to rvalue ---
    std::cout << "\nPart C: std::move effect" << std::endl;
    
    processValue(std::move(x)); // lvalue cast to rvalue -> calls int&& version
    // Note: x is still valid, just potentially moved-from
    
    // --- Part D: Rvalue reference variables ---
    std::cout << "\nPart D: Rvalue references" << std::endl;
    
    int&& rref = 100;           // rvalue reference to temporary
    std::cout << "rref = " << rref << std::endl;
    
    rref = 200;                 // Can modify through rvalue reference
    std::cout << "rref after modification = " << rref << std::endl;
    
    // Note: rref itself is an lvalue (it has a name)!
    processValue(rref);         // Calls int& version - rref is an lvalue
    processValue(std::move(rref)); // Now calls int&& version
}

// ============================================================
// TASK 2: Implement Move Operations
// ============================================================

class Buffer {
private:
    int* data;
    size_t size;
    std::string name;
    
    static int copyCount;
    static int moveCount;
    
public:
    // Constructor
    Buffer(size_t sz = 0, const std::string& n = "unnamed") 
        : data(sz > 0 ? new int[sz] : nullptr), size(sz), name(n) {
        std::cout << "  [Buffer '" << name << "' constructed, size=" << size << "]" << std::endl;
        if (data) {
            for (size_t i = 0; i < size; ++i) data[i] = 0;
        }
    }
    
    // Destructor
    ~Buffer() {
        std::cout << "  [Buffer '" << name << "' destroyed]" << std::endl;
        delete[] data;
    }
    
    // Copy constructor
    Buffer(const Buffer& other) 
        : data(other.size > 0 ? new int[other.size] : nullptr)
        , size(other.size)
        , name(other.name + "_copy") {
        ++copyCount;
        std::cout << "  [Buffer COPY constructor: " << other.name 
                  << " -> " << name << "]" << std::endl;
        if (data) {
            std::memcpy(data, other.data, size * sizeof(int));
        }
    }
    
    // Copy assignment
    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            ++copyCount;
            std::cout << "  [Buffer COPY assignment: " << other.name 
                      << " -> " << name << "]" << std::endl;
            delete[] data;
            size = other.size;
            data = size > 0 ? new int[size] : nullptr;
            if (data) {
                std::memcpy(data, other.data, size * sizeof(int));
            }
            name = other.name + "_assigned";
        }
        return *this;
    }
    
    // TODO: Implement Move constructor
    Buffer(Buffer&& other) noexcept 
        : data(nullptr), size(0), name("") {
        ++moveCount;
        std::cout << "  [Buffer MOVE constructor: " << other.name << "]" << std::endl;
        
        // TODO: "Steal" resources from other
        // data = other.data;
        // size = other.size;
        // name = std::move(other.name);
        
        // TODO: Leave other in valid but empty state
        // other.data = nullptr;
        // other.size = 0;
    }
    
    // TODO: Implement Move assignment
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            ++moveCount;
            std::cout << "  [Buffer MOVE assignment: " << other.name << "]" << std::endl;
            
            // TODO: Clean up existing resources
            // delete[] data;
            
            // TODO: Steal resources from other
            // data = other.data;
            // size = other.size;
            // name = std::move(other.name);
            
            // TODO: Leave other in valid but empty state
            // other.data = nullptr;
            // other.size = 0;
        }
        return *this;
    }
    
    // Utility methods
    size_t getSize() const { return size; }
    std::string getName() const { return name; }
    bool isEmpty() const { return data == nullptr; }
    
    static void resetCounters() { copyCount = 0; moveCount = 0; }
    static int getCopyCount() { return copyCount; }
    static int getMoveCount() { return moveCount; }
};

int Buffer::copyCount = 0;
int Buffer::moveCount = 0;

Buffer createBuffer(size_t size, const std::string& name) {
    Buffer b(size, name);
    return b;  // Return by value - move or NRVO
}

void task2_move_operations() {
    std::cout << "\n=== Task 2: Move Operations ===" << std::endl;
    
    // --- Part A: Copy vs Move Construction ---
    std::cout << "\nPart A: Copy vs Move" << std::endl;
    Buffer::resetCounters();
    
    Buffer original(1000, "Original");
    
    std::cout << "\nCopying:" << std::endl;
    Buffer copied = original;
    
    std::cout << "\nMoving:" << std::endl;
    Buffer moved = std::move(original);
    
    std::cout << "\nResults:" << std::endl;
    std::cout << "  Copies: " << Buffer::getCopyCount() << std::endl;
    std::cout << "  Moves: " << Buffer::getMoveCount() << std::endl;
    std::cout << "  original.isEmpty(): " << original.isEmpty() << std::endl;
    std::cout << "  moved.isEmpty(): " << moved.isEmpty() << std::endl;
    
    // --- Part B: Move Assignment ---
    std::cout << "\nPart B: Move Assignment" << std::endl;
    Buffer::resetCounters();
    
    Buffer target(500, "Target");
    Buffer source(800, "Source");
    
    std::cout << "\nMove assigning source to target:" << std::endl;
    target = std::move(source);
    
    std::cout << "  Moves: " << Buffer::getMoveCount() << std::endl;
    std::cout << "  target size: " << target.getSize() << std::endl;
    std::cout << "  source.isEmpty(): " << source.isEmpty() << std::endl;
    
    // --- Part C: Return Value Optimization ---
    std::cout << "\nPart C: Returning from function" << std::endl;
    Buffer::resetCounters();
    
    Buffer fromFunc = createBuffer(100, "FromFunction");
    
    std::cout << "  After createBuffer:" << std::endl;
    std::cout << "  Copies: " << Buffer::getCopyCount() << std::endl;
    std::cout << "  Moves: " << Buffer::getMoveCount() << std::endl;
    std::cout << "  (May be 0 due to NRVO/copy elision)" << std::endl;
}

// ============================================================
// TASK 3: Using std::move
// ============================================================

void task3_using_move() {
    std::cout << "\n=== Task 3: Using std::move ===" << std::endl;
    
    // --- Part A: Moving into containers ---
    std::cout << "\nPart A: Moving into vector" << std::endl;
    
    std::vector<std::string> strings;
    
    std::string s1 = "Hello";
    std::string s2 = "World";
    
    std::cout << "Before push_back:" << std::endl;
    std::cout << "  s1 = \"" << s1 << "\"" << std::endl;
    std::cout << "  s2 = \"" << s2 << "\"" << std::endl;
    
    // Copy s1
    strings.push_back(s1);
    std::cout << "\nAfter push_back(s1) [copy]:" << std::endl;
    std::cout << "  s1 = \"" << s1 << "\" (unchanged)" << std::endl;
    
    // Move s2
    strings.push_back(std::move(s2));
    std::cout << "\nAfter push_back(std::move(s2)) [move]:" << std::endl;
    std::cout << "  s2 = \"" << s2 << "\" (empty or valid but unspecified)" << std::endl;
    
    std::cout << "\nVector contents: ";
    for (const auto& s : strings) std::cout << "\"" << s << "\" ";
    std::cout << std::endl;
    
    // --- Part B: swap using move ---
    std::cout << "\nPart B: Efficient swap" << std::endl;
    
    std::string a = "Alpha";
    std::string b = "Beta";
    
    std::cout << "Before swap: a=\"" << a << "\", b=\"" << b << "\"" << std::endl;
    
    // Manual swap using moves (std::swap does this internally)
    std::string temp = std::move(a);
    a = std::move(b);
    b = std::move(temp);
    
    std::cout << "After swap:  a=\"" << a << "\", b=\"" << b << "\"" << std::endl;
    
    // --- Part C: Moving unique_ptr ---
    std::cout << "\nPart C: Moving unique_ptr" << std::endl;
    
    // TODO: Create unique_ptr and move it
    // std::unique_ptr<int> up1 = std::make_unique<int>(42);
    // std::unique_ptr<int> up2 = std::move(up1);
    // std::cout << "up1 is " << (up1 ? "valid" : "null") << std::endl;
    // std::cout << "up2 value: " << *up2 << std::endl;
}

// ============================================================
// TASK 4: Complete Resource Management Class
// ============================================================

class DynamicArray {
private:
    double* data;
    size_t capacity;
    size_t length;
    
public:
    // Default constructor
    DynamicArray() : data(nullptr), capacity(0), length(0) {
        std::cout << "  [DynamicArray default constructed]" << std::endl;
    }
    
    // Constructor with initial capacity
    explicit DynamicArray(size_t cap) 
        : data(cap > 0 ? new double[cap] : nullptr)
        , capacity(cap)
        , length(0) {
        std::cout << "  [DynamicArray constructed, capacity=" << cap << "]" << std::endl;
    }
    
    // TODO: Implement Destructor
    ~DynamicArray() {
        std::cout << "  [DynamicArray destroyed, had " << length << " elements]" << std::endl;
        // TODO: Delete data
    }
    
    // TODO: Implement Copy Constructor
    DynamicArray(const DynamicArray& other)
        : data(nullptr), capacity(0), length(0) {
        std::cout << "  [DynamicArray COPY constructed]" << std::endl;
        // TODO: Allocate new array and copy elements
    }
    
    // TODO: Implement Copy Assignment
    DynamicArray& operator=(const DynamicArray& other) {
        std::cout << "  [DynamicArray COPY assigned]" << std::endl;
        // TODO: Handle self-assignment, deallocate, allocate, copy
        return *this;
    }
    
    // TODO: Implement Move Constructor
    DynamicArray(DynamicArray&& other) noexcept
        : data(nullptr), capacity(0), length(0) {
        std::cout << "  [DynamicArray MOVE constructed]" << std::endl;
        // TODO: Steal resources, leave other empty
    }
    
    // TODO: Implement Move Assignment
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        std::cout << "  [DynamicArray MOVE assigned]" << std::endl;
        // TODO: Handle self-assignment, deallocate, steal, leave other empty
        return *this;
    }
    
    // Utility methods
    void push_back(double value) {
        if (length >= capacity) {
            // Simple reallocation (double capacity)
            size_t newCap = capacity == 0 ? 1 : capacity * 2;
            double* newData = new double[newCap];
            for (size_t i = 0; i < length; ++i) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
            capacity = newCap;
        }
        data[length++] = value;
    }
    
    double& operator[](size_t index) { return data[index]; }
    const double& operator[](size_t index) const { return data[index]; }
    
    size_t size() const { return length; }
    size_t cap() const { return capacity; }
    bool empty() const { return length == 0; }
    
    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < length; ++i) {
            std::cout << data[i];
            if (i < length - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
};

void task4_complete_class() {
    std::cout << "\n=== Task 4: Complete Resource Management ===" << std::endl;
    
    // Create and populate
    DynamicArray arr(5);
    arr.push_back(1.1);
    arr.push_back(2.2);
    arr.push_back(3.3);
    
    std::cout << "Original array: ";
    arr.print();
    
    // Copy
    std::cout << "\nCopying:" << std::endl;
    DynamicArray copied = arr;
    std::cout << "Copied array: ";
    copied.print();
    
    // Move
    std::cout << "\nMoving:" << std::endl;
    DynamicArray moved = std::move(arr);
    std::cout << "Moved array: ";
    moved.print();
    std::cout << "Original after move, size: " << arr.size() << std::endl;
    
    // Move assignment
    std::cout << "\nMove assignment:" << std::endl;
    DynamicArray target(10);
    target.push_back(100.0);
    target = std::move(moved);
    std::cout << "Target after move assignment: ";
    target.print();
}

// ============================================================
// BONUS: Move-Only Type
// ============================================================

class UniqueResource {
private:
    int id;
    static int nextId;
    
public:
    UniqueResource() : id(++nextId) {
        std::cout << "  [UniqueResource " << id << " created]" << std::endl;
    }
    
    ~UniqueResource() {
        std::cout << "  [UniqueResource " << id << " destroyed]" << std::endl;
    }
    
    // Delete copy operations
    UniqueResource(const UniqueResource&) = delete;
    UniqueResource& operator=(const UniqueResource&) = delete;
    
    // Allow move operations
    UniqueResource(UniqueResource&& other) noexcept : id(other.id) {
        other.id = 0;  // Mark as moved-from
        std::cout << "  [UniqueResource " << id << " moved]" << std::endl;
    }
    
    UniqueResource& operator=(UniqueResource&& other) noexcept {
        if (this != &other) {
            id = other.id;
            other.id = 0;
            std::cout << "  [UniqueResource " << id << " move-assigned]" << std::endl;
        }
        return *this;
    }
    
    int getId() const { return id; }
};

int UniqueResource::nextId = 0;

void bonus_move_only() {
    std::cout << "\n=== Bonus: Move-Only Type ===" << std::endl;
    
    UniqueResource r1;
    // UniqueResource r2 = r1;  // Error: copy deleted
    
    UniqueResource r2 = std::move(r1);
    std::cout << "r1.id = " << r1.getId() << " (moved-from)" << std::endl;
    std::cout << "r2.id = " << r2.getId() << std::endl;
    
    // Can store in vector (must use move)
    std::vector<UniqueResource> resources;
    resources.push_back(UniqueResource());
    resources.push_back(std::move(r2));
    
    std::cout << "Vector size: " << resources.size() << std::endl;
}

// ============================================================
// DEMONSTRATION: Performance Comparison
// ============================================================

void demo_performance() {
    std::cout << "\n=== Demo: Move vs Copy Performance ===" << std::endl;
    
    const size_t SIZE = 100000;
    const int ITERATIONS = 100;
    
    // Create large strings
    std::string largeString(SIZE, 'x');
    
    // Time copies
    auto startCopy = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; ++i) {
        std::string copy = largeString;  // Copy
        (void)copy;
    }
    auto endCopy = std::chrono::high_resolution_clock::now();
    
    // Time moves
    std::vector<std::string> sources(ITERATIONS, largeString);
    auto startMove = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < ITERATIONS; ++i) {
        std::string moved = std::move(sources[i]);  // Move
        (void)moved;
    }
    auto endMove = std::chrono::high_resolution_clock::now();
    
    auto copyTime = std::chrono::duration_cast<std::chrono::microseconds>(endCopy - startCopy).count();
    auto moveTime = std::chrono::duration_cast<std::chrono::microseconds>(endMove - startMove).count();
    
    std::cout << "String size: " << SIZE << " bytes" << std::endl;
    std::cout << "Iterations: " << ITERATIONS << std::endl;
    std::cout << "Copy time: " << copyTime << " microseconds" << std::endl;
    std::cout << "Move time: " << moveTime << " microseconds" << std::endl;
    std::cout << "Speedup: " << (copyTime / std::max(1L, moveTime)) << "x" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 78: Move Semantics                    ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_lvalues_rvalues();
    task2_move_operations();
    task3_using_move();
    task4_complete_class();
    
    bonus_move_only();
    demo_performance();
    
    return 0;
}
