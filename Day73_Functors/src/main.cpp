/**
 * Day 73: Function Objects (Functors) and std::function
 * 
 * Learn how to create callable objects that can maintain state
 * and be used with STL algorithms. Understand std::function for
 * type-erased callable wrappers.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <numeric>
#include <map>

// ============================================================
// TASK 1: Custom Functors
// ============================================================

// Example: A simple functor
struct Square {
    int operator()(int x) const {
        return x * x;
    }
};

// TODO: Create a Multiplier functor
// - Constructor takes a factor
// - operator() multiplies input by the factor
struct Multiplier {
    // TODO: Add member variable for factor
    
    // TODO: Add constructor
    
    // TODO: Add operator() that returns input * factor
};

// TODO: Create an InRange functor (predicate)
// - Constructor takes min and max values
// - operator() returns true if input is in [min, max]
struct InRange {
    // TODO: Implement
};

// TODO: Create a StringAppender functor
// - Constructor takes a suffix string
// - operator() appends suffix to input string and returns result
struct StringAppender {
    // TODO: Implement
};

void task1_custom_functors() {
    std::cout << "=== Task 1: Custom Functors ===" << std::endl;
    
    // --- Using Square ---
    Square square;
    std::cout << "Square of 5: " << square(5) << std::endl;
    
    // --- Using Multiplier ---
    // TODO: Create Multiplier with factor 3
    // Multiplier times3(3);
    // std::cout << "7 * 3 = " << times3(7) << std::endl;
    
    // Use with transform
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    std::vector<int> tripled(numbers.size());
    
    // TODO: Use std::transform with your Multiplier functor
    // std::transform(numbers.begin(), numbers.end(), tripled.begin(), times3);
    
    std::cout << "Tripled: ";
    for (int n : tripled) std::cout << n << " ";
    std::cout << std::endl;
    
    // --- Using InRange ---
    // TODO: Create InRange(10, 50)
    // InRange between10and50(10, 50);
    
    std::vector<int> values = {5, 15, 25, 55, 35, 8, 42};
    
    // TODO: Use std::count_if with InRange to count values in range
    // int countInRange = std::count_if(values.begin(), values.end(), between10and50);
    // std::cout << "Values between 10-50: " << countInRange << std::endl;
    
    // --- Using StringAppender ---
    // TODO: Create StringAppender("_processed")
    // StringAppender addSuffix("_processed");
    
    std::vector<std::string> names = {"file1", "file2", "file3"};
    std::vector<std::string> processed(names.size());
    
    // TODO: Use std::transform with StringAppender
    
    std::cout << "Processed names: ";
    for (const auto& name : processed) std::cout << name << " ";
    std::cout << std::endl;
}

// ============================================================
// TASK 2: Standard Library Functors
// ============================================================

void task2_stl_functors() {
    std::cout << "\n=== Task 2: STL Functors ===" << std::endl;
    
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3};
    
    // --- Sorting with std::greater ---
    std::vector<int> descending = numbers;
    
    // TODO: Sort descending using std::greater<int>()
    // std::sort(descending.begin(), descending.end(), std::greater<int>());
    
    std::cout << "Sorted descending: ";
    for (int n : descending) std::cout << n << " ";
    std::cout << std::endl;
    
    // --- Accumulate with std::multiplies ---
    std::vector<int> factors = {2, 3, 4};
    
    // TODO: Calculate product using std::accumulate with std::multiplies<int>()
    // int product = std::accumulate(factors.begin(), factors.end(), 1, std::multiplies<int>());
    // std::cout << "Product: " << product << std::endl;
    
    // --- Transform with std::negate ---
    std::vector<int> positive = {1, 2, 3, 4, 5};
    std::vector<int> negated(positive.size());
    
    // TODO: Negate all values using std::transform with std::negate<int>()
    
    std::cout << "Negated: ";
    for (int n : negated) std::cout << n << " ";
    std::cout << std::endl;
    
    // --- Arithmetic functors ---
    std::cout << "\nArithmetic functors demo:" << std::endl;
    
    std::plus<int> add;
    std::minus<int> subtract;
    std::multiplies<int> multiply;
    std::divides<int> divide;
    std::modulus<int> mod;
    
    int a = 10, b = 3;
    std::cout << a << " + " << b << " = " << add(a, b) << std::endl;
    std::cout << a << " - " << b << " = " << subtract(a, b) << std::endl;
    std::cout << a << " * " << b << " = " << multiply(a, b) << std::endl;
    std::cout << a << " / " << b << " = " << divide(a, b) << std::endl;
    std::cout << a << " % " << b << " = " << mod(a, b) << std::endl;
    
    // --- Comparison functors ---
    std::cout << "\nComparison functors demo:" << std::endl;
    
    // TODO: Create and use comparison functors
    // std::equal_to<int> eq;
    // std::less<int> lt;
    // std::greater<int> gt;
    // 
    // std::cout << "5 == 5? " << eq(5, 5) << std::endl;
    // std::cout << "3 < 5? " << lt(3, 5) << std::endl;
    // std::cout << "3 > 5? " << gt(3, 5) << std::endl;
}

// ============================================================
// TASK 3: std::function
// ============================================================

// A regular function
int regularAdd(int a, int b) {
    return a + b;
}

// A functor
struct FunctorMultiply {
    int operator()(int a, int b) const {
        return a * b;
    }
};

void task3_std_function() {
    std::cout << "\n=== Task 3: std::function ===" << std::endl;
    
    // --- Basic std::function usage ---
    // std::function can hold any callable with matching signature
    
    std::function<int(int, int)> operation;
    
    // Assign a regular function
    operation = regularAdd;
    std::cout << "Function: 3 + 4 = " << operation(3, 4) << std::endl;
    
    // TODO: Assign a lambda to operation
    // operation = [](int a, int b) { return a - b; };
    // std::cout << "Lambda: 10 - 4 = " << operation(10, 4) << std::endl;
    
    // TODO: Assign a functor to operation
    // operation = FunctorMultiply();
    // std::cout << "Functor: 3 * 4 = " << operation(3, 4) << std::endl;
    
    // --- Callback System ---
    std::cout << "\nCallback System:" << std::endl;
    
    // TODO: Create a map of string -> function for a simple calculator
    std::map<std::string, std::function<int(int, int)>> calculator;
    
    // TODO: Add operations: "add", "subtract", "multiply", "divide"
    // calculator["add"] = ...
    // calculator["subtract"] = ...
    // calculator["multiply"] = ...
    // calculator["divide"] = ...
    
    // Uncomment when implemented:
    // std::cout << "calc add(10, 3) = " << calculator["add"](10, 3) << std::endl;
    // std::cout << "calc multiply(10, 3) = " << calculator["multiply"](10, 3) << std::endl;
    
    // --- Checking if std::function is empty ---
    std::function<void()> maybeEmpty;
    
    if (!maybeEmpty) {
        std::cout << "\nmaybeEmpty is empty (safe to check)" << std::endl;
    }
    
    maybeEmpty = []() { std::cout << "Now I have a value!" << std::endl; };
    if (maybeEmpty) {
        maybeEmpty();
    }
}

// ============================================================
// TASK 4: Stateful Functors
// ============================================================

// TODO: Create a RunningAverage functor
// - Maintains count and sum
// - operator() takes a new value and returns updated average
struct RunningAverage {
    // TODO: Add member variables (count, sum)
    
    // TODO: Add constructor to initialize
    
    // TODO: Add operator() that updates and returns average
};

// TODO: Create an IDGenerator functor
// - Maintains a prefix string and counter
// - operator() returns next ID like "USER_001", "USER_002", etc.
struct IDGenerator {
    // TODO: Implement
};

void task4_stateful_functors() {
    std::cout << "\n=== Task 4: Stateful Functors ===" << std::endl;
    
    // --- Running Average ---
    // TODO: Uncomment and test
    // RunningAverage avg;
    // std::cout << "Average after 10: " << avg(10) << std::endl;    // 10
    // std::cout << "Average after 20: " << avg(20) << std::endl;    // 15
    // std::cout << "Average after 30: " << avg(30) << std::endl;    // 20
    // std::cout << "Average after 40: " << avg(40) << std::endl;    // 25
    
    // --- ID Generator ---
    // TODO: Uncomment and test
    // IDGenerator userIdGen("USER");
    // std::cout << "ID 1: " << userIdGen() << std::endl;  // USER_001
    // std::cout << "ID 2: " << userIdGen() << std::endl;  // USER_002
    // std::cout << "ID 3: " << userIdGen() << std::endl;  // USER_003
    
    // IDGenerator orderIdGen("ORD");
    // std::cout << "Order 1: " << orderIdGen() << std::endl;  // ORD_001
    // std::cout << "Order 2: " << orderIdGen() << std::endl;  // ORD_002
}

// ============================================================
// BONUS: Composable and Memoizing Functors
// ============================================================

// TODO: Create a Compose functor that combines two functions
// compose(f, g)(x) = f(g(x))
template<typename F, typename G>
struct Compose {
    // TODO: Implement
};

// Helper to create Compose objects
template<typename F, typename G>
auto compose(F f, G g) {
    // TODO: Return Compose<F, G>(f, g);
    return [](auto x) { return x; };  // Placeholder
}

void bonus_composition() {
    std::cout << "\n=== Bonus: Function Composition ===" << std::endl;
    
    auto addOne = [](int x) { return x + 1; };
    auto timesTwo = [](int x) { return x * 2; };
    
    // TODO: Create composed = compose(addOne, timesTwo)
    // composed(5) should be addOne(timesTwo(5)) = addOne(10) = 11
    
    // auto composed = compose(addOne, timesTwo);
    // std::cout << "compose(addOne, timesTwo)(5) = " << composed(5) << std::endl;
    
    // Try the other order
    // auto composed2 = compose(timesTwo, addOne);
    // std::cout << "compose(timesTwo, addOne)(5) = " << composed2(5) << std::endl;
    // Should be timesTwo(addOne(5)) = timesTwo(6) = 12
}

// ============================================================
// DEMONSTRATION: Functors vs Lambdas Performance
// ============================================================

void demo_functor_vs_lambda() {
    std::cout << "\n=== Demo: Functors vs Lambdas ===" << std::endl;
    
    std::vector<int> data(1000);
    std::iota(data.begin(), data.end(), 1);  // Fill with 1, 2, 3, ...
    
    // Using functor - typically inlined
    Square square;
    std::vector<int> result1(data.size());
    std::transform(data.begin(), data.end(), result1.begin(), square);
    
    // Using lambda - also typically inlined  
    std::vector<int> result2(data.size());
    std::transform(data.begin(), data.end(), result2.begin(), 
                   [](int x) { return x * x; });
    
    // Using std::function - type erasure, may not inline
    std::function<int(int)> func = [](int x) { return x * x; };
    std::vector<int> result3(data.size());
    std::transform(data.begin(), data.end(), result3.begin(), func);
    
    std::cout << "All three approaches produce the same result." << std::endl;
    std::cout << "Functor and lambda are typically faster than std::function" << std::endl;
    std::cout << "Use std::function only when you need type erasure." << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 73: Functors and std::function        ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_custom_functors();
    task2_stl_functors();
    task3_std_function();
    task4_stateful_functors();
    
    bonus_composition();
    demo_functor_vs_lambda();
    
    return 0;
}
