# Day 71: STL Algorithms - transform, accumulate, for_each

## Learning Objectives
By the end of this lesson, you will:
- Understand the power of STL algorithms over raw loops
- Use `std::transform` to apply operations to container elements
- Use `std::accumulate` to reduce containers to single values
- Use `std::for_each` to apply operations without modification
- Combine algorithms with custom functions and lambdas

## Concepts

### Why STL Algorithms?
STL algorithms provide:
- **Expressiveness**: Code intent is clearer
- **Safety**: Less prone to off-by-one errors
- **Optimization**: Implementations are highly optimized
- **Composability**: Algorithms can be chained together

### std::transform
Applies a function to each element, storing results in another container:
```cpp
#include <algorithm>
#include <vector>

std::vector<int> numbers = {1, 2, 3, 4, 5};
std::vector<int> squared(numbers.size());

// Transform each element: result[i] = numbers[i] * numbers[i]
std::transform(numbers.begin(), numbers.end(), squared.begin(),
               [](int n) { return n * n; });
// squared = {1, 4, 9, 16, 25}

// Binary transform - combines two ranges
std::vector<int> a = {1, 2, 3};
std::vector<int> b = {10, 20, 30};
std::vector<int> sum(3);
std::transform(a.begin(), a.end(), b.begin(), sum.begin(),
               [](int x, int y) { return x + y; });
// sum = {11, 22, 33}
```

### std::accumulate
Reduces a range to a single value (fold operation):
```cpp
#include <numeric>  // Note: accumulate is in <numeric>

std::vector<int> nums = {1, 2, 3, 4, 5};

// Sum all elements (initial value = 0)
int total = std::accumulate(nums.begin(), nums.end(), 0);
// total = 15

// Product of all elements (initial value = 1)
int product = std::accumulate(nums.begin(), nums.end(), 1,
                              [](int acc, int n) { return acc * n; });
// product = 120

// String concatenation
std::vector<std::string> words = {"Hello", " ", "World"};
std::string sentence = std::accumulate(words.begin(), words.end(), std::string(""));
// sentence = "Hello World"
```

### std::for_each
Applies a function to each element (primarily for side effects):
```cpp
std::vector<int> values = {1, 2, 3, 4, 5};

// Print each element
std::for_each(values.begin(), values.end(),
              [](int n) { std::cout << n << " "; });

// Modify in place (using reference)
std::for_each(values.begin(), values.end(),
              [](int& n) { n *= 2; });
// values = {2, 4, 6, 8, 10}
```

### Range-Based Alternatives (C++20)
In C++20, ranges make this even cleaner:
```cpp
#include <ranges>
namespace rv = std::ranges::views;

auto squared = numbers | rv::transform([](int n) { return n * n; });
```

## Tasks

### Task 1: Data Transformation
Use `std::transform` to:
- Convert a vector of temperatures from Celsius to Fahrenheit
- Convert a vector of strings to uppercase
- Combine two vectors element-wise

### Task 2: Statistical Calculations
Use `std::accumulate` to:
- Calculate sum and average of numbers
- Find the product of a sequence
- Concatenate strings with a delimiter

### Task 3: Processing Pipeline
Use `std::for_each` to:
- Print formatted output for each element
- Apply modifications to container elements
- Track statistics while iterating

### Task 4: Chaining Operations
Combine multiple algorithms to:
- Filter, transform, and reduce data
- Process a collection of student grades

## Bonus Challenges

1. **Custom Accumulator**: Create a function that uses accumulate to find both min and max in a single pass (hint: use a pair as the accumulator type)

2. **Transform with Index**: Implement a helper that gives transform access to the element's index

3. **Parallel Transform**: Research and implement `std::transform` with execution policies (C++17)

## Common Mistakes

1. **Forgetting output container size**:
   ```cpp
   std::vector<int> result;  // Empty!
   std::transform(src.begin(), src.end(), result.begin(), func);  // UB!
   // Fix: result.resize(src.size()) or use back_inserter
   ```

2. **Wrong header for accumulate**:
   ```cpp
   #include <algorithm>  // Wrong!
   #include <numeric>    // Correct!
   ```

3. **Integer overflow in accumulate**:
   ```cpp
   std::vector<int> big = {1000000, 1000000, 1000000};
   int sum = std::accumulate(big.begin(), big.end(), 0);  // May overflow
   long long sum = std::accumulate(big.begin(), big.end(), 0LL);  // Safe
   ```

4. **Modifying during for_each without reference**:
   ```cpp
   std::for_each(v.begin(), v.end(), [](int n) { n *= 2; });   // No effect!
   std::for_each(v.begin(), v.end(), [](int& n) { n *= 2; });  // Works
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day71_AlgoTransform
```

## Additional Resources
- [cppreference: std::transform](https://en.cppreference.com/w/cpp/algorithm/transform)
- [cppreference: std::accumulate](https://en.cppreference.com/w/cpp/algorithm/accumulate)
- [cppreference: std::for_each](https://en.cppreference.com/w/cpp/algorithm/for_each)
