/**
 * Day 90: Design Pattern - Observer
 * 
 * This program demonstrates the Observer design pattern:
 * - Classic Observer pattern
 * - Modern std::function-based observers
 * - Event systems
 * - Property change notification
 * - Thread-safe observers
 */

#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "Observer.hpp"

// ============================================================================
// Task 1: Weather Station (Classic Observer)
// ============================================================================

namespace Task1 {
    using namespace weather;
    
    /**
     * TODO: Test the weather station observer pattern
     */
    void run() {
        std::cout << "\n=== Task 1: Weather Station (Classic Observer) ===\n";
        
        WeatherStation station;
        
        std::cout << "\nCreating displays and attaching to station:\n";
        CurrentConditionsDisplay currentDisplay(station);
        StatisticsDisplay statsDisplay(station);
        ForecastDisplay forecastDisplay(station);
        
        std::cout << "\nFirst weather update:\n";
        station.setMeasurements(22.0f, 65.0f, 1013.0f);
        
        std::cout << "\nSecond weather update:\n";
        station.setMeasurements(24.5f, 70.0f, 1010.0f);
        
        std::cout << "\nThird weather update:\n";
        station.setMeasurements(20.0f, 90.0f, 995.0f);
        
        // Demonstrate detach
        std::cout << "\nDetaching forecast display and updating:\n";
        station.detach(&forecastDisplay);
        station.setMeasurements(25.0f, 60.0f, 1025.0f);
    }
}

// ============================================================================
// Task 2: Modern Observable with Subscription
// ============================================================================

namespace Task2 {
    using namespace modern;
    
    /**
     * TODO: Test modern std::function-based observer
     */
    void run() {
        std::cout << "\n=== Task 2: Modern Observable ===\n";
        
        Observable<int> numberObservable;
        
        std::cout << "\nSubscribing observers:\n";
        auto sub1 = numberObservable.subscribe([](int value) {
            std::cout << "  Observer 1: received " << value << "\n";
        });
        
        auto sub2 = numberObservable.subscribe([](int value) {
            std::cout << "  Observer 2: received " << value << " (squared = " 
                      << value * value << ")\n";
        });
        
        std::cout << "  Subscriber count: " << numberObservable.subscriberCount() << "\n";
        
        std::cout << "\nNotifying with value 5:\n";
        numberObservable.notify(5);
        
        std::cout << "\nNotifying with value 10:\n";
        numberObservable.notify(10);
        
        std::cout << "\nUnsubscribing observer 1:\n";
        sub1.unsubscribe();
        std::cout << "  Subscriber count: " << numberObservable.subscriberCount() << "\n";
        
        std::cout << "\nNotifying with value 7:\n";
        numberObservable.notify(7);
        
        // Observable with multiple parameters
        std::cout << "\nObservable with multiple parameters:\n";
        Observable<std::string, int> messageObservable;
        
        messageObservable.subscribe([](const std::string& msg, int priority) {
            std::cout << "  [Priority " << priority << "] " << msg << "\n";
        });
        
        messageObservable.notify("Hello World", 1);
        messageObservable.notify("Important message", 5);
    }
}

// ============================================================================
// Task 3: Event System
// ============================================================================

namespace Task3 {
    using namespace events;
    
    /**
     * TODO: Test event dispatcher
     */
    void run() {
        std::cout << "\n=== Task 3: Event System ===\n";
        
        EventDispatcher dispatcher;
        
        // Subscribe to click events
        dispatcher.subscribe("click", [](const Event& e) {
            const auto& click = static_cast<const ClickEvent&>(e);
            std::cout << "  Click handler: position (" << click.x << ", " << click.y << ")\n";
        });
        
        // Another click handler
        dispatcher.subscribe("click", [](const Event& e) {
            const auto& click = static_cast<const ClickEvent&>(e);
            if (click.x > 100) {
                std::cout << "  Click handler 2: Click is on the right side!\n";
            }
        });
        
        // Subscribe to key events
        dispatcher.subscribe("key", [](const Event& e) {
            const auto& key = static_cast<const KeyEvent&>(e);
            std::cout << "  Key handler: '" << key.key << "' " 
                      << (key.pressed ? "pressed" : "released") << "\n";
        });
        
        std::cout << "\nDispatching events:\n";
        
        std::cout << "\nClick at (50, 100):\n";
        dispatcher.dispatch(ClickEvent(50, 100));
        
        std::cout << "\nClick at (150, 200):\n";
        dispatcher.dispatch(ClickEvent(150, 200));
        
        std::cout << "\nKey 'A' pressed:\n";
        dispatcher.dispatch(KeyEvent('A', true));
        
        std::cout << "\nKey 'A' released:\n";
        dispatcher.dispatch(KeyEvent('A', false));
    }
}

// ============================================================================
// Task 4: Property Change Notification
// ============================================================================

namespace Task4 {
    using namespace property;
    
    /**
     * @brief Model class with observable properties
     */
    class User {
    public:
        Property<std::string> name;
        Property<int> age;
        Property<bool> active;
        
        User(const std::string& n, int a) : name(n), age(a), active(true) {}
    };
    
