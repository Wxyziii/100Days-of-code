/**
 * Day 01: Hello C++ - Your First Program
 * 100 Days of Code Challenge
 * 
 * This program introduces:
 * - Basic program structure
 * - Variables and data types
 * - Console input/output
 * - Simple arithmetic
 */

#include <iostream>
#include <string>

int main() {
    // ============================================
    // TODO 1: Complete the welcome message
    // Use std::cout to print a welcome message
    // Example: "Welcome to Day 1 of 100 Days of Code!"
    // ============================================
    
    std::cout << "================================" << std::endl;
    // YOUR CODE HERE: Print your welcome message
    std::cout << "Welcome to Day 1 of 100 Days of Code!\n";
    
    std::cout << "================================" << std::endl;
    std::cout << std::endl;

    // ============================================
    // TODO 2: Declare your variables
    // Declare the following:
    // - A string variable called 'name' (initialize as empty "")
    // - An int variable called 'age' (initialize to 0)
    // - A double variable called 'height' (initialize to 0.0)
    // ============================================
    
    // YOUR CODE HERE: Declare the variables
    std::string name;
    int age;
    double height;

    // ============================================
    // TODO 3: Get user input
    // Ask the user for their name and age
    // Use std::cout to prompt, and std::cin to read
    // 
    // Hint for name with spaces: 
    //   std::getline(std::cin, name);
    // Hint for age:
    //   std::cin >> age;
    // ============================================
    
    std::cout << "What is your name? ";
    std::getline(std::cin, name);
    
    std::cout << "How old are you? ";
    std::cin >> age;
    
    std::cout << std::endl;

    // ============================================
    // TODO 4: Calculate birth year
    // The current year is 2026
    // Calculate the approximate birth year
    // Store it in a new int variable called 'birthYear'
    // 
    // Hint: birthYear = currentYear - age
    // ============================================
    
    // YOUR CODE HERE: Calculate birth year
    int currentYear = 2026;
    int birthYear;

    std::cout << "Your age: " << age << "\n";
     
    birthYear = currentYear - age;



    // ============================================
    // TODO 5: Display the results
    // Print a nice summary, for example:
    // "Hello, [name]!"
    // "You are [age] years old."
    // "You were born around [birthYear]."
    // ============================================
    
    std::cout << "--- Your Profile ---" << std::endl;
    std::cout << "Hello! " << name << "\n";
    std::cout << "You are: " << age << " years old\n";
    std::cout << "You were born: " << birthYear << "\n";
    
    std::cout << std::endl;

    // ============================================
    // TODO 6: Temperature converter
    // 1. Declare a double variable 'celsius' 
    // 2. Ask the user to enter a temperature in Celsius
    // 3. Read the input into 'celsius'
    // 4. Calculate Fahrenheit using: F = (C * 9/5) + 32
    //    Store in a double variable 'fahrenheit'
    // 5. Display both temperatures
    //
    // Be careful: 9/5 in C++ gives 1 (integer division!)
    // Use 9.0/5.0 or 1.8 instead
    // ============================================
    
    std::cout << "--- Temperature Converter ---" << std::endl;
    // YOUR CODE HERE: Implement the temperature converter
    
    double celcius;
    std::cout << "Enter temperature in celsius: \n";
    std::cin >> celcius;
    double farenheit = (celcius * 9/5) + 32;
    std::cout << "F: " << farenheit << " C: " << celcius;
    
    std::cout << std::endl;
    std::cout << "Congratulations! You completed Day 1! 🎉" << std::endl;
    
    return 0;
}
