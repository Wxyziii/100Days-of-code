# Day 29: Friend Functions & Classes

## Learning Objectives
By the end of this day, you will:
- Understand what friend functions are
- Know when to use friend functions
- Declare friend classes
- Understand the implications for encapsulation
- Apply friends appropriately in design

## Concepts

### What is a Friend?
A **friend** function or class has access to the private and protected members of another class, even though it's not a member itself.

```cpp
class Box {
private:
    double length;
    
public:
    Box(double l) : length(l) {}
    
    // Declare a friend function
    friend void printLength(const Box& b);
};

// Friend function can access private members
void printLength(const Box& b) {
    std::cout << b.length << std::endl;  // OK - friend access
}
```

### Friend Function Declaration
```cpp
class MyClass {
private:
    int secret;
    
public:
    // These are friends
    friend void externalFunction(MyClass& obj);
    friend int anotherFunction(const MyClass& a, const MyClass& b);
};
```

### Friend Classes
One class can be a friend of another:
```cpp
class Engine {
private:
    int horsepower;
    
    friend class Car;  // Car can access Engine's private members
};

class Car {
public:
    void showEnginePower(const Engine& e) {
        std::cout << e.horsepower << std::endl;  // OK - friend class
    }
};
```

### When to Use Friends

**Good uses:**
- Operator overloading (especially `<<` and `>>`)
- Closely related classes that share implementation
- Factory functions that need to create objects

**Avoid when:**
- A getter/setter would work just as well
- Classes aren't tightly coupled
- It would expose too much internal detail

### Friendship Properties
- **Not symmetric**: A is friend of B doesn't mean B is friend of A
- **Not transitive**: A is friend of B, B is friend of C ≠ A is friend of C
- **Not inherited**: Friend of base class is not automatically friend of derived

### Friends and Operator Overloading
```cpp
class Complex {
private:
    double real, imag;
    
public:
    Complex(double r, double i) : real(r), imag(i) {}
    
    // Friend operator for symmetric use
    friend Complex operator+(const Complex& a, const Complex& b);
    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
};

Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.real + b.real, a.imag + b.imag);
}
```

## Tasks

### Task 1: Basic Friend Function
Create a class with private data and a friend function that can access it.

### Task 2: Friend for Comparison
Create a friend function that compares private data of two objects.

### Task 3: Friend Class
Create two classes where one is a friend of the other.

### Task 4: Friend and Operator Overloading
Use friend for stream operators that need private access.

### Task 5: Mutual Friendship
Create two classes that are friends of each other.

## Bonus Challenges
1. Create a `Password` class with a friend `Authenticator` class
2. Implement a `LinkedList` where `Node` is a friend class
3. Create a testing class that's a friend of the class under test

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Using friend everywhere | Breaks encapsulation | Use sparingly |
| Friend member function | Syntax error | Friends are non-members |
| Expecting inherited friendship | Doesn't work | Declare friend in derived too |
| `friend void f() { }` | Can't define inside | Declare inside, define outside |

## Design Considerations
```
Prefer public interface > friend > making members public

Use friend when:
✓ Operator overloading requires access
✓ Two classes are conceptually one unit
✓ Testing needs access to internals

Avoid friend when:
✗ A getter would suffice
✗ Classes aren't closely related
✗ It's just for convenience
```

## Key Takeaways
- Friends break encapsulation intentionally
- Use friends sparingly and with purpose
- Friends are great for operator overloading
- Friendship is not inherited, symmetric, or transitive
- Consider if a public interface would work instead
- Tomorrow: Inheritance basics
