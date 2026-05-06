/**
 * Day 85: Type Traits & SFINAE Introduction
 * 
 * This program demonstrates:
 * - Using standard type traits from <type_traits>
 * - SFINAE for function overloading
 * - if constexpr for compile-time branching
 * - Custom type traits implementation
 */

#include <iostream>
#include <type_traits>
#include <string>
#include <vector>
#include <list>
#include <array>
#include <map>
#include "TypeTraitsUtils.hpp"

// ============================================================================
// Task 1: Using Standard Type Traits
// ============================================================================

namespace Task1 {
    /**
     * TODO: Query and display type traits for various types
     * 
     * Use std::is_integral_v, std::is_floating_point_v, etc.
     */
    
    template <typename T>
    void print_type_info(const char* name) {
        std::cout << name << ":\n";
        std::cout << "  is_integral:       " << std::boolalpha << std::is_integral_v<T> << "\n";
        std::cout << "  is_floating_point: " << std::is_floating_point_v<T> << "\n";
        std::cout << "  is_arithmetic:     " << std::is_arithmetic_v<T> << "\n";
        std::cout << "  is_class:          " << std::is_class_v<T> << "\n";
        std::cout << "  is_pointer:        " << std::is_pointer_v<T> << "\n";
        std::cout << "  is_reference:      " << std::is_reference_v<T> << "\n";
        std::cout << "  is_const:          " << std::is_const_v<T> << "\n";
        std::cout << "  is_trivial:        " << std::is_trivial_v<T> << "\n";
        std::cout << "  is_polymorphic:    " << std::is_polymorphic_v<T> << "\n";
        std::cout << "\n";
    }

    // Polymorphic class for testing
    class Base {
    public:
        virtual ~Base() = default;
    };
    
    class Derived : public Base {};

    void run() {
        std::cout << "\n=== Task 1: Standard Type Traits ===\n\n";
        
        print_type_info<int>("int");
        print_type_info<double>("double");
        print_type_info<std::string>("std::string");
        print_type_info<int*>("int*");
        print_type_info<const int>("const int");
        print_type_info<int&>("int&");
        print_type_info<Base>("Base (polymorphic)");
        
        // Type relationships
        std::cout << "Type relationships:\n";
        std::cout << "  is_same<int, int32_t>:     " << std::is_same_v<int, int32_t> << "\n";
        std::cout << "  is_same<int, long>:        " << std::is_same_v<int, long> << "\n";
        std::cout << "  is_base_of<Base, Derived>: " << std::is_base_of_v<Base, Derived> << "\n";
        std::cout << "  is_convertible<int, double>: " << std::is_convertible_v<int, double> << "\n";
    }
}

// ============================================================================
// Task 2: SFINAE with enable_if
// ============================================================================

namespace Task2 {
    /**
     * TODO: Implement overloaded functions using enable_if
     * 
     * Create different print functions for:
     * - Integral types
     * - Floating point types  
     * - Other types
     */
    
    // Version for integral types
    template <typename T>
    std::enable_if_t<std::is_integral_v<T>, void>
    print_value(T val) {
        std::cout << "  Integer: " << val << " (sizeof=" << sizeof(T) << ")\n";
    }
    
    // Version for floating point types
    template <typename T>
    std::enable_if_t<std::is_floating_point_v<T>, void>
    print_value(T val) {
        std::cout << "  Floating point: " << std::fixed << val << "\n";
    }
    
    // Version for string types
    template <typename T>
    std::enable_if_t<is_string_v<std::decay_t<T>>, void>
    print_value(const T& val) {
        std::cout << "  String: \"" << val << "\"\n";
    }
    
    // TODO: Add more overloads using enable_if
    // Example: version for containers using has_size_v
    
    // Alternative: Using enable_if as default template parameter
    template <typename T,
              typename = std::enable_if_t<std::is_pointer_v<T>>>
    void print_pointer(T ptr) {
        if (ptr) {
            std::cout << "  Pointer to: " << *ptr << "\n";
        } else {
            std::cout << "  Null pointer\n";
        }
    }

