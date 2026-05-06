/**
 * Day 02: Data Types & Type Casting
 * Explore C++ primitive types and safe type conversions
 */

#include <iostream>
#include <limits>
#include <iomanip>

int main() {
    std::cout << "=== Day 02: Data Types & Type Casting ===\n\n";

    // ============================================
    // TODO 1: Print the size of each primitive type
    // Use sizeof() operator for: char, short, int, long, 
    // long long, float, double, bool
    // Example: std::cout << "int: " << sizeof(int) << " bytes\n";
    // ============================================
    
    std::cout << "--- Type Sizes ---\n";
    std::cout << "int: " << sizeof(int) << " bytes\n";
    std::cout << "char: " << sizeof(char) << " bytes\n"; 
    std::cout << "short: " << sizeof(short) << " bytes\n"; 
    std::cout << "long: " << sizeof(long) << " bytes\n"; 
    std::cout << "long long: " << sizeof(long long) << " bytes\n"; 
    std::cout << "float: " << sizeof(double) << " bytes\n";
    std::cout << "bool: " << sizeof(bool) << " bytes\n";  

    std::cout << "\n";

    // ============================================
    // TODO 2: Demonstrate integer overflow
    // 1. Declare an unsigned char variable set to 255
    // 2. Add 1 to it and print the result
    // 3. Explain what happens (in a comment)
    // ============================================
    
    std::cout << "--- Integer Overflow Demo ---\n";
    // YOUR CODE HERE
    unsigned char value = 255;

    std::cout << "Char before adding 1: " << static_cast<int>(value);

    value++; // increment

    std::cout << " | Char after adding 1: " << static_cast<int>(value) << "\n";

    //If i add 1 to 255 it overflows the max 255 cap that char has, so it turns out to be 0 because it fails
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Type casting - double to int
    // 1. Declare a double with value 3.14159
    // 2. Convert it to int using static_cast<int>()
    // 3. Print both values to see the truncation
    // ============================================
    
    std::cout << "--- Type Casting ---\n";
    // YOUR CODE HERE
    double pi = 3.14159;

    std::cout << static_cast<int>(pi) << pi;
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Float vs Double precision
    // 1. Declare float f = 1.123456789012345f;
    // 2. Declare double d = 1.123456789012345;
    // 3. Use std::setprecision(15) from <iomanip>
    // 4. Print both and observe precision difference
    // ============================================
    
    std::cout << "--- Float vs Double Precision ---\n";
    // YOUR CODE HERE
    float f = 1.123456789012345f;
    double d = 1.123456789012345;

    std::setprecision(15);
    std::cout << f << " " << d;

    std::cout << "\n";

    // ============================================
    // TODO 5: Use auto keyword
    // Let the compiler infer types:
    // auto x = 42;       // What type?
    // auto y = 3.14;     // What type?
    // auto z = 'A';      // What type?
    // Print each variable and think about its type
    // ============================================
    
    std::cout << "--- Auto Type Inference ---\n";
    // YOUR CODE HERE
    auto x = 42;
    auto y = 3.14;
    auto z = 'A';

    std::cout << typeid(x).name();
    std::cout << typeid(y).name();
    std::cout << typeid(z).name();
    
    std::cout << "\n";
    std::cout << "Day 02 Complete! 🎉\n";

    _sleep(10000);
    
    return 0;
}
