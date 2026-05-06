# Day 69: Iterators - Types and Usage

## Learning Objectives
- Understand iterator categories and their capabilities
- Master iterator operations and arithmetic
- Learn about iterator adaptors
- Use reverse and insert iterators effectively

## Concepts Covered
1. **Iterator Categories**
   - Input Iterator (read, single-pass)
   - Output Iterator (write, single-pass)
   - Forward Iterator (read/write, multi-pass)
   - Bidirectional Iterator (+ backward)
   - Random Access Iterator (+ arithmetic)

2. **Iterator Operations**
   - Increment/decrement (++, --)
   - Dereference (*, ->)
   - Comparison (==, !=, <, >)
   - Arithmetic (+, -, +=, -=)
   - Distance and advance

3. **Iterator Adaptors**
   - Reverse iterators (rbegin, rend)
   - Insert iterators (back_inserter, front_inserter, inserter)
   - Stream iterators (istream_iterator, ostream_iterator)
   - Move iterators

4. **Iterator Utilities**
   - std::begin() / std::end()
   - std::next() / std::prev()
   - std::advance()
   - std::distance()

## Tasks

### Task 1: Iterator Categories
Demonstrate capabilities of each iterator type:
- Show what operations each supports
- Understand why algorithms require specific categories

### Task 2: Basic Iterator Operations
Work with iterators:
- Traverse containers forward and backward
- Use iterator arithmetic
- Find elements and manipulate positions

### Task 3: Insert Iterators
Use insert iterators:
- back_inserter for push_back
- front_inserter for push_front
- inserter for arbitrary position

### Task 4: Stream Iterators
Use iterators with streams:
- Read from input stream
- Write to output stream
- Copy between streams and containers

## Bonus Challenges
1. Implement a custom iterator for a class
2. Use reverse iterators to process data backwards
3. Combine multiple iterator adaptors

## Common Mistakes to Avoid
- Dereferencing end() iterator (undefined behavior)
- Using invalidated iterators after container modification
- Assuming all iterators support arithmetic (+, -)
- Forgetting reverse iterator offset (rend points before first)

## Iterator Category Requirements
| Category         | Read | Write | Increment | Decrement | Random |
|------------------|------|-------|-----------|-----------|--------|
| Input            | ✓    |       | ✓         |           |        |
| Output           |      | ✓     | ✓         |           |        |
| Forward          | ✓    | ✓     | ✓         |           |        |
| Bidirectional    | ✓    | ✓     | ✓         | ✓         |        |
| Random Access    | ✓    | ✓     | ✓         | ✓         | ✓      |

## Container Iterator Types
- **vector, deque, array**: Random Access
- **list**: Bidirectional
- **forward_list**: Forward
- **set, map**: Bidirectional
- **unordered_set, unordered_map**: Forward
