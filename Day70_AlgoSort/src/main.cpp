/**
 * Day 70: STL Algorithms - sort, find, search, and more
 * 
 * The <algorithm> header provides a rich set of generic algorithms
 * that work with any container through iterators.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>
#include <functional>
#include <iterator>

// Helper to print vectors
template<typename T>
void printVector(const std::string& label, const std::vector<T>& v) {
    std::cout << label << ": ";
    for (const auto& elem : v) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

// ============== Task 1: Non-Modifying Algorithms ==============

void demonstrateNonModifying() {
    std::cout << "=== Task 1: Non-Modifying Algorithms ===\n";
    
    std::vector<int> numbers = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    printVector("Numbers", numbers);
    
    // --- find and find_if ---
    std::cout << "\n--- find and find_if ---\n";
    // TODO: Find first occurrence of 5
    // auto it = std::find(numbers.begin(), numbers.end(), 5);
    // if (it != numbers.end()) {
    //     std::cout << "Found 5 at index: " << std::distance(numbers.begin(), it) << std::endl;
    // }
    
    // TODO: Find first even number using find_if
    // auto evenIt = std::find_if(numbers.begin(), numbers.end(),
    //                            [](int n) { return n % 2 == 0; });
    // if (evenIt != numbers.end()) {
    //     std::cout << "First even: " << *evenIt << std::endl;
    // }
    
    // TODO: Find first number greater than 5
    // auto gtIt = std::find_if(numbers.begin(), numbers.end(),
    //                          [](int n) { return n > 5; });
    // if (gtIt != numbers.end()) {
    //     std::cout << "First > 5: " << *gtIt << std::endl;
    // }
    
    // --- count and count_if ---
    std::cout << "\n--- count and count_if ---\n";
    // TODO: Count occurrences of 5
    // auto count5 = std::count(numbers.begin(), numbers.end(), 5);
    // std::cout << "Count of 5: " << count5 << std::endl;
    
    // TODO: Count even numbers
    // auto countEven = std::count_if(numbers.begin(), numbers.end(),
    //                                [](int n) { return n % 2 == 0; });
    // std::cout << "Count of even numbers: " << countEven << std::endl;
    
    // --- all_of, any_of, none_of ---
    std::cout << "\n--- all_of, any_of, none_of ---\n";
    // TODO: Check conditions on container
    // bool allPositive = std::all_of(numbers.begin(), numbers.end(),
    //                                [](int n) { return n > 0; });
    // std::cout << "All positive: " << (allPositive ? "yes" : "no") << std::endl;
    
    // bool anyEven = std::any_of(numbers.begin(), numbers.end(),
    //                            [](int n) { return n % 2 == 0; });
    // std::cout << "Any even: " << (anyEven ? "yes" : "no") << std::endl;
    
    // bool noneNegative = std::none_of(numbers.begin(), numbers.end(),
    //                                  [](int n) { return n < 0; });
    // std::cout << "None negative: " << (noneNegative ? "yes" : "no") << std::endl;
    
    // --- for_each ---
    std::cout << "\n--- for_each ---\n";
    // TODO: Apply function to each element
    // std::cout << "Doubled: ";
    // std::for_each(numbers.begin(), numbers.end(),
    //               [](int n) { std::cout << n * 2 << " "; });
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 2: Modifying Algorithms ==============

void demonstrateModifying() {
    std::cout << "=== Task 2: Modifying Algorithms ===\n";
    
    // --- transform ---
    std::cout << "--- transform ---\n";
    // TODO: Transform elements into new container
    // std::vector<int> source = {1, 2, 3, 4, 5};
    // std::vector<int> squared;
    // 
    // std::transform(source.begin(), source.end(),
    //                std::back_inserter(squared),
    //                [](int n) { return n * n; });
    // printVector("Squared", squared);
    
    // TODO: Transform in-place
    // std::transform(source.begin(), source.end(),
    //                source.begin(),
    //                [](int n) { return n * 2; });
    // printVector("Doubled in-place", source);
    
    // TODO: Binary transform (combine two ranges)
    // std::vector<int> a = {1, 2, 3, 4, 5};
    // std::vector<int> b = {10, 20, 30, 40, 50};
    // std::vector<int> sum;
    // 
    // std::transform(a.begin(), a.end(), b.begin(),
    //                std::back_inserter(sum),
    //                [](int x, int y) { return x + y; });
    // printVector("a + b", sum);
    
    // --- copy and copy_if ---
    std::cout << "\n--- copy and copy_if ---\n";
    // TODO: Copy all elements
    // std::vector<int> orig = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // std::vector<int> copied;
    // std::copy(orig.begin(), orig.end(), std::back_inserter(copied));
    // printVector("Copied", copied);
    
    // TODO: Copy only even numbers
    // std::vector<int> evens;
    // std::copy_if(orig.begin(), orig.end(), std::back_inserter(evens),
    //              [](int n) { return n % 2 == 0; });
    // printVector("Evens only", evens);
    
    // --- replace and replace_if ---
    std::cout << "\n--- replace and replace_if ---\n";
    // TODO: Replace specific value
    // std::vector<int> data = {1, 2, 3, 2, 4, 2, 5};
    // std::replace(data.begin(), data.end(), 2, 99);
    // printVector("After replace 2->99", data);
    
    // TODO: Replace based on condition
    // std::vector<int> data2 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // std::replace_if(data2.begin(), data2.end(),
    //                 [](int n) { return n % 2 == 0; }, 0);
    // printVector("Evens replaced with 0", data2);
    
    // --- remove and erase-remove idiom ---
    std::cout << "\n--- remove and erase-remove idiom ---\n";
    // TODO: Remove elements (NOTE: doesn't actually remove, just shifts!)
    // std::vector<int> vec = {1, 2, 3, 2, 4, 2, 5};
    // printVector("Before remove", vec);
    // 
    // auto newEnd = std::remove(vec.begin(), vec.end(), 2);
    // // Elements after newEnd are garbage
    // printVector("After remove (garbage at end)", vec);
    // 
    // // Actually erase the removed elements
    // vec.erase(newEnd, vec.end());
    // printVector("After erase", vec);
    
    // TODO: One-liner erase-remove idiom
    // std::vector<int> vec2 = {1, 2, 3, 2, 4, 2, 5};
    // vec2.erase(std::remove(vec2.begin(), vec2.end(), 2), vec2.end());
    // printVector("Erase-remove idiom", vec2);
    
    // --- fill and generate ---
    std::cout << "\n--- fill and generate ---\n";
    // TODO: Fill with value
    // std::vector<int> filled(5);
    // std::fill(filled.begin(), filled.end(), 42);
    // printVector("Filled with 42", filled);
    
    // TODO: Generate values
    // std::vector<int> generated(5);
    // int counter = 0;
    // std::generate(generated.begin(), generated.end(),
    //               [&counter]() { return counter++; });
    // printVector("Generated 0-4", generated);
    
    std::cout << std::endl;
}

// ============== Task 3: Sorting Algorithms ==============

void demonstrateSorting() {
    std::cout << "=== Task 3: Sorting Algorithms ===\n";
    
    // --- sort ---
    std::cout << "--- sort ---\n";
    // TODO: Basic sort
    // std::vector<int> nums = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    // printVector("Before sort", nums);
    // 
    // std::sort(nums.begin(), nums.end());
    // printVector("After sort", nums);
    
    // TODO: Sort with custom comparator (descending)
    // std::sort(nums.begin(), nums.end(), std::greater<int>());
    // printVector("Descending sort", nums);
    
    // TODO: Sort objects by custom criteria
    // struct Person {
    //     std::string name;
    //     int age;
    // };
    // 
    // std::vector<Person> people = {
    //     {"Alice", 30}, {"Bob", 25}, {"Charlie", 35}
    // };
    // 
    // // Sort by age
    // std::sort(people.begin(), people.end(),
    //           [](const Person& a, const Person& b) {
    //               return a.age < b.age;
    //           });
    // 
    // std::cout << "Sorted by age: ";
    // for (const auto& p : people) {
    //     std::cout << p.name << "(" << p.age << ") ";
    // }
    // std::cout << std::endl;
    
    // --- partial_sort ---
    std::cout << "\n--- partial_sort (get top K) ---\n";
    // TODO: Get only the top 3 elements
    // std::vector<int> scores = {75, 92, 88, 95, 63, 78, 85, 91};
    // printVector("Scores", scores);
    // 
    // std::partial_sort(scores.begin(), scores.begin() + 3, scores.end(),
    //                   std::greater<int>());  // Top 3 descending
    // 
    // std::cout << "Top 3: ";
    // for (int i = 0; i < 3; ++i) std::cout << scores[i] << " ";
    // std::cout << std::endl;
    
    // --- nth_element ---
    std::cout << "\n--- nth_element (find median) ---\n";
    // TODO: Find median without full sort
    // std::vector<int> data = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    // size_t n = data.size() / 2;
    // 
    // std::nth_element(data.begin(), data.begin() + n, data.end());
    // std::cout << "Median: " << data[n] << std::endl;
    
    // --- is_sorted and is_sorted_until ---
    std::cout << "\n--- is_sorted ---\n";
    // TODO: Check if sorted
    // std::vector<int> sorted = {1, 2, 3, 4, 5};
    // std::vector<int> unsorted = {1, 3, 2, 4, 5};
    // 
    // std::cout << "sorted is sorted: " << std::is_sorted(sorted.begin(), sorted.end()) << std::endl;
    // std::cout << "unsorted is sorted: " << std::is_sorted(unsorted.begin(), unsorted.end()) << std::endl;
    // 
    // auto it = std::is_sorted_until(unsorted.begin(), unsorted.end());
    // std::cout << "unsorted is sorted until index: " << std::distance(unsorted.begin(), it) << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 4: Binary Search ==============

void demonstrateBinarySearch() {
    std::cout << "=== Task 4: Binary Search Algorithms ===\n";
    std::cout << "NOTE: Container MUST be sorted!\n\n";
    
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printVector("Sorted data", sorted);
    
    // --- binary_search ---
    std::cout << "\n--- binary_search ---\n";
    // TODO: Check if element exists
    // bool found5 = std::binary_search(sorted.begin(), sorted.end(), 5);
    // bool found15 = std::binary_search(sorted.begin(), sorted.end(), 15);
    // 
    // std::cout << "5 exists: " << (found5 ? "yes" : "no") << std::endl;
    // std::cout << "15 exists: " << (found15 ? "yes" : "no") << std::endl;
    
    // --- lower_bound and upper_bound ---
    std::cout << "\n--- lower_bound and upper_bound ---\n";
    // TODO: Find insertion points
    // auto lower = std::lower_bound(sorted.begin(), sorted.end(), 5);
    // auto upper = std::upper_bound(sorted.begin(), sorted.end(), 5);
    // 
    // std::cout << "lower_bound(5): index " << std::distance(sorted.begin(), lower)
    //           << ", value " << *lower << std::endl;
    // std::cout << "upper_bound(5): index " << std::distance(sorted.begin(), upper)
    //           << ", value " << *upper << std::endl;
    
    // TODO: With duplicates
    // std::vector<int> withDups = {1, 2, 2, 2, 3, 4, 4, 5};
    // printVector("With duplicates", withDups);
    // 
    // auto lo = std::lower_bound(withDups.begin(), withDups.end(), 2);
    // auto hi = std::upper_bound(withDups.begin(), withDups.end(), 2);
    // 
    // std::cout << "Range of 2s: index " << std::distance(withDups.begin(), lo)
    //           << " to " << std::distance(withDups.begin(), hi) << std::endl;
    // std::cout << "Count of 2s: " << std::distance(lo, hi) << std::endl;
    
    // --- equal_range ---
    std::cout << "\n--- equal_range ---\n";
    // TODO: Get both bounds at once
    // auto [lower2, upper2] = std::equal_range(withDups.begin(), withDups.end(), 4);
    // 
    // std::cout << "equal_range(4): [" << std::distance(withDups.begin(), lower2)
    //           << ", " << std::distance(withDups.begin(), upper2) << ")" << std::endl;
    
    std::cout << std::endl;
}

// ============== Bonus: Numeric Algorithms ==============

void demonstrateNumeric() {
    std::cout << "=== Bonus: Numeric Algorithms (<numeric>) ===\n";
    
    std::vector<int> nums = {1, 2, 3, 4, 5};
    printVector("Numbers", nums);
    
    // --- accumulate ---
    std::cout << "\n--- accumulate ---\n";
    // TODO: Sum of elements
    // int sum = std::accumulate(nums.begin(), nums.end(), 0);
    // std::cout << "Sum: " << sum << std::endl;
    
    // TODO: Product of elements
    // int product = std::accumulate(nums.begin(), nums.end(), 1, std::multiplies<int>());
    // std::cout << "Product: " << product << std::endl;
    
    // TODO: Custom accumulation (concatenate strings)
    // std::vector<std::string> words = {"Hello", " ", "World", "!"};
    // std::string sentence = std::accumulate(words.begin(), words.end(), std::string(""));
    // std::cout << "Concatenated: " << sentence << std::endl;
    
    // --- iota ---
    std::cout << "\n--- iota (fill with sequence) ---\n";
    // TODO: Fill with sequential values
    // std::vector<int> seq(10);
    // std::iota(seq.begin(), seq.end(), 1);  // 1, 2, 3, ..., 10
    // printVector("iota 1-10", seq);
    
    // --- inner_product ---
    std::cout << "\n--- inner_product (dot product) ---\n";
    // TODO: Dot product of two vectors
    // std::vector<int> a = {1, 2, 3};
    // std::vector<int> b = {4, 5, 6};
    // 
    // int dotProduct = std::inner_product(a.begin(), a.end(), b.begin(), 0);
    // std::cout << "Dot product: " << dotProduct << std::endl;  // 1*4 + 2*5 + 3*6 = 32
    
    // --- partial_sum ---
    std::cout << "\n--- partial_sum (running total) ---\n";
    // TODO: Calculate running sum
    // std::vector<int> data = {1, 2, 3, 4, 5};
    // std::vector<int> running;
    // 
    // std::partial_sum(data.begin(), data.end(), std::back_inserter(running));
    // printVector("Running sum", running);  // 1, 3, 6, 10, 15
    
    std::cout << std::endl;
}

// ============== Bonus: Partition and Heap ==============

void demonstrateAdvanced() {
    std::cout << "=== Bonus: Partition and Heap ===\n";
    
    // --- partition ---
    std::cout << "--- partition ---\n";
    // TODO: Partition into evens and odds
    // std::vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // 
    // auto pivot = std::partition(nums.begin(), nums.end(),
    //                             [](int n) { return n % 2 == 0; });
    // 
    // std::cout << "Evens: ";
    // for (auto it = nums.begin(); it != pivot; ++it) std::cout << *it << " ";
    // std::cout << "\nOdds: ";
    // for (auto it = pivot; it != nums.end(); ++it) std::cout << *it << " ";
    // std::cout << std::endl;
    
    // --- stable_partition (preserves relative order) ---
    std::cout << "\n--- stable_partition ---\n";
    // TODO: Same but preserve original order within groups
    // std::vector<int> nums2 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // 
    // std::stable_partition(nums2.begin(), nums2.end(),
    //                       [](int n) { return n % 2 == 0; });
    // printVector("Stable partitioned (evens first)", nums2);
    
    // --- min_element, max_element, minmax_element ---
    std::cout << "\n--- min/max elements ---\n";
    // TODO: Find min and max
    // std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6};
    // 
    // auto minIt = std::min_element(data.begin(), data.end());
    // auto maxIt = std::max_element(data.begin(), data.end());
    // auto [minIt2, maxIt2] = std::minmax_element(data.begin(), data.end());
    // 
    // std::cout << "Min: " << *minIt << " at index " << std::distance(data.begin(), minIt) << std::endl;
    // std::cout << "Max: " << *maxIt << " at index " << std::distance(data.begin(), maxIt) << std::endl;
    
    // --- reverse and rotate ---
    std::cout << "\n--- reverse and rotate ---\n";
    // TODO: Reverse a vector
    // std::vector<int> rev = {1, 2, 3, 4, 5};
    // std::reverse(rev.begin(), rev.end());
    // printVector("Reversed", rev);
    
    // TODO: Rotate elements
    // std::vector<int> rot = {1, 2, 3, 4, 5};
    // std::rotate(rot.begin(), rot.begin() + 2, rot.end());  // [3,4,5,1,2]
    // printVector("Rotated left by 2", rot);
    
    // --- unique (on sorted data) ---
    std::cout << "\n--- unique (remove consecutive duplicates) ---\n";
    // TODO: Remove consecutive duplicates
    // std::vector<int> dups = {1, 1, 2, 2, 2, 3, 3, 4};
    // auto it = std::unique(dups.begin(), dups.end());
    // dups.erase(it, dups.end());
    // printVector("After unique", dups);
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 70: STL Algorithms\n";
    std::cout << "======================\n\n";
    
    demonstrateNonModifying();
    demonstrateModifying();
    demonstrateSorting();
    demonstrateBinarySearch();
    demonstrateNumeric();
    demonstrateAdvanced();
    
    return 0;
}
