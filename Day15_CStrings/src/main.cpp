/**
 * Day 15: C-Strings & Character Arrays
 * Classic C-style string handling
 */

#include <iostream>
#include <cstring>  // For comparison with standard functions

// ============================================
// TODO 1: Implement myStrlen(const char* str)
// Returns length of string (not counting '\0')
// Do NOT use strlen()
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 2: Implement myStrcpy(char* dest, const char* src)
// Copies src string to dest
// Returns pointer to dest
// Do NOT use strcpy()
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 3: Implement myStrcat(char* dest, const char* src)
// Appends src to the end of dest
// Returns pointer to dest
// Do NOT use strcat()
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 4: Implement myStrcmp(const char* s1, const char* s2)
// Returns 0 if equal
// Returns <0 if s1 < s2
// Returns >0 if s1 > s2
// Do NOT use strcmp()
// ============================================

// YOUR CODE HERE


// ============================================
// TODO 5: Implement reverseString(char* str)
// Reverses the string in place
// "Hello" becomes "olleH"
// ============================================

// YOUR CODE HERE


int main() {
    std::cout << "=== Day 15: C-Strings ===\n\n";

    // Test Task 1
    std::cout << "--- Task 1: myStrlen() ---\n";
    const char* test = "Hello, World!";
    // YOUR CODE: Print length using myStrlen
    // Expected: 13
    
    std::cout << "\n";

    // Test Task 2
    std::cout << "--- Task 2: myStrcpy() ---\n";
    char dest[50];
    // YOUR CODE: Copy "Hello, World!" to dest and print
    
    std::cout << "\n";

    // Test Task 3
    std::cout << "--- Task 3: myStrcat() ---\n";
    char greeting[50] = "Hello, ";
    // YOUR CODE: Concatenate "World!" and print
    
    std::cout << "\n";

    // Test Task 4
    std::cout << "--- Task 4: myStrcmp() ---\n";
    // YOUR CODE: Compare "apple" vs "banana", "cat" vs "cat"
    
    std::cout << "\n";

    // Test Task 5
    std::cout << "--- Task 5: reverseString() ---\n";
    char toReverse[] = "Hello";
    // YOUR CODE: Reverse and print
    
    std::cout << "\n";
    std::cout << "Day 15 Complete! 🎉\n";
    
    return 0;
}
