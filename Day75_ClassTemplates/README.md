# Day 75: Class Templates

## Learning Objectives
By the end of this lesson, you will:
- Create class templates with type parameters
- Understand member function definitions for templates
- Use class template specialization (full and partial)
- Implement template member functions
- Work with default template arguments

## Concepts

### Basic Class Template
```cpp
template<typename T>
class Container {
private:
    T value;
    
public:
    Container(T val) : value(val) {}
    
    T getValue() const { return value; }
    void setValue(T val) { value = val; }
};

// Usage
Container<int> intBox(42);
Container<std::string> strBox("Hello");
Container<double> doubleBox(3.14);
```

### Member Function Definition Outside Class
```cpp
template<typename T>
class Stack {
private:
    std::vector<T> elements;
    
public:
    void push(const T& elem);
    T pop();
    bool empty() const;
};

// Each method needs the template declaration
template<typename T>
void Stack<T>::push(const T& elem) {
    elements.push_back(elem);
}

template<typename T>
T Stack<T>::pop() {
    T top = elements.back();
    elements.pop_back();
    return top;
}

template<typename T>
bool Stack<T>::empty() const {
    return elements.empty();
}
```

### Multiple Type Parameters
```cpp
template<typename K, typename V>
class Pair {
private:
    K key;
    V value;
    
public:
    Pair(K k, V v) : key(k), value(v) {}
    
    K getKey() const { return key; }
    V getValue() const { return value; }
};

Pair<std::string, int> score("Alice", 100);
Pair<int, double> indexed(0, 3.14);
```

### Default Template Arguments
```cpp
template<typename T = int, size_t Size = 10>
class FixedArray {
    T data[Size];
public:
    size_t size() const { return Size; }
};

FixedArray<> defaultArray;              // int[10]
FixedArray<double> doubleArray;         // double[10]
FixedArray<char, 256> charArray;        // char[256]
```

### Full Template Specialization
```cpp
// Primary template
template<typename T>
class TypeInfo {
public:
    static std::string name() { return "unknown"; }
};

// Full specialization for int
template<>
class TypeInfo<int> {
public:
    static std::string name() { return "int"; }
    static bool isSigned() { return true; }  // Extra functionality
};

// Full specialization for bool
template<>
class TypeInfo<bool> {
public:
    static std::string name() { return "bool"; }
};
```

### Partial Template Specialization
```cpp
// Primary template
template<typename T, typename U>
class Pair {
    // General implementation
};

// Partial specialization when both types are the same
template<typename T>
class Pair<T, T> {
    // Optimized for same types
};

// Partial specialization for pointer types
template<typename T>
class Container<T*> {
    // Special handling for pointers
};
```

### Class Template with Static Members
```cpp
template<typename T>
class Counter {
    static int count;
public:
    Counter() { ++count; }
    ~Counter() { --count; }
    static int getCount() { return count; }
};

// Static member must be defined for each instantiation
template<typename T>
int Counter<T>::count = 0;

// Each type has its own static counter
Counter<int> a, b, c;
Counter<double> x, y;
std::cout << Counter<int>::getCount();     // 3
std::cout << Counter<double>::getCount();  // 2
```

## Tasks

### Task 1: Basic Class Template
Create a `Box<T>` class template that:
- Stores a single value of type T
- Provides get/set methods
- Supports comparison operators

### Task 2: Generic Data Structures
Implement template classes for:
- `Stack<T>` - LIFO data structure
- `Queue<T>` - FIFO data structure
- `Pair<K, V>` - Key-value pair

### Task 3: Specialized Behavior
Create class templates with specializations:
- `Serializer<T>` with specializations for basic types
- `Comparator<T>` with specialization for strings

### Task 4: Advanced Templates
Implement:
- `Optional<T>` - like std::optional
- `Result<T, E>` - stores either value or error

## Bonus Challenges

1. **Template Metaprogramming**: Create a compile-time type list

2. **CRTP Pattern**: Implement the Curiously Recurring Template Pattern for static polymorphism

3. **Expression Templates**: Create a simple expression template for vector operations

## Common Mistakes

1. **Missing template keyword for dependent types**:
   ```cpp
   template<typename T>
   void foo(typename Container<T>::iterator it);  // Need typename!
   ```

2. **Linker errors from separate compilation**:
   ```cpp
   // DON'T: Split template definition into .cpp file
   // DO: Keep template definitions in headers
   ```

3. **Forgetting template params in method definitions**:
   ```cpp
   template<typename T>
   void Stack<T>::push(const T& val) { ... }  // Need Stack<T>, not Stack
   ```

4. **Static member initialization**:
   ```cpp
   template<typename T>
   int MyClass<T>::staticVar = 0;  // Must be in header
   ```

## Building and Running
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Day75_ClassTemplates
```

## Additional Resources
- [cppreference: Class templates](https://en.cppreference.com/w/cpp/language/class_template)
- [cppreference: Partial specialization](https://en.cppreference.com/w/cpp/language/partial_specialization)
