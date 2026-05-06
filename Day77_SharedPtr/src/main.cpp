/**
 * Day 77: Smart Pointers - std::shared_ptr & std::weak_ptr
 * 
 * Learn shared ownership with reference counting, and how to
 * break circular references using weak_ptr.
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ============================================================
// Helper Classes
// ============================================================

class Resource {
private:
    std::string name;
    static int totalInstances;
    
public:
    Resource(const std::string& n = "Unnamed") : name(n) {
        ++totalInstances;
        std::cout << "  [Resource '" << name << "' CREATED] (total: " 
                  << totalInstances << ")" << std::endl;
    }
    
    ~Resource() {
        --totalInstances;
        std::cout << "  [Resource '" << name << "' DESTROYED] (total: " 
                  << totalInstances << ")" << std::endl;
    }
    
    void use() const {
        std::cout << "  Using resource: " << name << std::endl;
    }
    
    std::string getName() const { return name; }
    static int getTotalInstances() { return totalInstances; }
};

int Resource::totalInstances = 0;

// ============================================================
// TASK 1: Basic shared_ptr Usage
// ============================================================

void task1_basic_shared_ptr() {
    std::cout << "=== Task 1: Basic shared_ptr Usage ===" << std::endl;
    
    // --- Part A: Creating shared_ptr ---
    std::cout << "\nPart A: Creation" << std::endl;
    
    // Using make_shared (preferred)
    std::shared_ptr<Resource> sp1 = std::make_shared<Resource>("SharedA");
    std::cout << "sp1 use_count: " << sp1.use_count() << std::endl;
    
    // TODO: Create another shared_ptr using make_shared
    // std::shared_ptr<Resource> sp2 = std::make_shared<Resource>("SharedB");
    
    // --- Part B: Copying and Reference Counting ---
    std::cout << "\nPart B: Reference counting" << std::endl;
    
    std::shared_ptr<Resource> original = std::make_shared<Resource>("Original");
    std::cout << "After creation, use_count: " << original.use_count() << std::endl;
    
    // Copy shared_ptr
    std::shared_ptr<Resource> copy1 = original;
    std::cout << "After 1 copy, use_count: " << original.use_count() << std::endl;
    
    // TODO: Create more copies and observe the count
    // std::shared_ptr<Resource> copy2 = original;
    // std::cout << "After 2 copies: " << original.use_count() << std::endl;
    
    {
        std::shared_ptr<Resource> innerCopy = original;
        std::cout << "Inside inner scope, use_count: " << original.use_count() << std::endl;
    }
    std::cout << "After inner scope, use_count: " << original.use_count() << std::endl;
    
    // --- Part C: reset() ---
    std::cout << "\nPart C: Resetting shared_ptr" << std::endl;
    
    std::shared_ptr<Resource> toReset = std::make_shared<Resource>("WillReset");
    std::shared_ptr<Resource> alsoPoints = toReset;
    
    std::cout << "Before reset, use_count: " << toReset.use_count() << std::endl;
    
    toReset.reset();  // toReset releases ownership
    
    std::cout << "After reset:" << std::endl;
    std::cout << "  toReset is " << (toReset ? "valid" : "null") << std::endl;
    std::cout << "  alsoPoints use_count: " << alsoPoints.use_count() << std::endl;
    
    // --- Part D: Passing to Functions ---
    std::cout << "\nPart D: Function parameters" << std::endl;
    
    // Pass by value - increases ref count temporarily
    auto byValue = [](std::shared_ptr<Resource> sp) {
        std::cout << "  In byValue, use_count: " << sp.use_count() << std::endl;
        sp->use();
    };
    
    // Pass by reference - no ref count change
    auto byRef = [](const std::shared_ptr<Resource>& sp) {
        std::cout << "  In byRef, use_count: " << sp.use_count() << std::endl;
        sp->use();
    };
    
    auto res = std::make_shared<Resource>("ForFunctions");
    std::cout << "Before calls, use_count: " << res.use_count() << std::endl;
    
    byValue(res);
    std::cout << "After byValue, use_count: " << res.use_count() << std::endl;
    
    byRef(res);
    std::cout << "After byRef, use_count: " << res.use_count() << std::endl;
    
    std::cout << "\nEnd of task1" << std::endl;
}

// ============================================================
// TASK 2: Circular References
// ============================================================

// Problematic: Both use shared_ptr - will leak!
struct BadNode {
    std::string name;
    std::shared_ptr<BadNode> next;
    
    BadNode(const std::string& n) : name(n) {
        std::cout << "  [BadNode '" << name << "' created]" << std::endl;
    }
    
    ~BadNode() {
        std::cout << "  [BadNode '" << name << "' destroyed]" << std::endl;
    }
};

// Fixed: Use weak_ptr for back-reference
struct GoodNode {
    std::string name;
    std::shared_ptr<GoodNode> next;
    std::weak_ptr<GoodNode> prev;  // Doesn't contribute to ref count!
    
    GoodNode(const std::string& n) : name(n) {
        std::cout << "  [GoodNode '" << name << "' created]" << std::endl;
    }
    
    ~GoodNode() {
        std::cout << "  [GoodNode '" << name << "' destroyed]" << std::endl;
    }
};

void task2_circular_references() {
    std::cout << "\n=== Task 2: Circular References ===" << std::endl;
    
    // --- Part A: Demonstrating the Leak (commented to avoid actual leak) ---
    std::cout << "\nPart A: Circular reference leak (demonstration)" << std::endl;
    std::cout << "Creating circular reference with shared_ptr..." << std::endl;
    
    /*
    // UNCOMMENT TO SEE THE LEAK (destructors won't be called!)
    {
        auto node1 = std::make_shared<BadNode>("Bad1");
        auto node2 = std::make_shared<BadNode>("Bad2");
        
        node1->next = node2;
        node2->next = node1;  // Circular!
        
        std::cout << "node1 use_count: " << node1.use_count() << std::endl;  // 2
        std::cout << "node2 use_count: " << node2.use_count() << std::endl;  // 2
    }
    std::cout << "After scope - nodes should be destroyed (but won't be!)" << std::endl;
    */
    
    std::cout << "(Leak demo commented out to avoid actual leak)" << std::endl;
    
    // --- Part B: Fixed with weak_ptr ---
    std::cout << "\nPart B: Fixed with weak_ptr" << std::endl;
    {
        auto node1 = std::make_shared<GoodNode>("Good1");
        auto node2 = std::make_shared<GoodNode>("Good2");
        
        // Forward link: shared ownership
        node1->next = node2;
        
        // Back link: weak reference (no ownership)
        node2->prev = node1;
        
        std::cout << "node1 use_count: " << node1.use_count() << std::endl;  // 1
        std::cout << "node2 use_count: " << node2.use_count() << std::endl;  // 2
        
        // Access through weak_ptr
        if (auto prevNode = node2->prev.lock()) {
            std::cout << "node2's prev is: " << prevNode->name << std::endl;
        }
    }
    std::cout << "After scope - both nodes properly destroyed!" << std::endl;
    
    // --- Part C: Build a Doubly-Linked List ---
    std::cout << "\nPart C: Doubly-linked list" << std::endl;
    
    // TODO: Create a chain of GoodNodes
    // node1 -> node2 -> node3
    // with prev weak_ptrs pointing back
    
    auto head = std::make_shared<GoodNode>("Head");
    auto middle = std::make_shared<GoodNode>("Middle");
    auto tail = std::make_shared<GoodNode>("Tail");
    
    // TODO: Set up forward links (next)
    // head->next = middle;
    // middle->next = tail;
    
    // TODO: Set up back links (prev)
    // middle->prev = head;
    // tail->prev = middle;
    
    std::cout << "List created and will be properly cleaned up" << std::endl;
}

