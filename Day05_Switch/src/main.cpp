/**
 * Day 05: Switch Statements
 * Clean multi-way branching with switch
 */

#include <iostream>

int main() {
    std::cout << "=== Day 05: Switch Statements ===\n\n";

    // ============================================
    // TODO 1: Day of Week
    // Given dayNumber (1-7), print the day name
    // 1 = Monday, 2 = Tuesday, ..., 7 = Sunday
    // Use switch statement with break after each case
    // Include default for invalid numbers
    // ============================================
    
    std::cout << "--- Day of Week ---\n";
    int dayNumber = 3;
    // YOUR CODE HERE: switch statement for day name

    switch (dayNumber) {
        case 1:
            std::cout << "Monday\n";
            break;
        case 2:
            std::cout << "Tuesday\n";
            break;
        case 3:
            std::cout << "Wensday\n";
            break;
        case 4:
            std::cout << "Thursday\n";
            break;
        case 5:
            std::cout << "Friday\n";
            break;
        case 6:
            std::cout << "Saturday\n";
            break;
        case 7:
            std::cout << "Sunday";
            break;
        default:
            std::cout <<"123"; 
    }
    
    std::cout << "\n";

    // ============================================
    // TODO 2: Calculator Switch
    // Given: double a = 10, b = 3; char op = '+';
    // Use switch on 'op' to perform:
    // '+': addition, '-': subtraction
    // '*': multiplication, '/': division
    // default: "Unknown operator"
    // ============================================
    
    std::cout << "--- Calculator ---\n";
    double a = 10.0, b = 3.0;
    char op = '*';
    // YOUR CODE HERE

    switch (op) {
        case 1:
            std::cout << a+b << "\n";
            break;
        case 2:
            std::cout << a-b << "\n";
            break;
        case 3:
            std::cout << a*b << "\n";
            break;
        case 4:
            if(a == 0 || b == 0) {
                std::cout << "Cant divide by 0\n";
            } else {
                std::cout << a/b << "\n";
            }
            break;
        default:
            std::cout <<"123\n";
    }
    
    std::cout << "\n";

    // ============================================
    // TODO 3: Days in Month (with fall-through)
    // Use fall-through for months with same days:
    // 31 days: 1,3,5,7,8,10,12
    // 30 days: 4,6,9,11
    // February (2): 28 days (ignore leap year)
    // 
    // Example fall-through:
    // case 1: case 3: case 5: // these fall through
    //     days = 31; break;
    // ============================================
    
    std::cout << "--- Days in Month ---\n";
    int month = 4;
    // YOUR CODE HERE
    
    switch(month) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            std::cout << "Your month has 31 days\n";
            break;
        case 2:
            std::cout << "This month has 28 days\n";
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            std::cout << "This month has 30 days\n";
            break;
        default:
            std::cout << "1";
    }
    
    std::cout << "\n";

    // ============================================
    // TODO 4: Menu System
    // Display a menu and handle choice:
    // 1. New Game
    // 2. Load Game
    // 3. Settings
    // 4. Exit
    // Print what happens for each choice
    // ============================================
    
    std::cout << "--- Menu System ---\n";
    std::cout << "1. New Game\n2. Load Game\n3. Settings\n4. Exit\n";
    int choice = 2;
    // YOUR CODE HERE

    switch(choice) {
        case 1:
            std::cout << "Your new game has started\n";
            break;
        case 2:
            std::cout << "Succesfully loaded the game\n";
            break;
        case 3:
            std::cout << "Here are the settings\n";
            break;
        case 4:
            std::cout << "Exiting...\n";
            break;
        default:
            std::cout << "Invalid choice\n";
            break;
    }
    
    std::cout << "\n";

    // ============================================
    // TODO 5: Vowel or Consonant
    // Given a lowercase letter, determine if it's a vowel
    // Vowels: a, e, i, o, u
    // Use switch with fall-through for all vowels
    // ============================================
    
    std::cout << "--- Vowel or Consonant ---\n";
    char letter = 'e';
    // YOUR CODE HERE
    switch (letter) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            std::cout << "Your letter is a vowel\n";
            break;
        case 'm':
        case 'h':
            std::cout << "Your letter is not a vovel\n";
            break;
        default:
        std::cout << "1";
    }
    std::cout << "\n";
    std::cout << "Day 05 Complete! 🎉\n";
    
    _sleep(10000);
    return 0;
}
