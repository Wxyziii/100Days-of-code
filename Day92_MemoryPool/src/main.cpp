/**
 * Day 92: Memory Pool Allocator
 * 
 * Memory pools pre-allocate a chunk of memory and manage it internally,
 * avoiding the overhead of frequent calls to new/delete. This is especially
 * useful for:
 * - Game engines (particle systems, entities)
 * - Network servers (connection objects, packets)
 * - Real-time systems (predictable allocation time)
 */

#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include "MemoryPool.hpp"

// Test object for benchmarking
struct GameObject {
    int id;
    float x, y, z;
    float velocity[3];
    char name[32];
    
    GameObject() : id(0), x(0), y(0), z(0), velocity{0,0,0}, name{0} {}
    GameObject(int i) : id(i), x(0), y(0), z(0), velocity{0,0,0}, name{0} {}
};

// ============================================
// Demo: Fixed-Size Block Pool
// ============================================
void demoFixedBlockPool() {
    std::cout << "\n=== Fixed-Size Block Pool Demo ===\n\n";
    
    const size_t BLOCK_SIZE = 64;
    const size_t NUM_BLOCKS = 16;
    
    // TODO: Create a fixed-size block pool
    FixedBlockPool pool(BLOCK_SIZE, NUM_BLOCKS);
    
    std::cout << "Pool created:\n";
    std::cout << "  Block size: " << pool.getBlockSize() << " bytes\n";
    std::cout << "  Capacity: " << pool.getCapacity() << " blocks\n";
    std::cout << "  Total memory: " << pool.getTotalMemory() << " bytes\n";
    std::cout << "  Free blocks: " << pool.getFreeCount() << "\n\n";
    
    // TODO: Allocate several blocks
    std::cout << "Allocating blocks...\n";
    std::vector<void*> allocations;
    
    for (int i = 0; i < 5; ++i) {
        void* ptr = pool.allocate();
        if (ptr) {
            allocations.push_back(ptr);
            std::cout << "  Allocated block " << i << " at: " << ptr << "\n";
        } else {
            std::cout << "  Allocation failed!\n";
        }
    }
    
    std::cout << "\nFree blocks after allocation: " << pool.getFreeCount() << "\n";
    
    // TODO: Deallocate some blocks
    std::cout << "\nDeallocating first 2 blocks...\n";
    if (allocations.size() >= 2) {
        pool.deallocate(allocations[0]);
        pool.deallocate(allocations[1]);
        allocations.erase(allocations.begin(), allocations.begin() + 2);
    }
    
    std::cout << "Free blocks after deallocation: " << pool.getFreeCount() << "\n";
    
    // TODO: Test pool exhaustion
    std::cout << "\nTrying to exhaust pool...\n";
    // Keep allocating until pool is empty
    // int count = 0;
    // while (void* p = pool.allocate()) {
    //     ++count;
    // }
    // std::cout << "Allocated " << count << " more blocks before exhaustion\n";
}

// ============================================
// Demo: Object Pool
// ============================================
void demoObjectPool() {
    std::cout << "\n=== Object Pool Demo ===\n\n";
    
    // TODO: Create an object pool for GameObjects
    const size_t CAPACITY = 100;
    ObjectPool<GameObject> pool(CAPACITY);
    
    std::cout << "Object pool created:\n";
    std::cout << "  Capacity: " << pool.getCapacity() << "\n";
    std::cout << "  Object size: " << sizeof(GameObject) << " bytes\n\n";
    
    // TODO: Acquire objects from pool
    std::cout << "Acquiring objects...\n";
    std::vector<GameObject*> objects;
    
    for (int i = 0; i < 10; ++i) {
        // GameObject* obj = pool.acquire(i);
        // objects.push_back(obj);
        // std::cout << "  Acquired object with id: " << obj->id << "\n";
    }
    
    std::cout << "\nPool statistics:\n";
    std::cout << "  Active objects: " << pool.getActiveCount() << "\n";
    std::cout << "  Peak usage: " << pool.getPeakUsage() << "\n";
    std::cout << "  Total allocations: " << pool.getTotalAllocations() << "\n";
    
    // TODO: Release some objects back to pool
    std::cout << "\nReleasing 5 objects...\n";
    // for (int i = 0; i < 5 && !objects.empty(); ++i) {
    //     pool.release(objects.back());
    //     objects.pop_back();
    // }
    
    std::cout << "Active objects after release: " << pool.getActiveCount() << "\n";
    
    // TODO: Acquire with constructor arguments
    std::cout << "\nAcquiring new object with id 999...\n";
    // GameObject* special = pool.acquire(999);
    // std::cout << "New object id: " << special->id << "\n";
}