// ============================================================
// TASK 3: weak_ptr Usage
// ============================================================

void task3_weak_ptr() {
    std::cout << "\n=== Task 3: weak_ptr Usage ===" << std::endl;
    
    // --- Part A: Creating weak_ptr ---
    std::cout << "\nPart A: Creating weak_ptr" << std::endl;
    
    std::shared_ptr<Resource> sp = std::make_shared<Resource>("Observed");
    std::weak_ptr<Resource> wp = sp;  // Create weak from shared
    
    std::cout << "shared_ptr use_count: " << sp.use_count() << std::endl;  // 1
    std::cout << "weak_ptr expired? " << (wp.expired() ? "yes" : "no") << std::endl;
    
    // --- Part B: Locking weak_ptr ---
    std::cout << "\nPart B: Locking weak_ptr" << std::endl;
    
    // Method 1: Use lock() which returns shared_ptr or nullptr
    if (auto locked = wp.lock()) {
        std::cout << "Successfully locked: " << locked->getName() << std::endl;
        std::cout << "use_count during lock: " << sp.use_count() << std::endl;
    }
    
    std::cout << "use_count after lock scope: " << sp.use_count() << std::endl;
    
    // --- Part C: Expired weak_ptr ---
    std::cout << "\nPart C: Expired weak_ptr" << std::endl;
    
    std::weak_ptr<Resource> orphanedWeak;
    {
        auto temporary = std::make_shared<Resource>("Temporary");
        orphanedWeak = temporary;
        
        std::cout << "Inside scope - expired? " 
                  << (orphanedWeak.expired() ? "yes" : "no") << std::endl;
        
        if (auto locked = orphanedWeak.lock()) {
            locked->use();
        }
    }
    
    std::cout << "Outside scope - expired? " 
              << (orphanedWeak.expired() ? "yes" : "no") << std::endl;
    
    // TODO: Try to lock and handle the null case
    if (auto locked = orphanedWeak.lock()) {
        std::cout << "This won't print - object is gone" << std::endl;
    } else {
        std::cout << "Weak pointer expired - object no longer exists" << std::endl;
    }
    
    // --- Part D: use_count from weak_ptr ---
    std::cout << "\nPart D: Checking use_count from weak_ptr" << std::endl;
    
    auto owner1 = std::make_shared<Resource>("Counted");
    auto owner2 = owner1;
    std::weak_ptr<Resource> observer = owner1;
    
    std::cout << "Owners: 2, weak says use_count = " << observer.use_count() << std::endl;
    
    owner2.reset();
    std::cout << "After reset: weak says use_count = " << observer.use_count() << std::endl;
    
    owner1.reset();
    std::cout << "After all reset: weak says use_count = " << observer.use_count() << std::endl;
    std::cout << "Weak expired? " << (observer.expired() ? "yes" : "no") << std::endl;
}