    /**
     * TODO: Test property change notifications
     */
    void run() {
        std::cout << "\n=== Task 4: Property Change Notification ===\n";
        
        User user("Alice", 25);
        
        // Subscribe to name changes
        user.name.onChange([](const std::string& oldVal, const std::string& newVal) {
            std::cout << "  Name changed: \"" << oldVal << "\" -> \"" << newVal << "\"\n";
        });
        
        // Subscribe to age changes
        user.age.onChange([](int oldVal, int newVal) {
            std::cout << "  Age changed: " << oldVal << " -> " << newVal << "\n";
        });
        
        // Subscribe to active changes
        user.active.onChange([](bool oldVal, bool newVal) {
            std::cout << "  Active changed: " << std::boolalpha 
                      << oldVal << " -> " << newVal << "\n";
        });
        
        std::cout << "\nInitial state:\n";
        std::cout << "  Name: " << user.name.get() << "\n";
        std::cout << "  Age: " << user.age.get() << "\n";
        std::cout << "  Active: " << user.active.get() << "\n";
        
        std::cout << "\nMaking changes:\n";
        user.name = "Bob";
        user.age = 30;
        user.active = false;
        
        std::cout << "\nSetting same value (no notification):\n";
        user.name = "Bob";  // Same value - no notification
        
        std::cout << "\nMultiple property updates:\n";
        user.name = "Charlie";
        user.age = 35;
        user.active = true;
    }
}

// ============================================================================
// Task 5: Thread-Safe Observer
// ============================================================================

namespace Task5 {
    using namespace thread_safe;
    
    /**
     * TODO: Test thread-safe observer
     */
    void run() {
        std::cout << "\n=== Task 5: Thread-Safe Observer ===\n";
        
        ThreadSafeObservable<int> observable;
        
        // Subscribe from main thread
        int mainId = observable.subscribe([](int value) {
            std::cout << "  Main thread observer: " << value << "\n";
        });
        
        std::cout << "\nSubscribing from multiple threads:\n";
        
        // Create threads that subscribe and receive notifications
        std::vector<std::thread> threads;
        
        for (int i = 1; i <= 3; ++i) {
            threads.emplace_back([&observable, i] {
                // Subscribe
                int id = observable.subscribe([i](int value) {
                    std::cout << "  Thread " << i << " observer: " << value << "\n";
                });
                
                // Wait a bit
                std::this_thread::sleep_for(std::chrono::milliseconds(100 * i));
                
                // Unsubscribe
                observable.unsubscribe(id);
            });
        }
        
        // Notify from main thread
        std::cout << "\nNotifying from main thread:\n";
        for (int i = 0; i < 3; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
            std::cout << "  Notifying value " << i * 10 << ":\n";
            observable.notify(i * 10);
        }
        
        // Wait for all threads
        for (auto& t : threads) {
            t.join();
        }
        
        std::cout << "\nFinal subscriber count: " << observable.subscriberCount() << "\n";
    }
}

// ============================================================================
// Bonus: Observer with Weak Pointers
// ============================================================================

namespace Bonus {
    using namespace safe;
    
    /**
     * @brief Concrete observer using shared_ptr
     */
    class NewsSubscriber : public Observer {
    public:
        explicit NewsSubscriber(const std::string& name) : name_(name) {
            std::cout << "  " << name_ << " subscribed\n";
        }
        
        ~NewsSubscriber() {
            std::cout << "  " << name_ << " destroyed\n";
        }
        
        void onNotify(const std::string& event, const std::any& data) override {
            std::cout << "  " << name_ << " received: " << event;
            if (data.has_value()) {
                try {
                    std::cout << " - " << std::any_cast<std::string>(data);
                } catch (...) {}
            }
            std::cout << "\n";
        }
        
    private:
        std::string name_;
    };
    
    void run() {
        std::cout << "\n=== Bonus: Observer with Weak Pointers ===\n";
        
        Subject newsAgency;
        
        // Create observers with shared_ptr
        auto subscriber1 = std::make_shared<NewsSubscriber>("Alice");
        auto subscriber2 = std::make_shared<NewsSubscriber>("Bob");
        auto subscriber3 = std::make_shared<NewsSubscriber>("Charlie");
        
        newsAgency.attach(subscriber1);
        newsAgency.attach(subscriber2);
        newsAgency.attach(subscriber3);
        
        std::cout << "Observer count: " << newsAgency.observerCount() << "\n";
        
        std::cout << "\nPublishing news:\n";
        newsAgency.notify("Breaking News", std::string("Stock market hits record high!"));
        
        // Let subscriber2 go out of scope
        std::cout << "\nDropping Bob's subscription:\n";
        subscriber2.reset();
        
        std::cout << "\nObserver count after drop: " << newsAgency.observerCount() << "\n";
        
        std::cout << "\nPublishing more news:\n";
        newsAgency.notify("Sports Update", std::string("Local team wins championship!"));
        
        // Explicit detach
        std::cout << "\nExplicitly detaching Charlie:\n";
        newsAgency.detach(subscriber3);
        std::cout << "Observer count: " << newsAgency.observerCount() << "\n";
        
        std::cout << "\nFinal news:\n";
        newsAgency.notify("Weather", std::string("Sunny skies expected!"));
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 90: Design Pattern - Observer             \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    std::cout << "\nCongratulations! You've completed Days 81-90!\n";
    std::cout << "You've learned advanced C++ topics:\n";
    std::cout << "  - Condition Variables & Async/Futures\n";
    std::cout << "  - RAII & Rule of Five\n";
    std::cout << "  - Type Traits & SFINAE\n";
    std::cout << "  - Variadic Templates & constexpr\n";
    std::cout << "  - Design Patterns: Singleton, Factory, Observer\n";
    
    return 0;
}
