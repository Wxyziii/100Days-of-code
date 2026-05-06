/**
 * Day 84: Rule of Three/Five/Zero
 * 
 * This program demonstrates proper implementation of special member functions:
 * - Rule of Three (destructor, copy ctor, copy assignment)
 * - Rule of Five (+ move ctor, move assignment)
 * - Rule of Zero (use RAII types, no custom special members)
 */

#include <iostream>
#include <vector>
#include <utility>
#include <memory>
#include <string>
#include "DynamicArray.hpp"

// ============================================================================
// Task 1: Rule of Three Demonstration
// ============================================================================

namespace Task1 {
    /**
     * Class WITHOUT proper copy operations (BROKEN)
     */
    class BrokenArray {
    public:
        BrokenArray(size_t size) : data_(new int[size]), size_(size) {
            for (size_t i = 0; i < size_; ++i) data_[i] = static_cast<int>(i);
        }
        ~BrokenArray() { delete[] data_; }
        
        // No copy operations defined - uses compiler-generated shallow copy!
        
        void print() const {
            std::cout << "    [";
            for (size_t i = 0; i < size_; ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << data_[i];
            }
            std::cout << "]\n";
        }

    private:
        int* data_;
        size_t size_;
    };

    void run() {
        std::cout << "\n=== Task 1: Rule of Three ===\n";
        
        std::cout << "\nDemonstrating the PROBLEM (commented out to avoid crash):\n";
        std::cout << "  BrokenArray without Rule of Three causes double-delete!\n";
        
        // UNCOMMENT TO SEE THE CRASH:
        // {
        //     BrokenArray a(5);
        //     BrokenArray b = a;  // Shallow copy - both point to same memory
        //     // When both destructors run -> CRASH (double delete)
        // }
        
        std::cout << "\nDemonstrating CORRECT implementation:\n";
        {
            std::cout << "Creating original:\n";
            DynamicArray original = {1, 2, 3, 4, 5};
            std::cout << "  original: " << original << "\n";
            
            std::cout << "\nCopy construction:\n";
            DynamicArray copy(original);  // Copy constructor
            std::cout << "  copy: " << copy << "\n";
            
            std::cout << "\nCopy assignment:\n";
            DynamicArray assigned(10);  // Different initial capacity
            assigned = original;  // Copy assignment
            std::cout << "  assigned: " << assigned << "\n";
            
            std::cout << "\nModifying original doesn't affect copies:\n";
            original.push_back(100);
            std::cout << "  original: " << original << "\n";
            std::cout << "  copy: " << copy << "\n";
            std::cout << "  assigned: " << assigned << "\n";
        }
        std::cout << "All arrays properly destroyed!\n";
    }
}

// ============================================================================
// Task 2: Rule of Five (Move Semantics)
// ============================================================================

namespace Task2 {
    /**
     * TODO: Demonstrate move operations
     * 
     * 1. Create an array
     * 2. Move construct another array from it
     * 3. Show that original is now empty
     * 4. Move assign to another array
     */
    
    DynamicArray create_array() {
        DynamicArray temp = {10, 20, 30, 40, 50};
        return temp;  // Return value optimization or move
    }

    void run() {
        std::cout << "\n=== Task 2: Rule of Five (Move Semantics) ===\n";
        
        std::cout << "\nMove construction:\n";
        DynamicArray original = {1, 2, 3};
        std::cout << "  Before move - original: " << original << "\n";
        
        DynamicArray moved(std::move(original));  // Move constructor
        std::cout << "  After move - moved: " << moved << "\n";
        std::cout << "  After move - original: " << original << " (should be empty)\n";
        
        std::cout << "\nMove assignment:\n";
        DynamicArray target = {100, 200};
        std::cout << "  Before - target: " << target << "\n";
        
        target = std::move(moved);  // Move assignment
        std::cout << "  After - target: " << target << "\n";
        std::cout << "  After - moved: " << moved << " (should be empty)\n";
        
        std::cout << "\nReturn value (may use move or RVO):\n";
        DynamicArray result = create_array();
        std::cout << "  result: " << result << "\n";
        
        std::cout << "\nMove with std::vector (why noexcept matters):\n";
        std::vector<DynamicArray> vec;
        vec.reserve(3);
        
        std::cout << "Adding elements to vector:\n";
        vec.push_back(DynamicArray{1, 2});
        vec.push_back(DynamicArray{3, 4});
        vec.push_back(DynamicArray{5, 6});
        
        std::cout << "\nVector contents:\n";
        for (size_t i = 0; i < vec.size(); ++i) {
            std::cout << "  vec[" << i << "]: " << vec[i] << "\n";
        }
    }
}

