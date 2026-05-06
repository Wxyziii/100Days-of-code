/**
 * Day 72: Lambda Expressions
 * 
 * Master C++ lambdas - anonymous functions that can capture
 * variables from their enclosing scope. Essential for modern C++.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>

// ============================================================
// TASK 1: Basic Lambda Expressions
// ============================================================

void task1_basic_lambdas() {
    std::cout << "=== Task 1: Basic Lambdas ===" << std::endl;
    
    // --- Part A: Simple Lambda ---
    // TODO: Create a lambda that prints "Hello, Lambda!"
    // auto sayHello = ...
    
    // Uncomment when implemented:
    // sayHello();
    
    // --- Part B: Lambda with Parameters ---
    // TODO: Create a lambda that takes two integers and returns their sum
    // auto add = ...
    
    // Uncomment when implemented:
    // std::cout << "5 + 3 = " << add(5, 3) << std::endl;
    
    // --- Part C: Lambda with Explicit Return Type ---
    // TODO: Create a lambda that divides two integers and returns a double
    // Use explicit return type: -> double
    // auto divide = ...
    
    // Uncomment when implemented:
    // std::cout << "7 / 2 = " << divide(7, 2) << std::endl;  // Should print 3.5
    
    // --- Part D: Predicate Lambda ---
    // TODO: Create a lambda that checks if a number is even
    // auto isEven = ...
    
    // Uncomment when implemented:
    // std::cout << "Is 4 even? " << (isEven(4) ? "Yes" : "No") << std::endl;
    // std::cout << "Is 7 even? " << (isEven(7) ? "Yes" : "No") << std::endl;
    
    // --- Part E: String Lambda ---
    // TODO: Create a lambda that takes a string and returns its length
    // auto getLength = ...
    
    // Uncomment when implemented:
    // std::cout << "Length of 'Lambda': " << getLength("Lambda") << std::endl;
}

// ============================================================
// TASK 2: Capture Modes
// ============================================================

void task2_capture_modes() {
    std::cout << "\n=== Task 2: Capture Modes ===" << std::endl;
    
    int multiplier = 10;
    int addend = 5;
    
    // --- Part A: Capture by Value ---
    // TODO: Create a lambda that captures 'multiplier' by value
    // and returns input * multiplier
    // auto multiplyByValue = ...
    
    // Uncomment when implemented:
    // std::cout << "7 * " << multiplier << " = " << multiplyByValue(7) << std::endl;
    
    // Change multiplier and show that captured value doesn't change
    // multiplier = 100;
    // std::cout << "After changing multiplier to 100:" << std::endl;
    // std::cout << "7 * (captured) = " << multiplyByValue(7) << std::endl;  // Still uses 10
    
    // --- Part B: Capture by Reference ---
    int counter = 0;
    
    // TODO: Create a lambda that captures 'counter' by reference
    // and increments it each time it's called
    // auto increment = ...
    
    // Uncomment when implemented:
    // increment();
    // increment();
    // increment();
    // std::cout << "Counter after 3 increments: " << counter << std::endl;
    
    // --- Part C: Mixed Capture ---
    int base = 100;
    int bonus = 50;
    
    // TODO: Create a lambda that captures 'base' by reference (to modify it)
    // and 'bonus' by value. It should add bonus to base.
    // Syntax: [&base, bonus] or [&, bonus] or [=, &base]
    // auto addBonus = ...
    
    // Uncomment when implemented:
    // addBonus();
    // std::cout << "Base after adding bonus: " << base << std::endl;  // Should be 150
    
    // --- Part D: Capture All ---
    int a = 1, b = 2, c = 3;
    
    // TODO: Create a lambda using [=] to capture all by value
    // Return sum of a, b, c
    // auto sumAll = ...
    
    // TODO: Create a lambda using [&] to capture all by reference
    // Double each variable
    // auto doubleAll = ...
    
    // Uncomment when implemented:
    // std::cout << "Sum (captured by value): " << sumAll() << std::endl;
    // doubleAll();
    // std::cout << "After doubling: a=" << a << ", b=" << b << ", c=" << c << std::endl;
}

// ============================================================
// TASK 3: Mutable Lambdas
// ============================================================

void task3_mutable_lambdas() {
    std::cout << "\n=== Task 3: Mutable Lambdas ===" << std::endl;
    
    // --- Part A: Counter Lambda ---
    // TODO: Create a mutable lambda that acts as a counter
    // It should capture an initial count by value and increment each call
    // Use the 'mutable' keyword
    
    int initialCount = 0;
    // auto counter = [initialCount]() mutable { ... };
    
    // Uncomment when implemented:
    // std::cout << "Call 1: " << counter() << std::endl;  // 1
    // std::cout << "Call 2: " << counter() << std::endl;  // 2
    // std::cout << "Call 3: " << counter() << std::endl;  // 3
    // std::cout << "Original initialCount: " << initialCount << std::endl;  // Still 0
    
    // --- Part B: Stateful Lambda ---
    // TODO: Create a mutable lambda that remembers the maximum value seen
    // It takes a number and returns the maximum of all numbers seen so far
    
    // int maxSeen = INT_MIN;
    // auto trackMax = [maxSeen](int value) mutable { ... };
    
    // Uncomment when implemented:
    // std::cout << "Max after 5: " << trackMax(5) << std::endl;   // 5
    // std::cout << "Max after 3: " << trackMax(3) << std::endl;   // 5
    // std::cout << "Max after 8: " << trackMax(8) << std::endl;   // 8
    // std::cout << "Max after 2: " << trackMax(2) << std::endl;   // 8
}

// ============================================================
// TASK 4: Lambdas with STL Algorithms
// ============================================================

void task4_lambdas_with_algorithms() {
    std::cout << "\n=== Task 4: Lambdas with Algorithms ===" << std::endl;
    
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    
    // --- Part A: Custom Sort ---
    std::vector<int> sortedDesc = numbers;
    
    // TODO: Use std::sort with a lambda to sort in descending order
    
    std::cout << "Sorted descending: ";
    for (int n : sortedDesc) std::cout << n << " ";
    std::cout << std::endl;
    
    // --- Part B: Find with Predicate ---
    // TODO: Use std::find_if with a lambda to find the first number > 6
    // auto it = std::find_if(...);
    
    // Uncomment when implemented:
    // if (it != numbers.end()) {
    //     std::cout << "First number > 6: " << *it << std::endl;
    // }
    
    // --- Part C: Count with Predicate ---
    int threshold = 5;
    
    // TODO: Use std::count_if with a lambda to count numbers >= threshold
    // Capture threshold
    // int count = std::count_if(...);
    
    // Uncomment when implemented:
    // std::cout << "Numbers >= " << threshold << ": " << count << std::endl;
    
    // --- Part D: Transform with Lambda ---
    std::vector<int> squared(numbers.size());
    
    // TODO: Use std::transform with a lambda to square each number
    
    std::cout << "Original: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\nSquared:  ";
    for (int n : squared) std::cout << n << " ";
    std::cout << std::endl;
    
    // --- Part E: Partition ---
    std::vector<int> toPartition = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // TODO: Use std::partition with a lambda to put even numbers first
    // auto partitionPoint = std::partition(...);
    
    std::cout << "After partition (evens first): ";
    for (int n : toPartition) std::cout << n << " ";
    std::cout << std::endl;
}

// ============================================================
// TASK 5: Generic Lambdas (auto parameters)
// ============================================================

void task5_generic_lambdas() {
    std::cout << "\n=== Task 5: Generic Lambdas ===" << std::endl;
    
    // --- Part A: Generic Print ---
    // TODO: Create a generic lambda that can print any type
    // Use 'auto' for the parameter
    // auto print = [](const auto& value) { ... };
    
    // Uncomment when implemented:
    // print(42);
    // print(3.14159);
    // print("Hello, Generic!");
    // print(std::string("C++ Lambda"));
    
    // --- Part B: Generic Comparison ---
    // TODO: Create a generic lambda for less-than comparison
    // auto lessThan = [](const auto& a, const auto& b) { ... };
    
    // Uncomment when implemented:
    // std::cout << "3 < 5? " << (lessThan(3, 5) ? "Yes" : "No") << std::endl;
    // std::cout << "\"apple\" < \"banana\"? " 
    //           << (lessThan(std::string("apple"), std::string("banana")) ? "Yes" : "No") 
    //           << std::endl;
    
    // --- Part C: Generic Container Sum ---
    // TODO: Create a generic lambda that sums elements of any numeric container
    // auto sumContainer = [](const auto& container) { ... };
    
    std::vector<int> intVec = {1, 2, 3, 4, 5};
    std::vector<double> doubleVec = {1.5, 2.5, 3.5};
    
    // Uncomment when implemented:
    // std::cout << "Sum of intVec: " << sumContainer(intVec) << std::endl;
    // std::cout << "Sum of doubleVec: " << sumContainer(doubleVec) << std::endl;
}

// ============================================================
// BONUS: Lambda Factory and Recursive Lambda
// ============================================================

void bonus_advanced_lambdas() {
    std::cout << "\n=== Bonus: Advanced Lambdas ===" << std::endl;
    
    // --- Lambda Factory ---
    // TODO: Create a function (or lambda) that returns lambdas
    // multiplierFactory takes a number and returns a lambda that multiplies by that number
    auto multiplierFactory = [](int factor) {
        // TODO: Return a lambda that multiplies its input by 'factor'
        return [](int x) { return x; };  // Replace this
    };
    
    auto times2 = multiplierFactory(2);
    auto times10 = multiplierFactory(10);
    
    std::cout << "5 * 2 = " << times2(5) << std::endl;
    std::cout << "5 * 10 = " << times10(5) << std::endl;
    
    // --- Recursive Lambda (using std::function) ---
    // TODO: Create a recursive lambda for factorial
    // Hint: Declare with std::function first, then assign lambda that captures it
    
    // std::function<int(int)> factorial = [&factorial](int n) -> int {
    //     ...
    // };
    
    // Uncomment when implemented:
    // std::cout << "5! = " << factorial(5) << std::endl;  // 120
    // std::cout << "7! = " << factorial(7) << std::endl;  // 5040
}

// ============================================================
// DEMONSTRATION: Immediately Invoked Lambda Expression
// ============================================================

void demo_iife() {
    std::cout << "\n=== Demo: Immediately Invoked Lambda ===" << std::endl;
    
    // Complex initialization of a const variable
    const int complexValue = []() {
        int result = 0;
        for (int i = 1; i <= 10; ++i) {
            result += i * i;
        }
        return result;
    }();  // () immediately invokes the lambda
    
    std::cout << "Sum of squares 1-10: " << complexValue << std::endl;
    // complexValue = 0;  // Error: const!
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 72: Lambda Expressions                ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_basic_lambdas();
    task2_capture_modes();
    task3_mutable_lambdas();
    task4_lambdas_with_algorithms();
    task5_generic_lambdas();
    
    demo_iife();
    bonus_advanced_lambdas();
    
    return 0;
}