// ============================================================
// TASK 4: Real-World Patterns
// ============================================================

// Observer Pattern using weak_ptr
class Subject;

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onNotify(const std::string& message) = 0;
};

class ConcreteObserver : public Observer {
private:
    std::string name;
    
public:
    ConcreteObserver(const std::string& n) : name(n) {
        std::cout << "  [Observer '" << name << "' created]" << std::endl;
    }
    
    ~ConcreteObserver() {
        std::cout << "  [Observer '" << name << "' destroyed]" << std::endl;
    }
    
    void onNotify(const std::string& message) override {
        std::cout << "  " << name << " received: " << message << std::endl;
    }
};

class Subject {
private:
    std::vector<std::weak_ptr<Observer>> observers;
    
public:
    void addObserver(std::weak_ptr<Observer> observer) {
        observers.push_back(observer);
    }
    
    void notify(const std::string& message) {
        std::cout << "Notifying observers..." << std::endl;
        
        // Remove expired observers and notify active ones
        auto it = observers.begin();
        while (it != observers.end()) {
            if (auto obs = it->lock()) {
                obs->onNotify(message);
                ++it;
            } else {
                // Observer was destroyed, remove from list
                std::cout << "  (Removing expired observer)" << std::endl;
                it = observers.erase(it);
            }
        }
    }
    
    size_t observerCount() const { return observers.size(); }
};