    void run() {
        std::cout << "\n=== Task 2: SFINAE with enable_if ===\n";
        
        std::cout << "\nprint_value overloads:\n";
        print_value(42);
        print_value(3.14159);
        print_value("hello");
        print_value(std::string("world"));
        
        std::cout << "\nprint_pointer:\n";
        int x = 100;
        print_pointer(&x);
        
        int* null_ptr = nullptr;
        print_pointer(null_ptr);
    }
}

// ============================================================================
// Task 3: if constexpr
// ============================================================================

namespace Task3 {
    /**
     * TODO: Use if constexpr for compile-time branching
     * 
     * This is often cleaner than SFINAE for simple cases.
     */
    
    template <typename T>
    auto process(T val) {
        // TODO: Implement different behavior based on type
        
        if constexpr (std::is_integral_v<T>) {
            // For integers: return doubled value
            std::cout << "  Processing integer: " << val << " -> ";
            auto result = val * 2;
            std::cout << result << "\n";
            return result;
        } 
        else if constexpr (std::is_floating_point_v<T>) {
            // For floats: return squared value
            std::cout << "  Processing float: " << val << " -> ";
            auto result = val * val;
            std::cout << result << "\n";
            return result;
        }
        else if constexpr (is_container_v<T>) {
            // For containers: return size
            std::cout << "  Processing container: size = " << val.size() << "\n";
            return val.size();
        }
        else {
            // For other types: just return as-is
            std::cout << "  Processing other type: passed through\n";
            return val;
        }
    }
    
    // More complex example: serialization
    template <typename T>
    std::string serialize(const T& val) {
        if constexpr (std::is_arithmetic_v<T>) {
            return "Number: " + std::to_string(val);
        }
        else if constexpr (is_string_v<std::decay_t<T>>) {
            return "String: \"" + std::string(val) + "\"";
        }
        else if constexpr (is_container_v<T>) {
            std::string result = "Container[" + std::to_string(val.size()) + "]: {";
            bool first = true;
            for (const auto& item : val) {
                if (!first) result += ", ";
                result += serialize(item);
                first = false;
            }
            result += "}";
            return result;
        }
        else {
            return "Unknown type";
        }
    }

    void run() {
        std::cout << "\n=== Task 3: if constexpr ===\n";
        
        std::cout << "\nprocess() function:\n";
        process(42);
        process(3.14);
        process(std::vector<int>{1, 2, 3});
        
        std::cout << "\nserialize() function:\n";
        std::cout << "  " << serialize(42) << "\n";
        std::cout << "  " << serialize(3.14159) << "\n";
        std::cout << "  " << serialize("hello") << "\n";
        std::cout << "  " << serialize(std::vector<int>{1, 2, 3}) << "\n";
    }
}

// ============================================================================
// Task 4: Custom Type Traits
// ============================================================================

namespace Task4 {
    /**
     * TODO: Test the custom type traits from the header file
     */
    
    // Class without size()
    struct NoSize {
        int data[10];
    };
    
    // Class with size()
    struct WithSize {
        size_t size() const { return 42; }
    };

    void run() {
        std::cout << "\n=== Task 4: Custom Type Traits ===\n";
        
        // Test has_size
        std::cout << "\nhas_size trait:\n";
        std::cout << "  std::vector<int>: " << has_size_v<std::vector<int>> << "\n";
        std::cout << "  std::string:      " << has_size_v<std::string> << "\n";
        std::cout << "  int:              " << has_size_v<int> << "\n";
        std::cout << "  NoSize:           " << has_size_v<NoSize> << "\n";
        std::cout << "  WithSize:         " << has_size_v<WithSize> << "\n";
        
        // Test has_push_back
        std::cout << "\nhas_push_back trait:\n";
        std::cout << "  std::vector<int>: " << has_push_back_v<std::vector<int>> << "\n";
        std::cout << "  std::list<int>:   " << has_push_back_v<std::list<int>> << "\n";
        std::cout << "  std::array<int,5>:" << has_push_back_v<std::array<int, 5>> << "\n";
        std::cout << "  std::string:      " << has_push_back_v<std::string> << "\n";
        
        // Test is_container
        std::cout << "\nis_container trait:\n";
        std::cout << "  std::vector<int>: " << is_container_v<std::vector<int>> << "\n";
        std::cout << "  std::map<int,int>:" << is_container_v<std::map<int, int>> << "\n";
        std::cout << "  std::string:      " << is_container_v<std::string> << "\n";
        std::cout << "  int:              " << is_container_v<int> << "\n";
        
        // Test is_one_of
        std::cout << "\nis_one_of trait:\n";
        std::cout << "  int in {int, long, short}: " << is_one_of_v<int, int, long, short> << "\n";
        std::cout << "  float in {int, long, short}: " << is_one_of_v<float, int, long, short> << "\n";
    }
}

