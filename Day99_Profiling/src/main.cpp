/**
 * Day 99: Code Profiling & Optimization
 * 
 * This program demonstrates profiling and optimization techniques:
 * - Timing code execution
 * - Comparing algorithm performance
 * - Memory tracking
 * - Optimization strategies
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <cstring>
#include "Profiler.hpp"

// ============================================
// Sorting Algorithms for Comparison
// ============================================

void bubbleSort(std::vector<int>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n - 1; ++i) {
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void insertionSort(std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        int key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1] > key) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

void quickSort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; ++j) {
            if (arr[j] < pivot) {
                ++i;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ============================================
// Demo: Basic Timing
// ============================================
void demoBasicTiming() {
    std::cout << "\n=== Basic Timing Demo ===\n\n";
    
    // Manual timing
    Timer timer;
    
    timer.start();
    // Simulate work
    volatile int sum = 0;
    for (int i = 0; i < 1000000; ++i) {
        sum += i;
    }
    timer.stop();
    
    std::cout << "Manual timing:\n";
    std::cout << "  Elapsed: " << timer.elapsedMilliseconds() << " ms\n";
    std::cout << "  Elapsed: " << timer.elapsedMicroseconds() << " us\n\n";
    
    // Scoped timing
    std::cout << "Scoped timing:\n";
    {
        ScopedTimer scoped("Inner work");
        volatile int x = 0;
        for (int i = 0; i < 500000; ++i) {
            x += i * 2;
        }
    }
}

// ============================================
// Demo: Algorithm Comparison
// ============================================
void demoAlgorithmComparison() {
    std::cout << "\n=== Algorithm Comparison Demo ===\n\n";
    
    const int SIZE = 5000;
    const int RUNS = 3;
    
    // Generate random data
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10000);
    
    std::vector<int> original(SIZE);
    for (int& x : original) {
        x = dis(gen);
    }
    
    std::cout << "Sorting " << SIZE << " elements (" << RUNS << " runs each):\n\n";
    
    // Bubble Sort
    {
        for (int r = 0; r < RUNS; ++r) {
            std::vector<int> data = original;
            PROFILE_SCOPE("BubbleSort");
            bubbleSort(data);
        }
    }
    
    // Insertion Sort
    {
        for (int r = 0; r < RUNS; ++r) {
            std::vector<int> data = original;
            PROFILE_SCOPE("InsertionSort");
            insertionSort(data);
        }
    }
    
    // Quick Sort
    {
        for (int r = 0; r < RUNS; ++r) {
            std::vector<int> data = original;
            PROFILE_SCOPE("QuickSort");
            quickSort(data, 0, static_cast<int>(data.size()) - 1);
        }
    }
    
    // std::sort
    {
        for (int r = 0; r < RUNS; ++r) {
            std::vector<int> data = original;
            PROFILE_SCOPE("std::sort");
            std::sort(data.begin(), data.end());
        }
    }
    
    Profiler::instance().report();
    Profiler::instance().clear();
}

// ============================================
// Demo: Cache Optimization
// ============================================
void demoCacheOptimization() {
    std::cout << "\n=== Cache Optimization Demo ===\n\n";
    
    const int ROWS = 1000;
    const int COLS = 1000;
    const int ITERATIONS = 5;
    
    std::vector<std::vector<int>> matrix(ROWS, std::vector<int>(COLS, 1));
    
    // Row-major access (cache-friendly)
    {
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            PROFILE_SCOPE("Row-major (cache-friendly)");
            volatile long long sum = 0;
            for (int i = 0; i < ROWS; ++i) {
                for (int j = 0; j < COLS; ++j) {
                    sum += matrix[i][j];
                }
            }
        }
    }
    
    // Column-major access (cache-unfriendly)
    {
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            PROFILE_SCOPE("Column-major (cache-unfriendly)");
            volatile long long sum = 0;
            for (int j = 0; j < COLS; ++j) {
                for (int i = 0; i < ROWS; ++i) {
                    sum += matrix[i][j];
                }
            }
        }
    }
    
    Profiler::instance().report();
    Profiler::instance().clear();
    
    std::cout << "\nRow-major access is faster because it accesses\n";
    std::cout << "contiguous memory, which is cache-friendly.\n";
}

// ============================================
// Demo: Copy Optimization
// ============================================
void demoCopyOptimization() {
    std::cout << "\n=== Copy Optimization Demo ===\n\n";
    
    const int SIZE = 100000;
    const int ITERATIONS = 100;
    
    std::vector<int> source(SIZE);
    std::iota(source.begin(), source.end(), 0);
    
    // Copy with loop
    {
        PROFILE_SCOPE("Loop copy");
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            std::vector<int> dest(SIZE);
            for (size_t i = 0; i < source.size(); ++i) {
                dest[i] = source[i];
            }
        }
    }
    
    // Copy with std::copy
    {
        PROFILE_SCOPE("std::copy");
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            std::vector<int> dest(SIZE);
            std::copy(source.begin(), source.end(), dest.begin());
        }
    }
    
    // Copy constructor
    {
        PROFILE_SCOPE("Copy constructor");
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            std::vector<int> dest(source);
            (void)dest;
        }
    }
    
    // memcpy (for POD types)
    {
        PROFILE_SCOPE("memcpy");
        for (int iter = 0; iter < ITERATIONS; ++iter) {
            std::vector<int> dest(SIZE);
            std::memcpy(dest.data(), source.data(), SIZE * sizeof(int));
        }
    }
    
    Profiler::instance().report();
    Profiler::instance().clear();
}

// ============================================
// Demo: Memory Tracking
// ============================================
void demoMemoryTracking() {
    std::cout << "\n=== Memory Tracking Demo ===\n\n";
    
    // Manual tracking demonstration
    MemoryTracker& tracker = MemoryTracker::instance();
    tracker.reset();
    
    std::cout << "Simulating allocations (manual tracking):\n\n";
    
    // Simulate allocations
    tracker.recordAllocation(1024);  // 1 KB
    std::cout << "  Allocated 1 KB\n";
    
    tracker.recordAllocation(2048);  // 2 KB
    std::cout << "  Allocated 2 KB\n";
    
    tracker.recordAllocation(4096);  // 4 KB
    std::cout << "  Allocated 4 KB\n";
    
    tracker.recordDeallocation(1024);
    std::cout << "  Freed 1 KB\n";
    
    tracker.recordDeallocation(2048);
    std::cout << "  Freed 2 KB\n";
    
    tracker.recordDeallocation(4096);
    std::cout << "  Freed 4 KB\n";
    
    tracker.report();
}

// ============================================
// Demo: Benchmark Utility
// ============================================
void demoBenchmarkUtility() {
    std::cout << "\n=== Benchmark Utility Demo ===\n\n";
    
    // Benchmark a function
    auto testFunc = []() {
        std::vector<int> v(10000);
        std::iota(v.begin(), v.end(), 0);
        std::sort(v.begin(), v.end(), std::greater<int>());
    };
    
    double avgTime = benchmark(testFunc, 10);
    std::cout << "Average time for sorting 10000 elements: " 
              << std::fixed << std::setprecision(3) << avgTime << " ms\n\n";
    
    // Benchmark with statistics
    ProfileStats stats = benchmarkWithStats(testFunc, 20);
    
    std::cout << "Statistics (20 runs):\n";
    std::cout << "  Average: " << stats.average() << " ms\n";
    std::cout << "  Std Dev: " << stats.stddev() << " ms\n";
    std::cout << "  Min:     " << stats.min() << " ms\n";
    std::cout << "  Max:     " << stats.max() << " ms\n";
}

// ============================================
// Demo: Optimization Tips
// ============================================
void demoOptimizationTips() {
    std::cout << "\n=== Optimization Tips ===\n\n";
    
    std::cout << "1. MEASURE FIRST\n";
    std::cout << "   - Profile before optimizing\n";
    std::cout << "   - Focus on hot paths (90/10 rule)\n\n";
    
    std::cout << "2. ALGORITHM CHOICE\n";
    std::cout << "   - O(n log n) beats O(n²) for large n\n";
    std::cout << "   - Right data structure matters\n\n";
    
    std::cout << "3. MEMORY ACCESS\n";
    std::cout << "   - Sequential access is fastest\n";
    std::cout << "   - Avoid pointer chasing\n";
    std::cout << "   - Keep data compact\n\n";
    
    std::cout << "4. AVOID COPIES\n";
    std::cout << "   - Use references and move semantics\n";
    std::cout << "   - Reserve vector capacity\n";
    std::cout << "   - Return by value (RVO)\n\n";
    
    std::cout << "5. COMPILER OPTIMIZATION\n";
    std::cout << "   - Use -O2 or -O3 for release\n";
    std::cout << "   - Enable LTO for link-time opt\n";
    std::cout << "   - Use constexpr where possible\n\n";
    
    std::cout << "6. COMMON PITFALLS\n";
    std::cout << "   - Virtual function calls in loops\n";
    std::cout << "   - Excessive dynamic allocation\n";
    std::cout << "   - Branch misprediction\n";
    std::cout << "   - False sharing in multithreaded code\n";
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 99: Code Profiling & Optimization\n";
    std::cout << "========================================\n";
    
    demoBasicTiming();
    demoAlgorithmComparison();
    demoCacheOptimization();
    demoCopyOptimization();
    demoMemoryTracking();
    demoBenchmarkUtility();
    demoOptimizationTips();
    
    std::cout << "\n========================================\n";
    std::cout << "   Profiling Best Practices:\n";
    std::cout << "   - Measure, don't guess\n";
    std::cout << "   - Profile release builds\n";
    std::cout << "   - Use representative data\n";
    std::cout << "   - Consider cache effects\n";
    std::cout << "========================================\n";
    
    return 0;
}
