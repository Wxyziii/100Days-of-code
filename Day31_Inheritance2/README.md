# Day 31: Inheritance Types (Public, Protected, Private)

## Learning Objectives
By the end of this lesson, you will:
- Understand the three types of inheritance in C++
- Know how access specifiers change with different inheritance types
- Apply the appropriate inheritance type for different scenarios
- Design class hierarchies with proper access control

## Concepts Covered
- **Public Inheritance**: "is-a" relationship (most common)
- **Protected Inheritance**: "is-implemented-in-terms-of" relationship
- **Private Inheritance**: "has-a" relationship alternative
- Access level transformation in derived classes
- When to use each inheritance type

## Access Level Transformation Table

| Base Member | Public Inheritance | Protected Inheritance | Private Inheritance |
|-------------|-------------------|----------------------|---------------------|
| public      | public            | protected            | private             |
| protected   | protected         | protected            | private             |
| private     | inaccessible      | inaccessible         | inaccessible        |

## Tasks
1. Create a base `Vehicle` class with public, protected, and private members
2. Derive `Car` using public inheritance - demonstrate access levels
3. Derive `Motorcycle` using protected inheritance - show how access changes
4. Derive `Bicycle` using private inheritance - understand the restrictions
5. Create a multi-level hierarchy to see access propagation

## Bonus Challenges
- [ ] Create a scenario where protected inheritance is the best choice
- [ ] Implement a class that uses private inheritance to reuse implementation
- [ ] Compare private inheritance vs composition - when to use each
- [ ] Create a diamond inheritance scenario and resolve it with virtual inheritance

## Common Mistakes to Avoid
1. **Using public inheritance for code reuse only** - Use composition instead
2. **Forgetting that private members are never accessible** - Even with public inheritance
3. **Confusing protected inheritance with protected members** - They are different concepts
4. **Not considering the "is-a" relationship** - Public inheritance implies substitutability
5. **Overusing inheritance** - Prefer composition over inheritance when appropriate

## Example Syntax
```cpp
class Base {
public:
    int publicMember;
protected:
    int protectedMember;
private:
    int privateMember;
};

class PublicDerived : public Base { };      // public stays public
class ProtectedDerived : protected Base { }; // public becomes protected
class PrivateDerived : private Base { };     // everything becomes private
```

## Key Takeaways
- Public inheritance is for "is-a" relationships and polymorphism
- Protected inheritance is rare but useful for controlled extension
- Private inheritance is for implementation reuse without interface exposure
- Always prefer the most restrictive access that still works
