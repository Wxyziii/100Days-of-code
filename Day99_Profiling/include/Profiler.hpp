#ifndef PROFILER_HPP
#define PROFILER_HPP

#include <chrono>
#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <mutex>
#include <atomic>
#include <cmath>

// ============================================
// High-Precision Timer
// ============================================

class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::nanoseconds;
    
private:
    TimePoint startTime;
    TimePoint endTime;
    bool running = false;
    
public:
    void start() {
        startTime = Clock::now();
        running = true;
    }
    
    void stop() {
        endTime = Clock::now();
        running = false;
    }
    
    double elapsedNanoseconds() const {
        auto end = running ? Clock::now() : endTime;
        return static_cast<double>(
            std::chrono::duration_cast<Duration>(end - startTime).count());
    }
    
    double elapsedMicroseconds() const {
        return elapsedNanoseconds() / 1000.0;
    }
    
    double elapsedMilliseconds() const {
        return elapsedNanoseconds() / 1000000.0;
    }
    
    double elapsedSeconds() const {
        return elapsedNanoseconds() / 1000000000.0;
    }
};

// ============================================
// Scoped Timer (RAII)
// ============================================

class ScopedTimer {
private:
    std::string name;
    Timer timer;
    std::function<void(const std::string&, double)> callback;
    
public:
    explicit ScopedTimer(const std::string& name, 
                         std::function<void(const std::string&, double)> cb = nullptr)
        : name(name), callback(cb) {
        timer.start();
    }
    
    ~ScopedTimer() {
        timer.stop();
        double ms = timer.elapsedMilliseconds();
        if (callback) {
            callback(name, ms);
        } else {
            std::cout << "[" << name << "] " << std::fixed 
                      << std::setprecision(3) << ms << " ms\n";
        }
    }
};

// ============================================
// Profile Section Statistics
// ============================================

struct ProfileStats {
    std::string name;
    std::vector<double> times;  // in milliseconds
    size_t callCount = 0;
    
    void addTime(double ms) {
        times.push_back(ms);
        ++callCount;
    }
    
    double total() const {
        return std::accumulate(times.begin(), times.end(), 0.0);
    }
    
    double average() const {
        return times.empty() ? 0.0 : total() / times.size();
    }
    
    double min() const {
        return times.empty() ? 0.0 : *std::min_element(times.begin(), times.end());
    }
    
    double max() const {
        return times.empty() ? 0.0 : *std::max_element(times.begin(), times.end());
    }
    
    double stddev() const {
        if (times.size() < 2) return 0.0;
        double avg = average();
        double sumSq = 0.0;
        for (double t : times) {
            sumSq += (t - avg) * (t - avg);
        }
        return std::sqrt(sumSq / (times.size() - 1));
    }
};

// ============================================
// Global Profiler
// ============================================

class Profiler {
private:
    std::map<std::string, ProfileStats> sections;
    std::mutex mutex;
    
    Profiler() = default;
    
public:
    static Profiler& instance() {
        static Profiler profiler;
        return profiler;
    }
    
    void record(const std::string& name, double milliseconds) {
        std::lock_guard<std::mutex> lock(mutex);
        if (sections.find(name) == sections.end()) {
            sections[name].name = name;
        }
        sections[name].addTime(milliseconds);
    }
    
    void clear() {
        std::lock_guard<std::mutex> lock(mutex);
        sections.clear();
    }
    
    void report() const {
        std::cout << "\n=== Profiler Report ===\n\n";
        std::cout << std::left 
                  << std::setw(25) << "Section"
                  << std::setw(10) << "Calls"
                  << std::setw(12) << "Total(ms)"
                  << std::setw(12) << "Avg(ms)"
                  << std::setw(12) << "Min(ms)"
                  << std::setw(12) << "Max(ms)"
                  << "\n";
        std::cout << std::string(83, '-') << "\n";
        
        for (const auto& [name, stats] : sections) {
            std::cout << std::left << std::setw(25) << name
                      << std::setw(10) << stats.callCount
                      << std::fixed << std::setprecision(3)
                      << std::setw(12) << stats.total()
                      << std::setw(12) << stats.average()
                      << std::setw(12) << stats.min()
                      << std::setw(12) << stats.max()
                      << "\n";
        }
    }
    
    const std::map<std::string, ProfileStats>& getSections() const {
        return sections;
    }
};

// Convenience macro for profiling
#define PROFILE_SCOPE(name) \
    ScopedTimer _timer_##__LINE__(name, \
        [](const std::string& n, double ms) { \
            Profiler::instance().record(n, ms); \
        })

#define PROFILE_FUNCTION() PROFILE_SCOPE(__func__)

// ============================================
// Memory Tracker
// ============================================

class MemoryTracker {
private:
    std::atomic<size_t> currentBytes{0};
    std::atomic<size_t> peakBytes{0};
    std::atomic<size_t> totalAllocations{0};
    std::atomic<size_t> totalDeallocations{0};
    std::atomic<size_t> totalBytesAllocated{0};
    
    MemoryTracker() = default;
    
public:
    static MemoryTracker& instance() {
        static MemoryTracker tracker;
        return tracker;
    }
    
    void recordAllocation(size_t bytes) {
        currentBytes += bytes;
        totalBytesAllocated += bytes;
        ++totalAllocations;
        
        size_t current = currentBytes.load();
        size_t peak = peakBytes.load();
        while (current > peak && !peakBytes.compare_exchange_weak(peak, current)) {
            peak = peakBytes.load();
        }
    }
    
    void recordDeallocation(size_t bytes) {
        currentBytes -= bytes;
        ++totalDeallocations;
    }
    
    void report() const {
        std::cout << "\n=== Memory Report ===\n\n";
        std::cout << "Total allocations:    " << totalAllocations << "\n";
        std::cout << "Total deallocations:  " << totalDeallocations << "\n";
        std::cout << "Total bytes allocated:" << totalBytesAllocated << "\n";
        std::cout << "Peak memory usage:    " << peakBytes << " bytes\n";
        std::cout << "Current memory:       " << currentBytes << " bytes\n";
        
        if (currentBytes > 0) {
            std::cout << "WARNING: Potential memory leak detected!\n";
        }
    }
    
    void reset() {
        currentBytes = 0;
        peakBytes = 0;
        totalAllocations = 0;
        totalDeallocations = 0;
        totalBytesAllocated = 0;
    }
    
    size_t getCurrentBytes() const { return currentBytes; }
    size_t getPeakBytes() const { return peakBytes; }
};

// ============================================
// Benchmark Utilities
// ============================================

template<typename Func>
double benchmark(Func&& func, int iterations = 1) {
    Timer timer;
    
    // Warmup
    func();
    
    // Measure
    timer.start();
    for (int i = 0; i < iterations; ++i) {
        func();
    }
    timer.stop();
    
    return timer.elapsedMilliseconds() / iterations;
}

template<typename Func>
ProfileStats benchmarkWithStats(Func&& func, int iterations = 10) {
    ProfileStats stats;
    
    // Warmup
    func();
    
    // Measure each iteration
    for (int i = 0; i < iterations; ++i) {
        Timer timer;
        timer.start();
        func();
        timer.stop();
        stats.addTime(timer.elapsedMilliseconds());
    }
    
    return stats;
}

// Prevent compiler from optimizing away a value
template<typename T>
void doNotOptimize(T const& value) {
    asm volatile("" : : "r,m"(value) : "memory");
}

// Memory barrier to prevent reordering
inline void memoryBarrier() {
    asm volatile("" ::: "memory");
}

#endif // PROFILER_HPP
