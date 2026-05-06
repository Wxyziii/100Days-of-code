# Day 33: Abstract Classes & Pure Virtual Functions

## Learning Objectives
By the end of this lesson, you will:
- Understand abstract classes and their purpose
- Create and use pure virtual functions
- Design interfaces using abstract base classes
- Know when to use abstract classes vs regular inheritance
- Implement the interface segregation principle

## Concepts Covered
- **Abstract Class**: A class that cannot be instantiated directly
- **Pure Virtual Function**: A virtual function with no implementation (`= 0`)
- **Interface**: An abstract class with only pure virtual functions
- **Concrete Class**: A class that implements all pure virtual functions
- **Design by Contract**: Using abstract classes to define contracts

## Key Syntax
```cpp
class Shape {  // Abstract class
public:
    virtual double area() const = 0;       // Pure virtual - MUST be overridden
    virtual double perimeter() const = 0;  // Pure virtual
    virtual void draw() const {            // Virtual with default implementation
        std::cout << "Drawing shape\n";
    }
    virtual ~Shape() = default;
};

// Cannot do: Shape s;  // Error! Shape is abstract
```

## Tasks
1. Create an abstract `Shape` class with pure virtual `area()` and `perimeter()`
2. Implement concrete `Circle`, `Rectangle`, and `Triangle` classes
3. Create an abstract `Drawable` interface with pure virtual `draw()` method
4. Demonstrate that abstract classes cannot be instantiated
5. Create a function that works with Shape references polymorphically

## Bonus Challenges
- [ ] Create a multiple inheritance scenario with two interfaces
- [ ] Implement the Template Method design pattern using abstract classes
- [ ] Create an abstract factory pattern
- [ ] Design a plugin system using abstract interfaces

## Common Mistakes to Avoid
1. **Forgetting to implement all pure virtuals** - Class remains abstract
2. **Making destructor pure virtual without definition** - Causes linker error
3. **Not providing virtual destructor** - Memory leaks with polymorphic deletion
4. **Instantiating abstract classes** - Compile error
5. **Confusing abstract class with interface** - C++ doesn't have `interface` keyword

## Pure Virtual Destructor
A pure virtual destructor must still have a definition:
```cpp
class Base {
public:
    virtual ~Base() = 0;  // Pure virtual
};

Base::~Base() { }  // Definition required!
```

## Key Takeaways
- Abstract classes define a contract for derived classes
- A class with at least one pure virtual function is abstract
- Abstract classes can have data members and implemented methods
- Pure virtual functions can have a default implementation (rarely used)
- Use abstract classes to design extensible systems
