/**
 * Day 06: While Loops
 * Condition-based iteration mastery
 */

#include <iostream>

int main() {
    std::cout << "=== Day 06: While Loops ===\n\n";

    // ============================================
    // TODO 1: Countdown
    // Print numbers from 10 down to 1, then "Liftoff!"
    // Use a while loop with a counter variable
    // ============================================
    
    std::cout << "--- Countdown ---\n";
    // YOUR CODE HERE
    int number;

    while (number <= 10) {
        number++;
        std::cout << number << "\n";
    }
    std::cout << "\n";

    // ============================================
    // TODO 2: Sum until zero
    // Keep reading numbers and adding them to sum
    // Stop when user enters 0
    // Print the final sum
    // (For testing, simulate with predefined values)
    // ============================================
    
    std::cout << "--- Sum Until Zero ---\n";
    // Simulated input: 5, 10, 15, 0
    int values[] = {5, 10, 15, 0};
    int index = 0;
    int sum = 0;
    // YOUR CODE HERE: while loop to sum values until 0

    while (values[index] != 0) {
        sum += values[index];
        index++;

    }
    std::cout << "Final Sum: " << sum << "\n";
    
    std::cout << "\n";

    // ============================================
    // TODO 3: First power of 2 > 1000
    // Start with power = 1
    // Keep multiplying by 2 until > 1000
    // Print the result and how many iterations
    // ============================================
    
    std::cout << "--- Power of 2 > 1000 ---\n";
    // YOUR CODE HERE
    int power = 1;
    int iterations = 0;
    while (power <= 1000) {
        power *= 2;
        iterations++;
    }
    std::cout << "First power of 2 > 1000: " << power << "\n";
    std::cout << "Iterations: " << iterations << "\n";

    std::cout << "\n";

    // ============================================
    // TODO 4: Input validation with do-while
    // Use do-while to ensure code runs at least once
    // Simulate: ask for age until valid (1-120)
    // Test values: -5, 150, 25 (25 is valid)
    // ============================================
    
    std::cout << "--- Input Validation (do-while) ---\n";
    int testAges[] = {-5, 150, 25};
    int ageIndex = 0;
    int age;
    // YOUR CODE HERE: do-while loop for validation
    do {
        age = testAges[ageIndex];
        ageIndex++;
        if(age < 1 || age > 120) {
            std::cout << "Invalid age: " << age << ". Please enter a valid age (1-120).\n";
        } else {
            std::cout << "Valid age entered: " << age << "\n";
            break;
        }
    } while(true);
    std::cout << "\n";

    // ============================================
    // TODO 5: Skip multiples of 3 (continue)
    // Print numbers 1-20, but skip multiples of 3
    // Use continue statement
    // Expected: 1, 2, 4, 5, 7, 8, 10, 11, 13, 14, 16, 17, 19, 20
    // ============================================
    
    std::cout << "--- Skip Multiples of 3 ---\n";
    // YOUR CODE HERE
    for (int i = 1; i <= 20; i++) {
        if(i % 3 == 0) {
            continue;
        }
        std::cout << i << " ";
    }
    
    std::cout << "\n";
    std::cout << "Day 06 Complete! 🎉\n";
    
    return 0;
}
