# Day 32: Polymorphism & Virtual Functions

## Learning Objectives
By the end of this lesson, you will:
- Understand runtime polymorphism in C++
- Use virtual functions to enable dynamic binding
- Apply the `override` and `final` specifiers correctly
- Understand the virtual function table (vtable) mechanism
- Design polymorphic class hierarchies

## Concepts Covered
- **Polymorphism**: "many forms" - same interface, different implementations
- **Virtual Functions**: Functions that can be overridden in derived classes
- **Dynamic Binding**: Function call resolved at runtime based on object type
- **vtable**: Virtual function table used for dynamic dispatch
- **override keyword**: Explicitly marks function as override (C++11)
- **final keyword**: Prevents further overriding

## Key Syntax
```cpp
class Base {
public:
    virtual void speak() { std::cout << "Base speaks\n"; }
    virtual ~Base() = default;  // Virtual destructor - IMPORTANT!
};

class Derived : public Base {
public:
    void speak() override { std::cout << "Derived speaks\n"; }
};

Base* ptr = new Derived();
ptr->speak();  // Calls Derived::speak() - polymorphism!
```

## Tasks
1. Create an `Animal` base class with virtual `makeSound()` and `move()` methods
2. Derive `Dog`, `Cat`, and `Bird` classes that override these methods
3. Use base class pointers/references to demonstrate polymorphism
4. Implement a virtual destructor and understand why it's necessary
5. Create a function that operates on `Animal&` to show runtime polymorphism

## Bonus Challenges
- [ ] Use `final` to prevent a class from being inherited
- [ ] Use `final` on a method to prevent further overriding
- [ ] Create a scenario showing the problem with non-virtual destructors
- [ ] Implement a simple shape hierarchy with area() and perimeter() methods

## Common Mistakes to Avoid
1. **Forgetting virtual destructor** - Causes undefined behavior with delete
2. **Not using override keyword** - Miss typos in function signatures
3. **Slicing objects** - Passing derived by value to base parameter
4. **Calling virtual functions in constructors** - Won't call derived version
5. **Confusing overloading with overriding** - Different concepts entirely

## Virtual Destructor Rule
> If a class has ANY virtual functions, it should have a virtual destructor!

```cpp
class Base {
public:
    virtual ~Base() = default;  // Always do this!
};
```

## Key Takeaways
- Use `virtual` for methods that should be overridden
- Always use `override` when overriding (catches errors)
- Always provide virtual destructor in polymorphic base classes
- Polymorphism works through pointers and references, not values
