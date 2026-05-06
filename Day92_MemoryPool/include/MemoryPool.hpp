#ifndef MEMORY_POOL_HPP
#define MEMORY_POOL_HPP

#include <cstddef>
#include <cstdint>
#include <vector>
#include <stdexcept>
#include <iostream>

// ============================================
// Fixed-Size Block Pool
// ============================================

class FixedBlockPool {
private:
    // TODO: Add member variables
    // - Pointer to the memory chunk
    // - Block size
    // - Total number of blocks
    // - Free list head pointer
    // - Count of free blocks
    
    std::vector<uint8_t> memory;     // Raw memory storage
    size_t blockSize;                 // Size of each block
    size_t numBlocks;                 // Total number of blocks
    void* freeListHead;               // Head of free list
    size_t freeCount;                 // Number of free blocks
    
    // Each free block stores pointer to next free block
    struct FreeBlock {
        FreeBlock* next;
    };
    
public:
    FixedBlockPool(size_t blockSize, size_t numBlocks) 
        : blockSize(std::max(blockSize, sizeof(FreeBlock*)))
        , numBlocks(numBlocks)
        , freeListHead(nullptr)
        , freeCount(numBlocks) 
    {
        // TODO: Initialize the pool
        // 1. Allocate memory for all blocks
        // 2. Initialize free list by linking all blocks
        // 
        // memory.resize(this->blockSize * numBlocks);
        // 
        // Build free list - each block points to the next
        // for (size_t i = 0; i < numBlocks; ++i) {
        //     FreeBlock* block = reinterpret_cast<FreeBlock*>(&memory[i * this->blockSize]);
        //     block->next = (i + 1 < numBlocks) 
        //         ? reinterpret_cast<FreeBlock*>(&memory[(i + 1) * this->blockSize])
        //         : nullptr;
        // }
        // freeListHead = reinterpret_cast<void*>(&memory[0]);
    }
    
    void* allocate() {
        // TODO: Allocate a block from the pool
        // 1. Check if pool is exhausted
        // 2. Get block from free list head
        // 3. Update free list head to next block
        // 4. Decrement free count
        // 5. Return the block
        
        return nullptr; // Placeholder
    }
    
    void deallocate(void* ptr) {
        // TODO: Return a block to the pool
        // 1. Validate pointer (optional: check if in range)
        // 2. Add block to front of free list
        // 3. Increment free count
        
        if (ptr == nullptr) return;
        
        // Cast to FreeBlock and link to current head
        // FreeBlock* block = static_cast<FreeBlock*>(ptr);
        // block->next = static_cast<FreeBlock*>(freeListHead);
        // freeListHead = block;
        // ++freeCount;
    }
    
    // Statistics
    size_t getFreeCount() const { return freeCount; }
    size_t getUsedCount() const { return numBlocks - freeCount; }
    size_t getCapacity() const { return numBlocks; }
    size_t getBlockSize() const { return blockSize; }
    size_t getTotalMemory() const { return blockSize * numBlocks; }
    
    bool isEmpty() const { return freeCount == 0; }
    bool isFull() const { return freeCount == numBlocks; }
};

// ============================================
// Typed Object Pool (Template)
// ============================================

template<typename T>
class ObjectPool {
private:
    FixedBlockPool pool;
    size_t activeObjects;
    size_t peakUsage;
    size_t totalAllocations;
    
public:
    explicit ObjectPool(size_t capacity) 
        : pool(sizeof(T), capacity)
        , activeObjects(0)
        , peakUsage(0)
        , totalAllocations(0) 
    {
        // TODO: Initialize the pool
        // The FixedBlockPool constructor handles memory allocation
    }
    
    template<typename... Args>
    T* acquire(Args&&... args) {
        // TODO: Acquire an object from the pool
        // 1. Allocate raw memory from pool
        // 2. Construct object in place using placement new
        // 3. Update statistics
        // 4. Return pointer to object
        
        // void* mem = pool.allocate();
        // if (mem == nullptr) {
        //     throw std::bad_alloc();
        // }
        // 
        // T* obj = new (mem) T(std::forward<Args>(args)...);
        // ++activeObjects;
        // ++totalAllocations;
        // peakUsage = std::max(peakUsage, activeObjects);
        // return obj;
        
        return nullptr; // Placeholder
    }
    
    void release(T* obj) {
        // TODO: Release an object back to the pool
        // 1. Call destructor explicitly
        // 2. Return memory to pool
        // 3. Update statistics
        
        if (obj == nullptr) return;
        
        // obj->~T();  // Call destructor
        // pool.deallocate(obj);
        // --activeObjects;
    }
    
    // Statistics
    size_t getActiveCount() const { return activeObjects; }
    size_t getPeakUsage() const { return peakUsage; }
    size_t getTotalAllocations() const { return totalAllocations; }
    size_t getCapacity() const { return pool.getCapacity(); }
};

// ============================================
// Stack/Linear Allocator
// ============================================

class StackAllocator {
private:
    std::vector<uint8_t> memory;
    size_t offset;      // Current allocation position
    size_t capacity;
    
public:
    // Marker for bulk deallocation
    using Marker = size_t;
    
    explicit StackAllocator(size_t size) 
        : memory(size), offset(0), capacity(size) {}
    
    void* allocate(size_t size, size_t alignment = alignof(std::max_align_t)) {
        // TODO: Allocate memory with alignment
        // 1. Calculate aligned offset
        // 2. Check if enough space
        // 3. Update offset
        // 4. Return pointer
        
        // Align the current offset
        // size_t alignedOffset = (offset + alignment - 1) & ~(alignment - 1);
        // 
        // if (alignedOffset + size > capacity) {
        //     return nullptr;  // Out of memory
        // }
        // 
        // void* ptr = &memory[alignedOffset];
        // offset = alignedOffset + size;
        // return ptr;
        
        (void)alignment; // Suppress unused warning
        (void)size;
        return nullptr; // Placeholder
    }
    
    Marker getMarker() const {
        // TODO: Return current position as marker
        return offset;
    }
    
    void freeToMarker(Marker marker) {
        // TODO: Reset allocation to marker position
        // Validates marker is within bounds
        
        // if (marker <= offset) {
        //     offset = marker;
        // }
    }
    
    void reset() {
        // TODO: Reset allocator to initial state
        offset = 0;
    }
    
    size_t getUsedMemory() const { return offset; }
    size_t getFreeMemory() const { return capacity - offset; }
    size_t getCapacity() const { return capacity; }
};

#endif // MEMORY_POOL_HPP
