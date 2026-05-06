# Day 68: std::array, std::pair & std::tuple

## Learning Objectives
- Understand fixed-size arrays with std::array
- Master std::pair for two-element groupings
- Learn std::tuple for heterogeneous collections
- Use structured bindings (C++17) effectively

## Concepts Covered
1. **std::array**
   - Fixed-size array with STL interface
   - Size known at compile time
   - No overhead vs C array
   - Bounds checking with at()

2. **std::pair**
   - Two elements of different types
   - Access via .first and .second
   - Commonly used in maps
   - make_pair() utility

3. **std::tuple**
   - Any number of elements
   - Access via std::get<N>()
   - Structured bindings (C++17)
   - tie() for unpacking

4. **Structured Bindings (C++17)**
   - `auto [a, b] = pair;`
   - `auto [x, y, z] = tuple;`
   - Works with arrays too

## Tasks

### Task 1: std::array Basics
Work with fixed-size arrays:
- Create and initialize arrays
- Use STL algorithms with arrays
- Compare with C-style arrays
- Pass arrays to functions

### Task 2: std::pair Usage
Use pairs in practical scenarios:
- Return multiple values from function
- Work with map's value_type
- Compare and sort pairs

### Task 3: std::tuple Operations
Work with tuples:
- Create tuples of different types
- Access elements with get<>
- Unpack with tie() and structured bindings
- Return multiple values

### Task 4: Structured Bindings
Practice C++17 structured bindings:
- With pairs
- With tuples
- With arrays
- With structs

## Bonus Challenges
1. Implement a function returning error code and message as pair
2. Create a student record system using tuples
3. Compare std::array performance with C arrays

## Common Mistakes to Avoid
- Forgetting std::array size is part of the type
- Using wrong index with std::get<> (compile error)
- Not using structured bindings when available (verbose code)
- Confusing tuple element order

## When to Use
### std::array
✅ Fixed-size collections  
✅ Need STL compatibility  
✅ Stack allocation preferred  
✅ Passing arrays to functions cleanly

### std::pair
✅ Two related values  
✅ Map key-value pairs  
✅ Function returning two values

### std::tuple
✅ Multiple (>2) related values  
✅ Heterogeneous data grouping  
✅ Function returning multiple values  
✅ Temporary data structures
