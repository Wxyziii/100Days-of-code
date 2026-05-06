# Day 89: Design Pattern - Factory

## Learning Objectives
- Understand the Factory Method and Abstract Factory patterns
- Learn when to use Factory vs direct construction
- Implement various Factory variations
- Understand the relationship between Factory and other patterns
- Apply Factory pattern to real-world scenarios

## Concepts Covered

### What is Factory Pattern?
Factory patterns provide an interface for creating objects without specifying their concrete classes. They **encapsulate object creation**.

### Types of Factory Patterns
1. **Simple Factory** - A class with a creation method
2. **Factory Method** - Subclasses decide which class to instantiate
3. **Abstract Factory** - Creates families of related objects

### Simple Factory (Not a GoF Pattern)
A static method that creates objects:
```cpp
class ShapeFactory {
public:
    static std::unique_ptr<Shape> create(const std::string& type) {
        if (type == "circle") return std::make_unique<Circle>();
        if (type == "square") return std::make_unique<Square>();
        throw std::invalid_argument("Unknown shape: " + type);
    }
};

auto shape = ShapeFactory::create("circle");
```

### Factory Method Pattern
Defines interface for creating an object, but lets subclasses decide the class:
```cpp
// Product interface
class Document {
public:
    virtual void open() = 0;
    virtual ~Document() = default;
};

// Creator with factory method
class Application {
public:
    virtual std::unique_ptr<Document> createDocument() = 0;  // Factory method
    
    void newDocument() {
        auto doc = createDocument();
        doc->open();
        documents_.push_back(std::move(doc));
    }
};

// Concrete creators
class TextApplication : public Application {
    std::unique_ptr<Document> createDocument() override {
        return std::make_unique<TextDocument>();
    }
};
```

### Abstract Factory Pattern
Creates families of related objects:
```cpp
// Abstract products
class Button { public: virtual void render() = 0; };
class Checkbox { public: virtual void render() = 0; };

// Abstract factory
class GUIFactory {
public:
    virtual std::unique_ptr<Button> createButton() = 0;
    virtual std::unique_ptr<Checkbox> createCheckbox() = 0;
};

// Concrete factory for Windows
class WindowsFactory : public GUIFactory {
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<WindowsButton>();
    }
    std::unique_ptr<Checkbox> createCheckbox() override {
        return std::make_unique<WindowsCheckbox>();
    }
};
```

### When to Use Factory Pattern
✅ **Good use cases:**
- Object creation is complex
- Decoupling creation from usage
- Runtime type selection
- Creating families of related objects
- Implementing plugin systems

❌ **Avoid when:**
- Simple object construction
- Only one type exists
- Over-engineering simple code

### Factory vs Constructor
| Constructor | Factory |
|-------------|---------|
| Fixed return type | Can return subtype |
| Limited naming | Descriptive method names |
| Must succeed or throw | Can return null/optional |
| Single way to construct | Multiple creation methods |

### Registration-Based Factory
For plugin systems and extensible factories:
```cpp
class ShapeFactory {
    std::map<std::string, std::function<std::unique_ptr<Shape>()>> creators_;
    
public:
    void registerShape(const std::string& name, auto creator) {
        creators_[name] = creator;
    }
    
    std::unique_ptr<Shape> create(const std::string& name) {
        return creators_.at(name)();
    }
};
```

## Tasks

### Task 1: Simple Factory
Implement a factory for creating different types of vehicles.

### Task 2: Factory Method
Create a document application with different document types.

### Task 3: Abstract Factory
Implement a GUI toolkit with multiple platform themes.

### Task 4: Registration-Based Factory
Create an extensible shape factory with runtime registration.

### Task 5: Factory with Builder
Combine Factory with Builder for complex object creation.

## Bonus Challenges
1. Implement a plugin system using Factory
2. Create a factory with object pooling
3. Implement a factory that uses configuration files

## Common Mistakes

### 1. Returning Raw Pointers
```cpp
// BAD - Who owns the memory?
Shape* createShape(const std::string& type) {
    return new Circle();
}

// GOOD - Clear ownership
std::unique_ptr<Shape> createShape(const std::string& type) {
    return std::make_unique<Circle>();
}
```

### 2. Factory That Does Too Much
```cpp
// BAD - Factory is configuring the object
std::unique_ptr<Car> createCar() {
    auto car = std::make_unique<Car>();
    car->setColor("red");
    car->setEngine(Engine::V8);
    car->setWheels(4);
    return car;
}

// GOOD - Use Builder pattern for complex configuration
std::unique_ptr<Car> CarBuilder::build() { ... }
```

### 3. Not Using Virtual Destructor
```cpp
// BAD
class Shape {
    void draw();  // No virtual destructor!
};

// GOOD
class Shape {
    virtual ~Shape() = default;
    virtual void draw() = 0;
};
```

### 4. Hard-Coded Types
```cpp
// BAD - Adding new type requires changing factory
std::unique_ptr<Shape> create(int type) {
    switch (type) {
        case 1: return std::make_unique<Circle>();
        case 2: return std::make_unique<Square>();
        // Must modify to add new types
    }
}

// GOOD - Registration-based (open for extension)
factory.registerShape("circle", []{ return std::make_unique<Circle>(); });
```

### 5. Tight Coupling to Factory
```cpp
// BAD - Class depends on factory
class Game {
    void spawn() {
        enemies_.push_back(EnemyFactory::create("goblin"));
    }
};

// GOOD - Inject factory dependency
class Game {
    IEnemyFactory& factory_;
public:
    Game(IEnemyFactory& factory) : factory_(factory) {}
    void spawn() {
        enemies_.push_back(factory_.create("goblin"));
    }
};
```

## Expected Output
```
=== Simple Factory ===
Creating Car...
  Vroom! Car driving
Creating Motorcycle...
  Brrmm! Motorcycle riding

=== Factory Method ===
TextApp creating document...
  Text document opened
SpreadsheetApp creating document...
  Spreadsheet opened with 10 rows

=== Abstract Factory ===
Windows GUI:
  [Windows Button]
  [Windows Checkbox]
Mac GUI:
  [Mac Button]
  [Mac Checkbox]
```

## Key Takeaways
- Factory encapsulates object creation logic
- Use when creation is complex or type varies at runtime
- Factory Method: let subclasses decide what to create
- Abstract Factory: create families of related objects
- Registration-based factory is extensible without modification
- Return smart pointers from factories for clear ownership
- Consider Builder for complex object configuration
