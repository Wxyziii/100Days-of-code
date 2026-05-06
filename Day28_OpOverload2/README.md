# Day 28: Operator Overloading Advanced (<<, [], ())

## Learning Objectives
By the end of this day, you will:
- Overload the stream insertion operator (<<)
- Overload the subscript operator ([])
- Overload the function call operator (())
- Understand when to use friend functions
- Create functors (function objects)

## Concepts

### Stream Insertion Operator (<<)
Used for printing objects with `std::cout`:

```cpp
class Point {
    int x, y;
public:
    Point(int x, int y) : x(x), y(y) {}
    
    // Must be friend to access private members
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;  // Return stream for chaining
    }
};

// Usage
Point p(3, 4);
std::cout << "Point: " << p << std::endl;  // Output: Point: (3, 4)
```

### Subscript Operator ([])
Used for array-like access:

```cpp
class SafeArray {
    int data[10];
public:
    // Non-const version (can modify)
    int& operator[](int index) {
        if (index < 0 || index >= 10) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
    
    // Const version (read-only)
    const int& operator[](int index) const {
        if (index < 0 || index >= 10) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }
};

// Usage
SafeArray arr;
arr[0] = 42;           // Uses non-const version
std::cout << arr[0];   // Uses const version
```

### Function Call Operator (())
Makes objects callable like functions (functors):

```cpp
class Multiplier {
    int factor;
public:
    Multiplier(int f) : factor(f) {}
    
    int operator()(int value) const {
        return value * factor;
    }
};

// Usage
Multiplier times3(3);
int result = times3(10);  // result = 30
```

### Why Functors?
- Can store state (unlike regular functions)
- Can be used with STL algorithms
- More flexible than function pointers
- Can have multiple operator() overloads

### Stream Extraction Operator (>>)
For reading input:
```cpp
friend std::istream& operator>>(std::istream& is, Point& p) {
    is >> p.x >> p.y;
    return is;
}
```

## Tasks

### Task 1: Overload << for Point Class
Create a Point class with overloaded << to print as "(x, y)".

### Task 2: Overload << for Custom Class
Create a Book class and overload << to display formatted info.

### Task 3: Overload [] for SafeArray
Create a SafeArray class with bounds-checked [] operator.

### Task 4: Create a Functor
Create a `PowerOf` functor that raises numbers to a power.

### Task 5: String-Indexed Container
Create a class that uses string keys with [] operator (like a map).

## Bonus Challenges
1. Implement both >> and << for complete I/O support
2. Create a Matrix class with [] returning a row (enabling `matrix[i][j]`)
3. Create a functor that counts how many times it's been called

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| `ostream operator<<` without `friend` | Can't access private | Use `friend` or getters |
| Not returning stream | Can't chain outputs | `return os;` |
| Missing const [] overload | Can't use with const objects | Provide both versions |
| [] returning by value | Can't assign `arr[i] = x` | Return reference |

## Key Takeaways
- `<<` and `>>` must be non-member (usually friend)
- `[]` typically provides two versions (const and non-const)
- `()` creates functors - objects that act like functions
- Always return streams by reference for chaining
- Tomorrow: Friend functions and classes
