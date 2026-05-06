# Day 90: Design Pattern - Observer

## Learning Objectives
- Understand the Observer design pattern
- Implement publish-subscribe (pub-sub) mechanism
- Learn the relationship between Observer and event systems
- Apply Observer to real-world scenarios
- Understand memory management in Observer pattern

## Concepts Covered

### What is Observer Pattern?
Observer defines a one-to-many dependency between objects so that when one object (subject) changes state, all its dependents (observers) are notified and updated automatically.

### Key Components
1. **Subject (Observable)** - Maintains list of observers, notifies them of changes
2. **Observer** - Interface for objects that should be notified
3. **Concrete Subject** - Stores state, sends notification when state changes
4. **Concrete Observer** - Implements Observer interface, keeps reference to subject

### Basic Implementation
```cpp
// Observer interface
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const Subject& subject) = 0;
};

// Subject interface
class Subject {
    std::vector<Observer*> observers_;
public:
    void attach(Observer* obs) { observers_.push_back(obs); }
    void detach(Observer* obs) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), obs),
            observers_.end()
        );
    }
    void notify() {
        for (auto* obs : observers_) {
            obs->update(*this);
        }
    }
};
```

### Push vs Pull Model
**Push Model**: Subject sends detailed data to observers
```cpp
void update(int newValue, const std::string& context);
```

**Pull Model**: Subject sends minimal info, observers query what they need
```cpp
void update(const Subject& subject) {
    int value = subject.getValue();  // Observer pulls data
}
```

### Modern C++ Implementation with std::function
```cpp
class Observable {
    std::vector<std::function<void(int)>> callbacks_;
public:
    void subscribe(std::function<void(int)> callback) {
        callbacks_.push_back(std::move(callback));
    }
    
    void notify(int value) {
        for (auto& cb : callbacks_) {
            cb(value);
        }
    }
};
```

### Observer with Weak Pointers (Safe Memory)
```cpp
class Subject {
    std::vector<std::weak_ptr<Observer>> observers_;
public:
    void attach(std::shared_ptr<Observer> obs) {
        observers_.push_back(obs);
    }
    
    void notify() {
        // Clean up dead observers and notify live ones
        observers_.erase(
            std::remove_if(observers_.begin(), observers_.end(),
                [](auto& weak) { return weak.expired(); }),
            observers_.end()
        );
        
        for (auto& weak : observers_) {
            if (auto obs = weak.lock()) {
                obs->update(*this);
            }
        }
    }
};
```

### When to Use Observer
✅ **Good use cases:**
- Event handling systems
- MVC architecture (Model notifies Views)
- Distributed event handling
- Implementing reactive systems
- Decoupling components

❌ **Avoid when:**
- Single observer (direct call is simpler)
- Performance-critical tight loops
- Simple data flow

### Observer vs Callbacks vs Signals
| Pattern | Use Case |
|---------|----------|
| Observer | Multiple observers, object-oriented design |
| Callbacks | Single listener, functional style |
| Signals/Slots | Qt-style, type-safe connections |

## Tasks

### Task 1: Basic Observer
Implement a weather station that notifies multiple displays.

### Task 2: Event System
Create an event system with typed events and subscriptions.

### Task 3: Property Change Notification
Implement a data binding system that notifies on property changes.

### Task 4: Observer with Unsubscribe
Add subscription handles for safe unsubscription.

### Task 5: Thread-Safe Observer
Implement an observer that's safe to use from multiple threads.

## Bonus Challenges
1. Implement a signal/slot system like Qt
2. Create an event bus for decoupled communication
3. Implement reactive streams with map/filter operators

## Common Mistakes

### 1. Memory Leaks with Raw Pointers
```cpp
// BAD - Observer may be deleted while still registered
class Subject {
    std::vector<Observer*> observers_;
};

// GOOD - Use weak_ptr
class Subject {
    std::vector<std::weak_ptr<Observer>> observers_;
};
```

### 2. Notifying During Modification
```cpp
// BAD - May invalidate iterator
void notify() {
    for (auto* obs : observers_) {
        obs->update(*this);  // update() might call detach()!
    }
}

// GOOD - Copy the list first
void notify() {
    auto copy = observers_;
    for (auto* obs : copy) {
        obs->update(*this);
    }
}
```

### 3. Forgetting to Detach
```cpp
// BAD - Observer destroyed without detaching
class Display : public Observer {
    Subject& subject_;
public:
    Display(Subject& s) : subject_(s) { subject_.attach(this); }
    ~Display() {  }  // Forgot to detach!
};

// GOOD
~Display() {
    subject_.detach(this);
}
```

### 4. Infinite Notification Loop
```cpp
// BAD - Observer updates subject, triggering another notification
void Observer::update(Subject& subject) {
    subject.setValue(newValue);  // This calls notify() again!
}

// GOOD - Flag to prevent recursion, or use event queuing
```

### 5. Not Handling Observer Exceptions
```cpp
// BAD - One observer exception stops all notifications
void notify() {
    for (auto* obs : observers_) {
        obs->update(*this);  // If this throws, remaining observers miss update
    }
}

// GOOD - Catch and log exceptions
void notify() {
    for (auto* obs : observers_) {
        try {
            obs->update(*this);
        } catch (const std::exception& e) {
            // Log error, continue notifying
        }
    }
}
```

## Expected Output
```
=== Weather Station ===
Weather update: Temperature=22.5°C, Humidity=65%
  CurrentConditionsDisplay: 22.5°C, 65% humidity
  StatisticsDisplay: Avg temp=22.5°C
  ForecastDisplay: Improving weather!

=== Event System ===
Button clicked at (100, 200)
  Handler 1: Processing click
  Handler 2: Processing click

=== Property Changes ===
User.name changed: "Alice" -> "Bob"
  UI updated with new name
  Database saving new name
```

## Key Takeaways
- Observer decouples subjects from their dependents
- Use weak_ptr to avoid dangling references
- Copy observer list before iterating (modification safety)
- Consider thread safety in multi-threaded applications
- Always detach observers in destructor
- Handle exceptions during notification
- Modern C++ often uses std::function for simpler callback-based observers