void task4_real_world_patterns() {
    std::cout << "\n=== Task 4: Real-World Patterns ===" << std::endl;
    
    // --- Observer Pattern ---
    std::cout << "\nObserver Pattern with weak_ptr:" << std::endl;
    
    Subject subject;
    
    auto obs1 = std::make_shared<ConcreteObserver>("Observer1");
    auto obs2 = std::make_shared<ConcreteObserver>("Observer2");
    
    subject.addObserver(obs1);
    subject.addObserver(obs2);
    
    std::cout << "Total observers: " << subject.observerCount() << std::endl;
    subject.notify("First message");
    
    // Destroy one observer
    std::cout << "\nDestroying Observer1..." << std::endl;
    obs1.reset();
    
    subject.notify("Second message");
    std::cout << "Total observers after cleanup: " << subject.observerCount() << std::endl;
    
    // --- Cache Pattern ---
    std::cout << "\n--- Cache Pattern ---" << std::endl;
    
    // TODO: Implement a simple cache using weak_ptr
    // The cache doesn't keep objects alive, but can return them if they still exist
    
    std::vector<std::weak_ptr<Resource>> cache;
    
    // Add to cache
    auto item1 = std::make_shared<Resource>("CachedItem1");
    auto item2 = std::make_shared<Resource>("CachedItem2");
    
    cache.push_back(item1);
    cache.push_back(item2);
    
    std::cout << "Cache has " << cache.size() << " entries" << std::endl;
    
    // Access cached items
    for (size_t i = 0; i < cache.size(); ++i) {
        if (auto item = cache[i].lock()) {
            std::cout << "Cache hit: " << item->getName() << std::endl;
        } else {
            std::cout << "Cache miss at index " << i << std::endl;
        }
    }
    
    // Release one item
    std::cout << "\nReleasing item1..." << std::endl;
    item1.reset();
    
    // Try accessing again
    for (size_t i = 0; i < cache.size(); ++i) {
        if (auto item = cache[i].lock()) {
            std::cout << "Cache hit: " << item->getName() << std::endl;
        } else {
            std::cout << "Cache miss at index " << i << std::endl;
        }
    }
}

// ============================================================
// BONUS: enable_shared_from_this
// ============================================================

class Widget : public std::enable_shared_from_this<Widget> {
private:
    std::string name;
    
public:
    Widget(const std::string& n) : name(n) {
        std::cout << "  [Widget '" << name << "' created]" << std::endl;
    }
    
    ~Widget() {
        std::cout << "  [Widget '" << name << "' destroyed]" << std::endl;
    }
    
    std::shared_ptr<Widget> getShared() {
        return shared_from_this();
    }
    
    void asyncOperation(std::function<void(std::shared_ptr<Widget>)> callback) {
        // Safe: passes shared_ptr to callback
        callback(shared_from_this());
    }
    
    std::string getName() const { return name; }
};

void bonus_enable_shared_from_this() {
    std::cout << "\n=== Bonus: enable_shared_from_this ===" << std::endl;
    
    auto widget = std::make_shared<Widget>("SharedWidget");
    std::cout << "Initial use_count: " << widget.use_count() << std::endl;
    
    // Get another shared_ptr from inside the object
    auto anotherRef = widget->getShared();
    std::cout << "After getShared, use_count: " << widget.use_count() << std::endl;
    
    // Use in async-like callback
    widget->asyncOperation([](std::shared_ptr<Widget> w) {
        std::cout << "Callback received: " << w->getName() << std::endl;
        std::cout << "In callback, use_count: " << w.use_count() << std::endl;
    });
    
    std::cout << "Final use_count: " << widget.use_count() << std::endl;
}

// ============================================================
// DEMONSTRATION: Comparing Smart Pointer Types
// ============================================================

void demo_comparison() {
    std::cout << "\n=== Demo: Smart Pointer Comparison ===" << std::endl;
    
    std::cout << R"(
┌─────────────────────────────────────────────────────────────┐
│                 Smart Pointer Comparison                     │
├─────────────────┬───────────────┬───────────────────────────┤
│ Feature         │ unique_ptr    │ shared_ptr                │
├─────────────────┼───────────────┼───────────────────────────┤
│ Ownership       │ Exclusive     │ Shared (ref counted)      │
│ Copyable        │ No            │ Yes                       │
│ Moveable        │ Yes           │ Yes                       │
│ Overhead        │ ~0            │ Control block + atomics   │
│ Custom deleter  │ Part of type  │ Type erased               │
│ When to use     │ Default       │ Shared ownership needed   │
└─────────────────┴───────────────┴───────────────────────────┘

weak_ptr: Non-owning observer of shared_ptr. Use to break cycles
          and for caches/observers that shouldn't keep objects alive.
)" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 77: shared_ptr & weak_ptr             ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_basic_shared_ptr();
    task2_circular_references();
    task3_weak_ptr();
    task4_real_world_patterns();
    
    bonus_enable_shared_from_this();
    demo_comparison();
    
    std::cout << "\n=== Program End ===" << std::endl;
    std::cout << "Remaining Resource instances: " << Resource::getTotalInstances() << std::endl;
    
    return 0;
}
