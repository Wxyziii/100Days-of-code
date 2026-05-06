/**
 * Day 16: std::string Operations
 * Modern C++ string handling
 */

#include <iostream>
#include <string>

int main() {
    std::cout << "=== Day 16: std::string Operations ===\n\n";

    // ============================================
    // TODO 1: Basic string operations
    // Create a string "Hello, World!"
    // Print: length, whether empty, first char, last char
    // Then clear it and check if empty
    // ============================================
    
    std::cout << "--- Task 1: Basic Operations ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 2: String concatenation
    // Create: first = "Hello", last = "World"
    // Concatenate using: +, append(), +=
    // Print all results
    // ============================================
    
    std::cout << "--- Task 2: Concatenation ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Substring operations
    // Given: "The quick brown fox"
    // Extract: "quick" using substr()
    // Extract: last 3 characters
    // Extract: first word
    // ============================================
    
    std::cout << "--- Task 3: Substrings ---\n";
    std::string sentence = "The quick brown fox";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Find and replace
    // Given: "I love cats and cats love me"
    // Find position of "cats"
    // Replace first "cats" with "dogs"
    // Find all occurrences of "love"
    // ============================================
    
    std::cout << "--- Task 4: Find & Replace ---\n";
    std::string text = "I love cats and cats love me";
    // YOUR CODE HERE
    
    std::cout << "\n";

    // ============================================
    // TODO 5: String comparison
    // Compare: "apple" vs "banana"
    // Compare: "hello" vs "hello"
    // Compare: "Hello" vs "hello" (case matters!)
    // Use both == and .compare()
    // ============================================
    
    std::cout << "--- Task 5: Comparison ---\n";
    // YOUR CODE HERE
    
    std::cout << "\n";
    std::cout << "Day 16 Complete! 🎉\n";
    
    return 0;
}
