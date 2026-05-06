# Day 21: Structs - Grouping Related Data

## Learning Objectives
By the end of this day, you will:
- Understand what structs are and why they're useful
- Create and initialize structs
- Access and modify struct members
- Pass structs to functions
- Create arrays of structs

## Concepts

### What is a Struct?
A **struct** (structure) is a user-defined data type that groups related variables under one name. Each variable in a struct is called a **member** or **field**.

```cpp
struct Student {
    std::string name;
    int age;
    double gpa;
};
```

### Why Use Structs?
- **Organization**: Group related data together
- **Readability**: Code becomes more meaningful
- **Maintainability**: Easier to pass related data to functions

### Creating and Initializing Structs

```cpp
// Method 1: Declare then assign
Student s1;
s1.name = "Alice";
s1.age = 20;
s1.gpa = 3.8;

// Method 2: Brace initialization
Student s2 = {"Bob", 19, 3.5};

// Method 3: Designated initializers (C++20)
Student s3 = {.name = "Carol", .age = 21, .gpa = 3.9};
```

### Accessing Members
Use the **dot operator** (`.`) to access members:
```cpp
std::cout << s1.name << " has GPA: " << s1.gpa << std::endl;
```

### Structs and Functions
```cpp
// Pass by value (makes a copy)
void printStudent(Student s) {
    std::cout << s.name << std::endl;
}

// Pass by reference (efficient, can modify)
void updateGPA(Student& s, double newGPA) {
    s.gpa = newGPA;
}

// Pass by const reference (efficient, read-only)
void displayStudent(const Student& s) {
    std::cout << s.name << ": " << s.gpa << std::endl;
}
```

## Tasks

### Task 1: Define a Point Struct
Create a struct called `Point` with `x` and `y` coordinates (doubles).

### Task 2: Define a Rectangle Struct
Create a `Rectangle` struct using two `Point` structs (topLeft and bottomRight).

### Task 3: Calculate Rectangle Area
Write a function that takes a `Rectangle` and returns its area.

### Task 4: Create an Array of Products
Define a `Product` struct with name, price, and quantity. Create an array of 3 products.

### Task 5: Find Most Expensive Product
Write a function that finds and returns the most expensive product from an array.

## Bonus Challenges
1. Create a nested struct for `Address` inside a `Person` struct
2. Write a function that checks if a `Point` is inside a `Rectangle`
3. Implement a function to sort an array of products by price

## Common Mistakes
| Mistake | Problem | Solution |
|---------|---------|----------|
| `Student s; s.name;` | Uninitialized members | Initialize all members |
| Passing large structs by value | Inefficient copying | Use `const&` for read-only |
| Forgetting semicolon after `}` | Syntax error | `struct X { };` ← semicolon! |
| Using `->` with non-pointer | Wrong operator | Use `.` for objects, `->` for pointers |

## Key Takeaways
- Structs group related data into a single unit
- Members are public by default
- Use the dot operator to access members
- Pass by const reference for efficiency
- Structs are the foundation for classes (Day 22)
