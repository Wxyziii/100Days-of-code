/**
 * Day 86: Variadic Templates
 * 
 * This program demonstrates:
 * - Variadic template functions and classes
 * - Parameter pack expansion
 * - Fold expressions (C++17)
 * - Perfect forwarding with variadic templates
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <type_traits>
#include "VariadicUtils.hpp"

// ============================================================================
// Task 1: Variadic Print Function
// ============================================================================

namespace Task1 {
    /**
     * TODO: Implement a print function that:
     * - Accepts any number of arguments of any types
     * - Prints them separated by spaces
     * - Ends with a newline
     * 
     * Try both recursive approach and fold expression approach.
     */
    
    // Recursive approach (see header for implementation)
    
    // Fold expression approach
    template <typename... Args>
    void print_fold(Args&&... args) {
        // TODO: Implement using fold expression
        // Hint: Use comma operator fold
        
        bool first = true;
        auto print_item = [&first](auto&& item) {
            if (!first) std::cout << " ";
            std::cout << item;
            first = false;
        };
        
        (print_item(std::forward<Args>(args)), ...);
        std::cout << "\n";
    }
    
    // With custom separator
    template <typename... Args>
    void print_csv(Args&&... args) {
        // TODO: Print arguments as comma-separated values
        ((std::cout << args << ","), ...);
        std::cout << "\b \n";  // Remove last comma
    }

    void run() {
        std::cout << "\n=== Task 1: Variadic Print ===\n";
        
        std::cout << "\nRecursive print:\n";
        recursive::print(1, "hello", 3.14, true, "world");
        recursive::print("Single argument");
        recursive::print();  // Empty
        
        std::cout << "\nFold expression print:\n";
        print_fold(42, "answer", 3.14159, false);
        
        std::cout << "\nWith separator:\n";
        folds::print_sep(", ", "apple", "banana", "cherry");
        folds::print_sep(" | ", 1, 2, 3, 4, 5);
    }
}

// ============================================================================
// Task 2: Arithmetic Fold Expressions
// ============================================================================

namespace Task2 {
    /**
     * TODO: Implement arithmetic operations using fold expressions
     */
    
    // Already implemented in header, demonstrate usage here
    
    // Average using fold
    template <typename... Args>
    auto average(Args... args) {
        static_assert(sizeof...(args) > 0, "Cannot compute average of zero elements");
        return folds::sum(args...) / static_cast<double>(sizeof...(args));
    }
    
    // Concatenate strings
    template <typename... Args>
    std::string concat(Args&&... args) {
        std::string result;
        ((result += args), ...);
        return result;
    }

    void run() {
        std::cout << "\n=== Task 2: Arithmetic Fold Expressions ===\n";
        
        std::cout << "\nsum(1, 2, 3, 4, 5) = " << folds::sum(1, 2, 3, 4, 5) << "\n";
        std::cout << "sum(1.5, 2.5, 3.0) = " << folds::sum(1.5, 2.5, 3.0) << "\n";
        
        std::cout << "\nproduct(1, 2, 3, 4) = " << folds::product(1, 2, 3, 4) << "\n";
        std::cout << "product(2, 2, 2) = " << folds::product(2, 2, 2) << "\n";
        
        std::cout << "\nall_true(true, true, true) = " << std::boolalpha 
                  << folds::all_true(true, true, true) << "\n";
        std::cout << "all_true(true, false, true) = " 
                  << folds::all_true(true, false, true) << "\n";
        
        std::cout << "\nany_true(false, false, true) = "
                  << folds::any_true(false, false, true) << "\n";
        
        std::cout << "\ncount_true(true, false, true, true, false) = "
                  << folds::count_true(true, false, true, true, false) << "\n";
        
        std::cout << "\naverage(10, 20, 30, 40) = " << average(10, 20, 30, 40) << "\n";
        
        std::cout << "\nmaximum(3, 1, 4, 1, 5, 9, 2, 6) = " 
                  << folds::maximum(3, 1, 4, 1, 5, 9, 2, 6) << "\n";
        std::cout << "minimum(3, 1, 4, 1, 5, 9, 2, 6) = "
                  << folds::minimum(3, 1, 4, 1, 5, 9, 2, 6) << "\n";
        
        std::cout << "\nconcat(\"Hello\", \" \", \"World\", \"!\") = "
                  << concat("Hello", " ", "World", "!") << "\n";
    }
}

// ============================================================================
// Task 3: Type-Safe Printf
// ============================================================================

namespace Task3 {
    /**
     * TODO: Test the type-safe printf implementation
     */
    
    void run() {
        std::cout << "\n=== Task 3: Type-Safe Printf ===\n";
        
        std::cout << "\nBasic formatting:\n";
        safe_printf::printf("Hello, {}!\n", "World");
        safe_printf::printf("The answer is {}.\n", 42);
        safe_printf::printf("Pi is approximately {}.\n", 3.14159);
        
        std::cout << "\nMultiple placeholders:\n";
        safe_printf::printf("Name: {}, Age: {}, Score: {}\n", "Alice", 30, 95.5);
        safe_printf::printf("{} + {} = {}\n", 2, 3, 5);
        
        std::cout << "\nUsing format() to get string:\n";
        std::string result = safe_printf::format("Coordinates: ({}, {})", 10, 20);
        std::cout << "Result: " << result << "\n";
        
        std::cout << "\nMixed types:\n";
        safe_printf::printf("Bool: {}, Char: {}, String: {}\n", true, 'A', "test");
        
        // Error handling
        std::cout << "\nError handling:\n";
        try {
            safe_printf::printf("Only one placeholder: {} but two args\n", 1, 2);
        } catch (const std::exception& e) {
            std::cout << "Caught: " << e.what() << "\n";
        }
    }
}

