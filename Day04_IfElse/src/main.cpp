/**
 * Day 04: If/Else Conditional Logic
 * Control program flow with conditional statements
 */

#include <iostream>
#include <string>

int main() {
    std::cout << "=== Day 04: If/Else Conditional Logic ===\n\n";

    // ============================================
    // TODO 1: Grade Classifier
    // Given a score (0-100), assign a letter grade:
    // 90-100: A, 80-89: B, 70-79: C, 60-69: D, <60: F
    // Use if/else if/else chain
    // ============================================
    
    std::cout << "--- Grade Classifier ---\n";
    int score = 85;
    char grade;
    // YOUR CODE HERE: Determine and print the grade

    if(score >= 90) {
        grade = 'A';
    } else if (score >= 80) {
        grade = 'B';
    } else if (score >= 70) {
        grade = 'C';
    } else if (score >= 60) {
        grade = 'D';
    } else {
        grade = 'F';
    }

    std::cout << "Your grade is: " << grade << "\n";
    
    std::cout << "\n";

    // ============================================
    // TODO 2: Age Category
    // Classify age into categories:
    // 0-12: Child, 13-19: Teenager, 20-64: Adult, 65+: Senior
    // ============================================
    
    std::cout << "--- Age Category ---\n";
    int age = 25;
    std::string category;
    // YOUR CODE HERE
    
    if (age <= 12) {
        category = "Child";
    } else if (age <= 19) {
        category = "Teenager";
    } else if (age <= 64) {
        category = "Adult";
    } else {
        category = "Senior";
    }

    std::cout << "Your age falls in category: " << category << "\n";
    std::cout << "\n";

    // ============================================
    // TODO 3: Leap Year Checker
    // A year is a leap year if:
    // - Divisible by 4 AND
    // - (NOT divisible by 100 OR divisible by 400)
    // Test with: 2000 (leap), 1900 (not leap), 2024 (leap)
    // ============================================
    
    std::cout << "--- Leap Year Checker ---\n";
    int year = 2024;
    // YOUR CODE HERE
    
    if ((year % 4 && year % 100 != 0) || (year % 400 != 0)) {
        std::cout << "The year is a leap year";
    } else {
        std::cout << "The year is nor a leap year";
    }
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Login Validator
    // Check if BOTH username AND password are correct
    // Correct: username = "admin", password = "secret123"
    // Print appropriate messages for:
    // - Both correct: "Login successful!"
    // - Wrong username: "Unknown user"
    // - Wrong password: "Incorrect password"
    // ============================================
    
    std::cout << "--- Login Validator ---\n";
    std::string username = "admin";
    std::string password = "secret123";
    // YOUR CODE HERE

    if(username == "admin" || password == "secret123") {
        std::cout << "Succesful login";
    } else if (username != "admin") {
        std::cout << "Invalid username";
    } else {
        std::cout << "Invalid password";
    }

    
    std::cout << "\n";

    // ============================================
    // TODO 5: Ternary Operator
    // Rewrite this using the ternary operator:
    // int x = 10;
    // std::string result;
    // if (x > 5) { result = "big"; } else { result = "small"; }
    // 
    // Ternary form: result = (condition) ? "true_val" : "false_val";
    // ============================================
    
    std::cout << "--- Ternary Operator ---\n";
    int x = 10;
    // YOUR CODE HERE: Use ternary to assign result
    std::string result;

    if (x > 5) { result = "big"; } else { result = "small"; }
    
    std::cout << result;
    std::cout << "\n";
    std::cout << "Day 04 Complete! 🎉\n";
    
    return 0;
}