// ============================================================================
// Task 3: Copy-and-Swap Idiom
// ============================================================================

namespace Task3 {
    /**
     * Demonstrates why copy-and-swap is elegant:
     * 1. Exception safe
     * 2. Handles self-assignment
     * 3. One assignment operator handles both copy and move
     */
    
    class SwapDemo {
    public:
        SwapDemo(std::string name, int value) 
            : name_(name), data_(new int(value)) {
            std::cout << "    Constructed " << name_ << " with " << *data_ << "\n";
        }
        
        ~SwapDemo() {
            std::cout << "    Destroyed " << name_;
            if (data_) {
                std::cout << " (had " << *data_ << ")";
                delete data_;
            }
            std::cout << "\n";
        }
        
        SwapDemo(const SwapDemo& other) 
            : name_(other.name_ + "_copy")
            , data_(new int(*other.data_)) {
            std::cout << "    Copy constructed " << name_ << "\n";
        }
        
        SwapDemo(SwapDemo&& other) noexcept
            : name_(std::move(other.name_))
            , data_(other.data_) {
            other.data_ = nullptr;
            name_ += "_moved";
            std::cout << "    Move constructed " << name_ << "\n";
        }
        
        // Single assignment operator handles both copy and move!
        SwapDemo& operator=(SwapDemo other) {  // By value
            std::cout << "    Assignment (swap with " << other.name_ << ")\n";
            swap(*this, other);
            return *this;
        }
        
        friend void swap(SwapDemo& a, SwapDemo& b) noexcept {
            using std::swap;
            swap(a.name_, b.name_);
            swap(a.data_, b.data_);
        }
        
        void print() const {
            std::cout << "  " << name_ << ": " << (data_ ? std::to_string(*data_) : "null") << "\n";
        }

    private:
        std::string name_;
        int* data_;
    };

    void run() {
        std::cout << "\n=== Task 3: Copy-and-Swap Idiom ===\n";
        
        std::cout << "\nCopy assignment (via copy-and-swap):\n";
        {
            SwapDemo a("A", 10);
            SwapDemo b("B", 20);
            a.print();
            b.print();
            
            std::cout << "  Assigning b to a:\n";
            a = b;  // Calls copy ctor (for parameter), then swap
            
            a.print();
            b.print();
        }
        
        std::cout << "\nMove assignment (via copy-and-swap):\n";
        {
            SwapDemo a("A", 100);
            SwapDemo b("B", 200);
            
            std::cout << "  Assigning std::move(b) to a:\n";
            a = std::move(b);  // Calls move ctor (for parameter), then swap
            
            a.print();
            b.print();
        }
        
        std::cout << "\nSelf-assignment (safe with copy-and-swap):\n";
        {
            SwapDemo x("X", 42);
            std::cout << "  Assigning x to itself:\n";
            x = x;  // Safe! Creates copy, swaps, destroys copy
            x.print();
        }
    }
}

// ============================================================================
// Task 4: Rule of Zero
// ============================================================================

namespace Task4 {
    /**
     * TODO: Demonstrate Rule of Zero benefits
     * 
     * Compare:
     * 1. Manual resource management (lots of code)
     * 2. Smart pointer based (minimal code, same safety)
     */
    
    // Using smart pointers - Rule of Zero
    class ModernResource {
    public:
        ModernResource(std::string name) 
            : name_(std::move(name))
            , data_(std::make_unique<std::vector<int>>()) {}
        
        // Rule of Zero: NO destructor, copy, or move operations needed!
        // unique_ptr makes this move-only automatically.
        // If we want it copyable, we could use shared_ptr or implement copy.
        
        void add(int value) { data_->push_back(value); }
        
        void print() const {
            std::cout << "  " << name_ << ": [";
            for (size_t i = 0; i < data_->size(); ++i) {
                if (i > 0) std::cout << ", ";
                std::cout << (*data_)[i];
            }
            std::cout << "]\n";
        }

    private:
        std::string name_;
        std::unique_ptr<std::vector<int>> data_;
    };