// ============================================================================
// Task 4: Simple Tuple
// ============================================================================

namespace Task4 {
    /**
     * TODO: Test the simple tuple implementation
     */
    
    void run() {
        std::cout << "\n=== Task 4: Simple Tuple ===\n";
        
        // Create tuple
        auto t = simple_tuple::make_tuple(42, 3.14, std::string("hello"));
        
        std::cout << "\nTuple contents:\n";
        std::cout << "  Element 0: " << simple_tuple::get<0>(t) << "\n";
        std::cout << "  Element 1: " << simple_tuple::get<1>(t) << "\n";
        std::cout << "  Element 2: " << simple_tuple::get<2>(t) << "\n";
        
        // Modify through get
        simple_tuple::get<0>(t) = 100;
        std::cout << "\nAfter modification:\n";
        std::cout << "  Element 0: " << simple_tuple::get<0>(t) << "\n";
        
        // Compare with std::tuple
        std::cout << "\nstd::tuple for comparison:\n";
        auto st = std::make_tuple(1, 2.0, "three");
        std::cout << "  Element 0: " << std::get<0>(st) << "\n";
        std::cout << "  Element 1: " << std::get<1>(st) << "\n";
        std::cout << "  Element 2: " << std::get<2>(st) << "\n";
    }
}

// ============================================================================
// Task 5: Variadic Factory
// ============================================================================

namespace Task5 {
    /**
     * TODO: Test the variadic factory functions
     */
    
    struct Person {
        std::string name;
        int age;
        
        Person(std::string n, int a) : name(std::move(n)), age(a) {
            std::cout << "  Person constructed: " << name << ", " << age << "\n";
        }
        
        ~Person() {
            std::cout << "  Person destroyed: " << name << "\n";
        }
    };
    
    struct Point3D {
        double x, y, z;
        
        Point3D(double x, double y, double z) : x(x), y(y), z(z) {
            std::cout << "  Point3D constructed: (" << x << ", " << y << ", " << z << ")\n";
        }
    };

    void run() {
        std::cout << "\n=== Task 5: Variadic Factory ===\n";
        
        std::cout << "\nUsing factory::make_unique:\n";
        {
            auto p1 = factory::make_unique<Person>("Alice", 30);
            auto p2 = factory::make_unique<Person>("Bob", 25);
            std::cout << "  p1: " << p1->name << "\n";
            std::cout << "  p2: " << p2->name << "\n";
        }
        
        std::cout << "\nUsing factory::create_value:\n";
        auto point = factory::create_value<Point3D>(1.0, 2.0, 3.0);
        std::cout << "  Point: (" << point.x << ", " << point.y << ", " << point.z << ")\n";
        
        // Demonstrate with std::vector's emplace_back (similar concept)
        std::cout << "\nstd::vector::emplace_back (similar concept):\n";
        std::vector<Person> people;
        people.reserve(2);  // Prevent reallocation
        people.emplace_back("Charlie", 35);
        people.emplace_back("Diana", 28);
    }
}

// ============================================================================
// Bonus: Pack Utilities and Advanced Patterns
// ============================================================================

namespace Bonus {
    // Apply function to each pack element
    template <typename F, typename... Args>
    void for_each_arg(F&& f, Args&&... args) {
        (f(std::forward<Args>(args)), ...);
    }
    
    // Transform and collect results
    template <typename F, typename... Args>
    auto transform_pack(F&& f, Args&&... args) {
        return std::make_tuple(f(std::forward<Args>(args))...);
    }
    
    // Count types matching a predicate
    template <template<typename> class Pred, typename... Types>
    constexpr size_t count_if() {
        return (0 + ... + (Pred<Types>::value ? 1 : 0));
    }
    
    // Check if all types satisfy predicate
    template <template<typename> class Pred, typename... Types>
    constexpr bool all_of() {
        return (Pred<Types>::value && ...);
    }

    void run() {
        std::cout << "\n=== Bonus: Advanced Pack Operations ===\n";
        
        std::cout << "\nfor_each_arg:\n";
        for_each_arg([](auto&& x) { 
            std::cout << "  Processing: " << x << "\n"; 
        }, 1, "hello", 3.14);
        
        std::cout << "\ntransform_pack (square numbers):\n";
        auto squared = transform_pack([](auto x) { return x * x; }, 1, 2, 3, 4, 5);
        std::cout << "  Results: " << std::get<0>(squared) << ", "
                  << std::get<1>(squared) << ", " << std::get<2>(squared) << ", "
                  << std::get<3>(squared) << ", " << std::get<4>(squared) << "\n";
        
        std::cout << "\nPack type analysis:\n";
        std::cout << "  count<int, double, string> = " 
                  << pack_utils::count<int, double, std::string>() << "\n";
        std::cout << "  is_empty<> = " << pack_utils::is_empty<>() << "\n";
        std::cout << "  is_empty<int> = " << pack_utils::is_empty<int>() << "\n";
        std::cout << "  contains<int, double, int, char> = " 
                  << pack_utils::contains<int, double, int, char>() << "\n";
        std::cout << "  contains<float, double, int, char> = "
                  << pack_utils::contains<float, double, int, char>() << "\n";
        
        std::cout << "\ncount_if<is_integral>:\n";
        std::cout << "  In <int, double, long, string, char>: "
                  << count_if<std::is_integral, int, double, long, std::string, char>() << "\n";
        
        std::cout << "\nall_of<is_arithmetic>:\n";
        std::cout << "  <int, double, float>: " 
                  << std::boolalpha << all_of<std::is_arithmetic, int, double, float>() << "\n";
        std::cout << "  <int, double, string>: "
                  << all_of<std::is_arithmetic, int, double, std::string>() << "\n";
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 86: Variadic Templates                    \n";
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