// ============================================
// Demo: Stack Allocator
// ============================================
void demoStackAllocator() {
    std::cout << "\n=== Stack Allocator Demo ===\n\n";
    
    // TODO: Create a stack allocator
    StackAllocator stack(1024);
    
    std::cout << "Stack allocator created:\n";
    std::cout << "  Capacity: " << stack.getCapacity() << " bytes\n";
    std::cout << "  Used: " << stack.getUsedMemory() << " bytes\n\n";
    
    // TODO: Allocate memory for different types
    std::cout << "Allocating memory...\n";
    
    // Allocate an array of ints
    // int* ints = static_cast<int*>(stack.allocate(10 * sizeof(int)));
    // std::cout << "  Allocated 10 ints at: " << ints << "\n";
    // std::cout << "  Used memory: " << stack.getUsedMemory() << "\n";
    
    // Get marker before next allocation
    // auto marker = stack.getMarker();
    // std::cout << "\n  Saved marker at: " << marker << "\n";
    
    // More allocations
    // double* doubles = static_cast<double*>(stack.allocate(5 * sizeof(double)));
    // char* str = static_cast<char*>(stack.allocate(100));
    // std::cout << "  Allocated 5 doubles and 100 chars\n";
    // std::cout << "  Used memory: " << stack.getUsedMemory() << "\n";
    
    // TODO: Free back to marker (bulk deallocation)
    // std::cout << "\nFreeing to marker...\n";
    // stack.freeToMarker(marker);
    // std::cout << "  Used memory after free: " << stack.getUsedMemory() << "\n";
    
    // TODO: Reset entire allocator
    // std::cout << "\nResetting allocator...\n";
    // stack.reset();
    // std::cout << "  Used memory after reset: " << stack.getUsedMemory() << "\n";
}

// ============================================
// Performance Benchmark
// ============================================
void benchmarkAllocation() {
    std::cout << "\n=== Allocation Performance Benchmark ===\n\n";
    
    const int NUM_OPERATIONS = 100000;
    const int MAX_ACTIVE = 1000;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);
    
    // TODO: Benchmark standard new/delete
    std::cout << "Benchmarking " << NUM_OPERATIONS << " alloc/dealloc operations...\n\n";
    
    {
        std::vector<GameObject*> ptrs;
        ptrs.reserve(MAX_ACTIVE);
        
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < NUM_OPERATIONS; ++i) {
            if (ptrs.size() < MAX_ACTIVE && (ptrs.empty() || dis(gen))) {
                ptrs.push_back(new GameObject(i));
            } else if (!ptrs.empty()) {
                delete ptrs.back();
                ptrs.pop_back();
            }
        }
        
        // Cleanup
        for (auto p : ptrs) delete p;
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "Standard new/delete: " << duration.count() / 1000.0 << " ms\n";
    }
    
    // TODO: Benchmark object pool
    {
        ObjectPool<GameObject> pool(MAX_ACTIVE + 100);
        std::vector<GameObject*> ptrs;
        ptrs.reserve(MAX_ACTIVE);
        
        auto start = std::chrono::high_resolution_clock::now();
        
        // TODO: Implement pool benchmark
        // Similar loop but using pool.acquire() and pool.release()
        
        for (int i = 0; i < NUM_OPERATIONS; ++i) {
            // if (ptrs.size() < MAX_ACTIVE && (ptrs.empty() || dis(gen))) {
            //     ptrs.push_back(pool.acquire(i));
            // } else if (!ptrs.empty()) {
            //     pool.release(ptrs.back());
            //     ptrs.pop_back();
            // }
        }
        
        // Cleanup
        // for (auto p : ptrs) pool.release(p);
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        std::cout << "Memory Pool: " << duration.count() / 1000.0 << " ms\n";
    }
    
    std::cout << "\n(TODO: Implement pool benchmark for comparison)\n";
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 92: Memory Pool Allocator\n";
    std::cout << "========================================\n";
    
    demoFixedBlockPool();
    demoObjectPool();
    demoStackAllocator();
    benchmarkAllocation();
    
    std::cout << "\n========================================\n";
    std::cout << "   Memory Pool Benefits:\n";
    std::cout << "   - Faster allocation/deallocation\n";
    std::cout << "   - Reduced fragmentation\n";
    std::cout << "   - Predictable performance\n";
    std::cout << "   - Cache-friendly memory layout\n";
    std::cout << "========================================\n";
    
    return 0;
}