    void run() {
        std::cout << "\n=== Task 4: Rule of Zero ===\n";
        
        std::cout << "\nRule of Zero with unique_ptr (move-only):\n";
        {
            ModernResource r1("Resource1");
            r1.add(1);
            r1.add(2);
            r1.add(3);
            r1.print();
            
            // Move works (auto-generated)
            ModernResource r2 = std::move(r1);
            std::cout << "  After move:\n";
            r2.print();
            
            // Copy doesn't compile (unique_ptr is move-only)
            // ModernResource r3 = r2;  // ERROR!
        }
        
        std::cout << "\nBenefits of Rule of Zero:\n";
        std::cout << "  - Less code to write\n";
        std::cout << "  - Less code to maintain\n";
        std::cout << "  - Fewer bugs (can't forget to update copy when adding members)\n";
        std::cout << "  - Compiler optimizations (default operations are trivial)\n";
    }
}

// ============================================================================
// Task 5: Move-Only Class
// ============================================================================

namespace Task5 {
    /**
     * TODO: Demonstrate move-only semantics
     * 
     * MoveOnly class is already defined in the header.
     * Show how it can be moved but not copied.
     */
    
    MoveOnly create_resource(int value) {
        return MoveOnly(value);  // Move on return
    }

    void run() {
        std::cout << "\n=== Task 5: Move-Only Class ===\n";
        
        std::cout << "\nCreating and moving:\n";
        {
            MoveOnly a(42);
            std::cout << "  a.get() = " << a.get() << "\n";
            
            // Move works
            MoveOnly b = std::move(a);
            std::cout << "  After move: b.get() = " << b.get() << "\n";
            std::cout << "  After move: a.get() = " << a.get() << " (moved-from)\n";
            
            // Copy doesn't compile
            // MoveOnly c = b;  // ERROR: copy constructor deleted
        }
        
        std::cout << "\nReturning move-only from function:\n";
        {
            MoveOnly r = create_resource(100);
            std::cout << "  r.get() = " << r.get() << "\n";
        }
        
        std::cout << "\nMove-only in containers:\n";
        {
            std::vector<MoveOnly> vec;
            vec.push_back(MoveOnly(1));
            vec.push_back(MoveOnly(2));
            vec.push_back(create_resource(3));
            
            std::cout << "  Vector size: " << vec.size() << "\n";
            for (const auto& item : vec) {
                std::cout << "    Value: " << item.get() << "\n";
            }
        }
    }
}

// ============================================================================
// Bonus: Detecting Copy vs Move
// ============================================================================

namespace Bonus {
    class Tracker {
    public:
        Tracker() : id_(next_id_++) {
            std::cout << "    Default constructed #" << id_ << "\n";
        }
        
        Tracker(const Tracker& other) : id_(next_id_++) {
            std::cout << "    Copy constructed #" << id_ << " from #" << other.id_ << "\n";
        }
        
        Tracker(Tracker&& other) noexcept : id_(next_id_++) {
            std::cout << "    Move constructed #" << id_ << " from #" << other.id_ << "\n";
        }
        
        Tracker& operator=(const Tracker& other) {
            std::cout << "    Copy assigned #" << id_ << " from #" << other.id_ << "\n";
            return *this;
        }
        
        Tracker& operator=(Tracker&& other) noexcept {
            std::cout << "    Move assigned #" << id_ << " from #" << other.id_ << "\n";
            return *this;
        }
        
        ~Tracker() {
            std::cout << "    Destroyed #" << id_ << "\n";
        }

    private:
        int id_;
        static int next_id_;
    };
    
    int Tracker::next_id_ = 1;

    Tracker make_tracker() {
        Tracker t;
        return t;
    }

    void run() {
        std::cout << "\n=== Bonus: Tracking Copy/Move Operations ===\n";
        
        std::cout << "\nDirect construction:\n";
        Tracker t1;
        
        std::cout << "\nCopy construction:\n";
        Tracker t2 = t1;
        
        std::cout << "\nMove construction:\n";
        Tracker t3 = std::move(t1);
        
        std::cout << "\nCopy assignment:\n";
        t3 = t2;
        
        std::cout << "\nMove assignment:\n";
        t3 = std::move(t2);
        
        std::cout << "\nReturn from function (watch for RVO):\n";
        Tracker t4 = make_tracker();
        
        std::cout << "\nVector push_back:\n";
        std::vector<Tracker> vec;
        vec.reserve(2);  // Prevent reallocation
        std::cout << "  push_back with lvalue:\n";
        Tracker t5;
        vec.push_back(t5);
        std::cout << "  push_back with rvalue:\n";
        vec.push_back(Tracker());
        
        std::cout << "\nEnd of scope - destruction:\n";
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 84: Rule of Three/Five/Zero               \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    return 0;
}