// ============================================================================
// Task 5: Type Transformations
// ============================================================================

namespace Task5 {
    /**
     * TODO: Use type transformations to work with types
     */
    
    template <typename T>
    void print_transformations() {
        using namespace std;
        
        cout << "Type transformations for: " << typeid(T).name() << "\n";
        cout << "  remove_const:     " << typeid(remove_const_t<T>).name() << "\n";
        cout << "  remove_reference: " << typeid(remove_reference_t<T>).name() << "\n";
        cout << "  remove_pointer:   " << typeid(remove_pointer_t<T>).name() << "\n";
        cout << "  add_pointer:      " << typeid(add_pointer_t<T>).name() << "\n";
        cout << "  decay:            " << typeid(decay_t<T>).name() << "\n";
        cout << "\n";
    }
    
    // Practical use: function that works with any reference type
    template <typename T>
    void universal_func(T&& val) {
        // T might be int, int&, const int&, etc.
        // Use decay to get the "real" type
        using DecayedType = std::decay_t<T>;
        
        std::cout << "  Received: " << val << "\n";
        std::cout << "  Is lvalue ref: " << std::is_lvalue_reference_v<T> << "\n";
        std::cout << "  Is rvalue ref: " << std::is_rvalue_reference_v<T&&> << "\n";
        std::cout << "  Decayed type is integral: " << std::is_integral_v<DecayedType> << "\n";
    }

    void run() {
        std::cout << "\n=== Task 5: Type Transformations ===\n";
        
        std::cout << "\nType transformation examples:\n";
        print_transformations<const int>();
        print_transformations<int&>();
        print_transformations<int*>();
        print_transformations<int[10]>();
        
        std::cout << "universal_func with lvalue:\n";
        int x = 42;
        universal_func(x);
        
        std::cout << "\nuniversal_func with rvalue:\n";
        universal_func(100);
        
        std::cout << "\nuniversal_func with const ref:\n";
        const int& ref = x;
        universal_func(ref);
    }
}

// ============================================================================
// Bonus: Implementing is_same from Scratch
// ============================================================================

namespace Bonus {
    // Custom is_same implementation
    template <typename T, typename U>
    struct my_is_same : std::false_type {};
    
    template <typename T>
    struct my_is_same<T, T> : std::true_type {};
    
    template <typename T, typename U>
    inline constexpr bool my_is_same_v = my_is_same<T, U>::value;
    
    // Custom enable_if implementation
    template <bool B, typename T = void>
    struct my_enable_if {};
    
    template <typename T>
    struct my_enable_if<true, T> {
        using type = T;
    };
    
    template <bool B, typename T = void>
    using my_enable_if_t = typename my_enable_if<B, T>::type;

    void run() {
        std::cout << "\n=== Bonus: Custom Type Traits ===\n";
        
        std::cout << "\nCustom is_same:\n";
        std::cout << "  my_is_same<int, int>:   " << my_is_same_v<int, int> << "\n";
        std::cout << "  my_is_same<int, long>:  " << my_is_same_v<int, long> << "\n";
        std::cout << "  my_is_same<int, const int>: " << my_is_same_v<int, const int> << "\n";
        
        // Test custom enable_if compiles
        // my_enable_if_t<true, int> x = 42;  // OK
        // my_enable_if_t<false, int> y = 42; // ERROR - no type member
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 85: Type Traits & SFINAE                  \n";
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
