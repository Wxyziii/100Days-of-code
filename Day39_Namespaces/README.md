# Day 39: Namespaces

## Learning Objectives
By the end of this lesson, you will:
- Understand the purpose and benefits of namespaces
- Create and use custom namespaces
- Use the `using` directive and declaration appropriately
- Organize code with nested and anonymous namespaces
- Avoid namespace pollution and naming conflicts

## Concepts Covered
- **Namespace Declaration**: `namespace name { ... }`
- **Scope Resolution**: `namespace::member`
- **using directive**: `using namespace name;`
- **using declaration**: `using name::member;`
- **Nested Namespaces**: `namespace A::B { ... }` (C++17)
- **Anonymous Namespaces**: `namespace { ... }` for internal linkage
- **Inline Namespaces**: For API versioning

## Key Syntax
```cpp
namespace MyLib {
    int value = 42;
    void function() { }
    
    namespace Math {
        double pi = 3.14159;
    }
}

// Accessing
MyLib::value;
MyLib::Math::pi;

// Using directive (entire namespace)
using namespace MyLib;

// Using declaration (specific member)
using MyLib::function;
```

## When to Use Each Approach
| Approach | When to Use |
|----------|-------------|
| Full qualification | Always safe, most explicit |
| using declaration | Single item needed frequently |
| using directive | Small scope, familiar namespace |
| Never in headers | Don't pollute includers' scope |

## Tasks
1. Create a custom namespace with variables, functions, and classes
2. Implement nested namespaces for organizing a library
3. Use `using` declarations and directives appropriately
4. Create an anonymous namespace for file-local variables
5. Simulate API versioning with inline namespaces

## Bonus Challenges
- [ ] Create a math library with nested namespaces (geometry, algebra)
- [ ] Implement namespace aliases for long namespace paths
- [ ] Create a backward-compatible API using inline namespaces
- [ ] Organize a multi-file project with consistent namespace structure

## Common Mistakes to Avoid
1. **using namespace in headers** - Pollutes all includers
2. **using namespace std everywhere** - Risk of naming conflicts
3. **Over-nesting namespaces** - Keep it simple
4. **Forgetting namespace on definitions** - Link errors
5. **Anonymous namespace in headers** - Defeats purpose

## Key Takeaways
- Namespaces prevent naming conflicts
- Use full qualification in headers
- `using` directives are OK in .cpp files
- Anonymous namespaces replace `static` for internal linkage
- Inline namespaces enable API versioning
