# Day 30: Inheritance Basics

## Learning Objectives
By the end of this day, you will:
- Understand what inheritance is and why it's useful
- Create derived classes from base classes
- Use the `public`, `protected`, and `private` inheritance modes
- Call base class constructors
- Override methods in derived classes

## Concepts

### What is Inheritance?
**Inheritance** allows a new class (derived/child) to acquire properties and behaviors from an existing class (base/parent). It models an "is-a" relationship.

```cpp
class Animal {         // Base class
public:
    void eat() {
        std::cout << "Eating..." << std::endl;
    }
};

class Dog : public Animal {  // Derived class
public:
    void bark() {
        std::cout << "Woof!" << std::endl;
    }
};

// Dog "is-a" Animal
Dog myDog;
myDog.eat();   // Inherited from Animal
myDog.bark();  // Defined in Dog
```

### Why Use Inheritance?
- **Code reuse**: Don't repeat common code
- **Extensibility**: Add new features to existing code
- **Polymorphism**: Treat derived objects as base type
- **Organization**: Create logical hierarchies

### Inheritance Syntax
```cpp
class Derived : access-specifier Base {
    // Derived class members
};
```

### Inheritance Access Modes

| Base Member | public inheritance | protected inheritance | private inheritance |
|-------------|-------------------|----------------------|---------------------|
| public | public | protected | private |
| protected | protected | protected | private |
| private | not accessible | not accessible | not accessible |

Most common: **public inheritance** (maintains the original access levels)

### Calling Base Constructor
```cpp
class Person {
protected:
    std::string name;
    int age;
    
public:
    Person(const std::string& n, int a) : name(n), age(a) {}
};

class Student : public Person {
private:
    std::string school;
    
public:
    // Call base constructor in initializer list
    Student(const std::string& n, int a, const std::string& s)
        : Person(n, a), school(s) {}
};
```

### Method Overriding
```cpp
class Animal {
public:
    void speak() {
        std::cout << "..." << std::endl;
    }
};

class Cat : public Animal {
public:
    void speak() {  // Overrides base class method
        std::cout << "Meow!" << std::endl;
    }
};
```

### Accessing Base Class Methods
```cpp
class Cat : public Animal {
public:
    void speak() {
        Animal::speak();  // Call base version first
        std::cout << "Meow!" << std::endl;
    }
};
```

## Tasks

### Task 1: Basic Inheritance
Create `Animal` base class and `Dog` derived class with inherited and new methods.

### Task 2: Constructor Inheritance
Create classes that properly call base class constructors.

### Task 3: Method Overriding
Override a base class method to provide specialized behavior.

### Task 4: Using Protected Members
Create a hierarchy using protected members that derived classes can access.

### Task 5: Multi-Level Inheritance
Create a three-level hierarchy (e.g., Vehicle → Car → SportsCar).

## Bonus Challenges
1. Create a `Shape` hierarchy with `Circle`, `Rectangle`, `Triangle`
2. Implement an `Employee` hierarchy with `Manager`, `Developer`, `Designer`
3. Create a game character hierarchy with `Player`, `Enemy`, `Boss`

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Forgetting `public` | Private inheritance by default | `class D : public B` |
| Not calling base constructor | Base not initialized | Use initializer list |
| Accessing private base members | Compile error | Use protected or getters |
| Hiding vs overriding | Unintended behavior | Use `virtual` (Day 32) |

## Key Takeaways
- Inheritance creates "is-a" relationships
- Use `public` inheritance to maintain access levels
- Always initialize base class via constructor
- Protected members are accessible in derived classes
- Override methods to specialize behavior
- Tomorrow: More inheritance patterns and multiple inheritance
