/**
 * Day 09: Functions - Basics
 * Learn to write reusable code blocks
 */

#include <iostream>

// ============================================
// TODO 1: Declare and define greet() function
// Should print: "Hello! Welcome to Day 09!"
// Return type: void
// Parameters: none
// ============================================

// YOUR CODE HERE: Define greet() function
void greet() {
    std::cout << "Hello! Welcome to day 09!\n";
}

// ============================================
// TODO 2: Define printLine(int n) function
// Prints 'n' dashes followed by newline
// Example: printLine(5) outputs "-----"
// ============================================

// YOUR CODE HERE: Define printLine() function
void printline(int n) {
    for(int i = 0; i < n; ++i) {
        std::cout << "-";
    }
    std::cout << "\n";
}

// ============================================
// TODO 3: Define printBox(int width, int height)
// Prints a rectangle of '*' characters
// Example: printBox(4, 3) outputs:
// ****
// ****
// ****
// ============================================

// YOUR CODE HERE: Define printBox() function
void printBox(int width, int height) {
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            std::cout << "*";
        }
    std::cout << "\n";
    }
}

// ============================================
// TODO 4: Define displayMenu()
// Prints a game menu:
// ====== MAIN MENU ======
// 1. Start Game
// 2. Options
// 3. High Scores
// 4. Exit
// =======================
// ============================================

// YOUR CODE HERE: Define displayMenu() function
void displayMenu() {
    std::cout << "====== MAIN MENU ======\n";
    std::cout << "1. Start Game\n";
    std::cout << "2. Options\n";
    std::cout << "3. High Scores\n";
    std::cout << "4. Exit\n";
    std::cout << "=======================\n";
}

// ============================================
// TODO 5: Define printHeader(std::string title)
// Prints a formatted header:
// ========================
//        TITLE HERE
// ========================
// (center the title roughly)
// ============================================

// YOUR CODE HERE: Define printHeader() function
void printHeader() {
    std::cout << "========================\n";
    std::cout << "          PACMAN\n";
    std::cout << "========================\n";
}

int main() {
    std::cout << "=== Day 09: Functions - Basics ===\n\n";

    // TODO: Call greet()
    std::cout << "--- Task 1: greet() ---\n";
    // YOUR CODE HERE
    greet();
    
    std::cout << "\n";

    // TODO: Call printLine(20)
    std::cout << "--- Task 2: printLine() ---\n";
    // YOUR CODE HERE
    printline(5);
    std::cout << "\n";

    // TODO: Call printBox(6, 4)
    std::cout << "--- Task 3: printBox() ---\n";
    // YOUR CODE HERE
    printBox(4, 3);
    std::cout << "\n";

    // TODO: Call displayMenu()
    std::cout << "--- Task 4: displayMenu() ---\n";
    // YOUR CODE HERE
    displayMenu();
    std::cout << "\n";

    // TODO: Call printHeader("GAME OVER")
    std::cout << "--- Task 5: printHeader() ---\n";
    // YOUR CODE HERE
    printHeader();
    std::cout << "\n";
    std::cout << "Day 09 Complete! 🎉\n";
    
    return 0;
}
