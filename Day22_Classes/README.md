# Day 22: Classes Introduction - Data + Methods

## Learning Objectives
By the end of this day, you will:
- Understand the difference between structs and classes
- Create classes with member variables and methods
- Use the `this` pointer
- Understand object instantiation
- Separate interface from implementation

## Concepts

### What is a Class?
A **class** is a blueprint for creating objects. It combines data (member variables) and behavior (member functions/methods) into a single unit.

```cpp
class Car {
public:
    // Member variables (attributes)
    std::string brand;
    int year;
    
    // Member function (method)
    void displayInfo() {
        std::cout << year << " " << brand << std::endl;
    }
};
```

### Struct vs Class
| Feature | Struct | Class |
|---------|--------|-------|
| Default access | public | private |
| Typical use | Plain data | Data + behavior |
| Convention | Simple data | Complex objects |

### Creating Objects
```cpp
Car myCar;              // Default construction
myCar.brand = "Toyota"; // Access member
myCar.year = 2023;
myCar.displayInfo();    // Call method
```

### The `this` Pointer
Inside a class, `this` is a pointer to the current object:
```cpp
class Counter {
    int value;
public:
    void setValue(int value) {
        this->value = value;  // Distinguish member from parameter
    }
    
    Counter& increment() {
        this->value++;
        return *this;  // Return reference to self (method chaining)
    }
};
```

### Methods Inside vs Outside Class
```cpp
class Circle {
public:
    double radius;
    
    // Method defined inside class (inline)
    double diameter() {
        return radius * 2;
    }
    
    // Method declared inside, defined outside
    double area();
};

// Definition outside class
double Circle::area() {
    return 3.14159 * radius * radius;
}
```

## Tasks

### Task 1: Create a BankAccount Class
Create a class with `accountNumber` (string), `balance` (double), and `ownerName` (string).

### Task 2: Add a Deposit Method
Add a method `void deposit(double amount)` that adds to the balance (only if amount > 0).

### Task 3: Add a Withdraw Method
Add a method `bool withdraw(double amount)` that subtracts from balance. Return false if insufficient funds.

### Task 4: Add a Display Method
Add a method `void display()` that prints account details in a formatted way.

### Task 5: Create a Transfer Function
Write a function `bool transfer(BankAccount& from, BankAccount& to, double amount)` that transfers money between accounts.

## Bonus Challenges
1. Add method chaining support (return `*this`) to deposit/withdraw
2. Create a `Book` class with title, author, ISBN, and methods to display info
3. Implement a simple `Time` class with hours, minutes, seconds

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Forgetting `public:` | Members are private by default | Add `public:` before accessible members |
| `Car.brand = "X"` | Using class name instead of object | Use object: `myCar.brand = "X"` |
| Modifying const objects | Compiler error | Remove const or use mutable |
| Missing `;` after class | Cryptic compiler errors | `class X { };` ← semicolon! |

## Key Takeaways
- Classes combine data and behavior into reusable units
- Use `public:` to make members accessible from outside
- Methods operate on the object's data using `this`
- Classes are the foundation of Object-Oriented Programming
- Tomorrow: Constructors for proper initialization
