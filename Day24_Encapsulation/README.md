# Day 24: Access Modifiers (public/private/protected)

## Learning Objectives
By the end of this day, you will:
- Understand the three access modifiers
- Know when to use public vs private vs protected
- Implement proper encapsulation
- Understand data hiding principles
- Recognize the benefits of access control

## Concepts

### What is Encapsulation?
**Encapsulation** is the bundling of data and methods that operate on that data, while restricting direct access to some components. It's a core principle of OOP.

### Access Modifiers

| Modifier | Class | Derived Class | Outside |
|----------|-------|---------------|---------|
| `public` | ✅ | ✅ | ✅ |
| `protected` | ✅ | ✅ | ❌ |
| `private` | ✅ | ❌ | ❌ |

### Public Members
Accessible from anywhere:
```cpp
class Car {
public:
    void start() {  // Anyone can call this
        std::cout << "Car started" << std::endl;
    }
};
```

### Private Members
Only accessible within the class:
```cpp
class BankAccount {
private:
    double balance;  // Hidden from outside
    
public:
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;  // Class can access its own private members
        }
    }
};
```

### Protected Members
Accessible in the class and its derived classes:
```cpp
class Animal {
protected:
    int age;  // Derived classes can access this
    
public:
    Animal(int a) : age(a) {}
};

class Dog : public Animal {
public:
    void showAge() {
        std::cout << age << std::endl;  // OK - protected accessible in derived
    }
};
```

### Why Use Private?
- **Data integrity**: Prevent invalid states
- **Flexibility**: Change implementation without affecting users
- **Debugging**: Easier to track where data changes
- **Abstraction**: Hide complexity

## Tasks

### Task 1: Make Balance Private
Convert a BankAccount class to use private balance with public access methods.

### Task 2: Add Validation
Add validation in methods to protect private data from invalid values.

### Task 3: Use Protected Members
Create a base class with protected members that derived classes can access.

### Task 4: Demonstrate Access Levels
Create a class that demonstrates all three access levels and test accessibility.

### Task 5: Refactor a Public Class
Take a struct with all public members and refactor it to proper class with encapsulation.

## Bonus Challenges
1. Create a `Password` class where the actual password is never directly accessible
2. Implement a `readonly` pattern using private setter with public getter
3. Create a class hierarchy showing protected inheritance behavior

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| Everything public | No encapsulation | Use private by default |
| Everything private | Unusable class | Provide public interface |
| `obj.privateVar` | Access error | Use getter/setter methods |
| Protected in final class | Unnecessary | Use private if not inherited |

## Design Guidelines
```
Default to PRIVATE
Use PUBLIC for the interface (methods users need)
Use PROTECTED only when subclasses need access
```

## Key Takeaways
- Access modifiers control who can access class members
- Private members are only accessible within the class
- Protected members are accessible in derived classes
- Public members are accessible everywhere
- Encapsulation protects data and hides implementation
- Tomorrow: Getters and Setters for controlled access
