# Day 92: Memory Pool Allocator

## Learning Objectives
- Understand custom memory allocation strategies
- Learn memory pool/arena allocation patterns
- Practice efficient memory management techniques
- Understand fragmentation and how pools avoid it
- Implement a reusable memory allocator

## Concepts Covered
- Memory pools and arenas
- Fixed-size block allocation
- Free list management
- Memory alignment
- Allocation performance vs general-purpose allocators
- Object pooling patterns
- RAII for memory management

## Tasks

### Task 1: Fixed-Size Block Pool
Create a memory pool for fixed-size blocks:
- Pre-allocate a chunk of memory
- Divide into equal-sized blocks
- Maintain a free list of available blocks
- Implement allocate() and deallocate()

### Task 2: Object Pool
Implement an object pool for a specific type:
- Template class that manages object instances
- Acquire/release objects without new/delete overhead
- Track active vs available objects
- Implement statistics (allocations, peak usage)

### Task 3: Stack Allocator
Create a simple stack/linear allocator:
- Allocate sequentially from a buffer
- Support markers for bulk deallocation
- Reset to reclaim all memory
- No individual deallocation

### Task 4: Memory Pool Benchmark
Compare performance against new/delete:
- Allocate/deallocate many small objects
- Measure time for pool vs standard allocation
- Test with different object sizes

## Bonus Challenges
1. Add thread-safety with mutex
2. Implement growing pools that request more memory when full
3. Add memory alignment support for different types
4. Create a debug mode that detects double-free and leaks

## Common Mistakes to Avoid
- Forgetting to handle pool exhaustion
- Not considering memory alignment requirements
- Memory leaks when pool is destroyed with active allocations
- Using deallocated memory (dangling pointers)
- Not handling edge cases (zero-size, null pointer free)

## Expected Output
```
=== Fixed-Size Pool Demo ===
Pool created: 1024 bytes, block size: 32, capacity: 32 blocks
Allocated block at: 0x7ffd...
Allocated block at: 0x7ffd...
Free blocks: 30
Deallocated first block
Free blocks: 31

=== Performance Comparison ===
Standard new/delete (10000 ops): 15.3 ms
Memory Pool (10000 ops): 2.1 ms
Speedup: 7.3x
```
