/**
 * Day 07: For Loops
 * Count-controlled iteration mastery
 */

#include <iostream>

int main() {
    std::cout << "=== Day 07: For Loops ===\n\n";

    // ============================================
    // TODO 1: Basic for loop
    // Print numbers from 1 to 10, each on same line
    // separated by spaces
    // ============================================
    
    std::cout << "--- Numbers 1 to 10 ---\n";
    // YOUR CODE HERE
    for (int i = 1; i <= 10; i++) {
        std::cout << i << " ";
    }
    
    std::cout << "\n\n";

    // ============================================
    // TODO 2: Sum of 1 to 100
    // Use a for loop to calculate 1+2+3+...+100
    // The answer should be 5050
    // ============================================
    
    std::cout << "--- Sum of 1 to 100 ---\n";
    // YOUR CODE HERE
    int sum = 0;
    for (int i = 1; i <= 100; i++) {
        sum += i;
    } 
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Even numbers (step by 2)
    // Print even numbers from 2 to 20
    // Use increment of 2 in the for loop: i += 2
    // ============================================
    
    std::cout << "--- Even Numbers (2-20) ---\n";
    // YOUR CODE HERE
    for (int i = 2; i <= 20; i += 2) {
        std::cout << i << " ";
    }
    std::cout << "\n\n";

    // ============================================
    // TODO 4: Reverse loop
    // Count down from 20 to 1
    // Use: for(int i = 20; i >= 1; i--)
    // ============================================
    
    std::cout << "--- Countdown 20 to 1 ---\n";
    // YOUR CODE HERE
    for(int i = 20; i >= 1; i--) {
        std::cout << i << " ";
    }
    std::cout << "\n\n";

    // ============================================
    // TODO 5: Range-based for loop
    // Given an array of scores, print each score
    // Use: for(int score : scores)
    // Also calculate and print the average
    // ============================================
    
    std::cout << "--- Range-based For ---\n";
    int scores[] = {85, 92, 78, 95, 88};
    // YOUR CODE HERE: print each score and calculate average
    for(int score : scores) {
        std::cout << score << " ";
        sum += score;
        int average = sum / (sizeof(scores) / sizeof(scores[0]));
        std::cout << "\nAverage: " << average << "\n";
    }
    std::cout << "\n";
    std::cout << "Day 07 Complete! 🎉\n";
    
    return 0;
}
