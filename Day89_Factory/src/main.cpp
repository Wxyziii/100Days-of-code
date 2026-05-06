/**
 * Day 89: Design Pattern - Factory
 * 
 * This program demonstrates the Factory design pattern:
 * - Simple Factory
 * - Factory Method
 * - Abstract Factory
 * - Registration-based Factory
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "Factory.hpp"

// ============================================================================
// Task 1: Simple Factory
// ============================================================================

namespace Task1 {
    using namespace simple_factory;
    
    /**
     * TODO: Use the VehicleFactory to create different vehicles
     */
    void run() {
        std::cout << "\n=== Task 1: Simple Factory ===\n";
        
        std::cout << "\nCreating vehicles by enum:\n";
        auto car = VehicleFactory::create(VehicleFactory::Type::Car);
        auto motorcycle = VehicleFactory::create(VehicleFactory::Type::Motorcycle);
        auto truck = VehicleFactory::create(VehicleFactory::Type::Truck);
        
        std::cout << "\nDriving vehicles:\n";
        car->drive();
        motorcycle->drive();
        truck->drive();
        
        std::cout << "\nCreating vehicles by string:\n";
        auto vehicle1 = VehicleFactory::create("car");
        auto vehicle2 = VehicleFactory::create("motorcycle");
        
        std::cout << "\nVehicle types:\n";
        std::cout << "  vehicle1 type: " << vehicle1->type() << "\n";
        std::cout << "  vehicle2 type: " << vehicle2->type() << "\n";
        
        // Error handling
        std::cout << "\nError handling:\n";
        try {
            auto unknown = VehicleFactory::create("bicycle");
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
        }
    }
}

// ============================================================================
// Task 2: Factory Method
// ============================================================================

namespace Task2 {
    using namespace factory_method;
    
    /**
     * TODO: Use factory method to create different document types
     */
    void run() {
        std::cout << "\n=== Task 2: Factory Method ===\n";
        
        std::cout << "\nText Application:\n";
        TextApplication textApp;
        textApp.newDocument();
        textApp.newDocument();
        std::cout << "  Document count: " << textApp.documentCount() << "\n";
        
        std::cout << "\nSpreadsheet Application:\n";
        SpreadsheetApplication spreadsheetApp;
        spreadsheetApp.newDocument();
        std::cout << "  Document count: " << spreadsheetApp.documentCount() << "\n";
        
        std::cout << "\nPresentation Application:\n";
        PresentationApplication presentationApp;
        presentationApp.newDocument();
        presentationApp.newDocument();
        presentationApp.newDocument();
        std::cout << "  Document count: " << presentationApp.documentCount() << "\n";
        
        std::cout << "\nClosing all documents:\n";
        textApp.closeAll();
        spreadsheetApp.closeAll();
        presentationApp.closeAll();
        
        // Demonstrate polymorphism with factory method
        std::cout << "\nPolymorphic usage:\n";
        std::vector<std::unique_ptr<Application>> apps;
        apps.push_back(std::make_unique<TextApplication>());
        apps.push_back(std::make_unique<SpreadsheetApplication>());
        apps.push_back(std::make_unique<PresentationApplication>());
        
        for (auto& app : apps) {
            app->newDocument();
        }
    }
}

// ============================================================================
// Task 3: Abstract Factory
// ============================================================================

namespace Task3 {
    using namespace abstract_factory;
    
    /**
     * @brief Application using GUI factory
     */
    class Application {
    public:
        Application(const GUIFactory& factory)
            : button_(factory.createButton())
            , checkbox_(factory.createCheckbox())
            , textBox_(factory.createTextBox()) {
        }
        
        void render() {
            button_->render();
            checkbox_->render();
            textBox_->render();
        }
        
        void interact() {
            button_->onClick();
            checkbox_->toggle();
            textBox_->setText("Hello World");
        }
        
    private:
        std::unique_ptr<Button> button_;
        std::unique_ptr<Checkbox> checkbox_;
        std::unique_ptr<TextBox> textBox_;
    };
    
    /**
     * TODO: Use abstract factory to create platform-specific GUI
     */
    void run() {
        std::cout << "\n=== Task 3: Abstract Factory ===\n";
        
        std::cout << "\nWindows GUI:\n";
        {
            WindowsFactory windowsFactory;
            Application app(windowsFactory);
            app.render();
            app.interact();
            std::cout << "  After interaction:\n";
            app.render();
        }
        
        std::cout << "\nMac GUI:\n";
        {
            MacFactory macFactory;
            Application app(macFactory);
            app.render();
            app.interact();
            std::cout << "  After interaction:\n";
            app.render();
        }
        
        // Factory selection at runtime
        std::cout << "\nRuntime factory selection:\n";
        std::string platform = "mac";  // Could come from config or detection
        
        std::unique_ptr<GUIFactory> factory;
        if (platform == "windows") {
            factory = std::make_unique<WindowsFactory>();
        } else {
            factory = std::make_unique<MacFactory>();
        }
        
        auto button = factory->createButton();
        button->render();
    }
}

// ============================================================================
// Task 4: Registration-Based Factory
// ============================================================================

namespace Task4 {
    using namespace registration_factory;
    
    /**
     * @brief Custom shape that can be registered
     */
    class Hexagon : public Shape {
        double side_;
    public:
        explicit Hexagon(double s = 1.0) : side_(s) {}
        void draw() const override { 
            std::cout << "    Drawing hexagon (side=" << side_ << ")\n"; 
        }
        double area() const override { 
            return 2.598 * side_ * side_;  // Approximate
        }
        std::string name() const override { return "Hexagon"; }
    };
    
    /**
     * TODO: Use registration-based factory
     */
    void run() {
        std::cout << "\n=== Task 4: Registration-Based Factory ===\n";
        
        ShapeFactory factory;
        
        // Register built-in shapes
        std::cout << "\nRegistering shapes:\n";
        factory.registerShape("circle", [] { 
            return std::make_unique<Circle>(5.0); 
        });
        factory.registerShape("rectangle", [] { 
            return std::make_unique<Rectangle>(4.0, 3.0); 
        });
        factory.registerShape("triangle", [] { 
            return std::make_unique<Triangle>(6.0, 4.0); 
        });
        
        // Register custom shape
        factory.registerShape("hexagon", [] {
            return std::make_unique<Hexagon>(2.0);
        });
        
        // List registered shapes
        std::cout << "\nRegistered shapes:\n";
        for (const auto& name : factory.registeredShapes()) {
            std::cout << "  - " << name << "\n";
        }
        
        // Create shapes
        std::cout << "\nCreating and drawing shapes:\n";
        auto circle = factory.create("circle");
        auto rect = factory.create("rectangle");
        auto hex = factory.create("hexagon");
        
        circle->draw();
        rect->draw();
        hex->draw();
        
        // Calculate areas
        std::cout << "\nShape areas:\n";
        std::cout << "  " << circle->name() << " area: " << circle->area() << "\n";
        std::cout << "  " << rect->name() << " area: " << rect->area() << "\n";
        std::cout << "  " << hex->name() << " area: " << hex->area() << "\n";
        
        // Error handling
        std::cout << "\nError handling:\n";
        try {
            auto unknown = factory.create("pentagon");
        } catch (const std::exception& e) {
            std::cout << "  Caught: " << e.what() << "\n";
        }
    }
}

// ============================================================================
// Task 5: Factory with Configuration
// ============================================================================

namespace Task5 {
    /**
     * @brief Enemy in a game
     */
    class Enemy {
    public:
        virtual ~Enemy() = default;
        virtual void attack() const = 0;
        virtual int health() const = 0;
        virtual int damage() const = 0;
        virtual std::string type() const = 0;
    };
    
    class Goblin : public Enemy {
        int health_ = 30;
    public:
        void attack() const override { std::cout << "    Goblin scratches!\n"; }
        int health() const override { return health_; }
        int damage() const override { return 5; }
        std::string type() const override { return "Goblin"; }
    };
    
    class Orc : public Enemy {
        int health_ = 80;
    public:
        void attack() const override { std::cout << "    Orc smashes!\n"; }
        int health() const override { return health_; }
        int damage() const override { return 15; }
        std::string type() const override { return "Orc"; }
    };
    
    class Dragon : public Enemy {
        int health_ = 500;
    public:
        void attack() const override { std::cout << "    Dragon breathes fire!\n"; }
        int health() const override { return health_; }
        int damage() const override { return 50; }
        std::string type() const override { return "Dragon"; }
    };
    
    /**
     * @brief Factory that creates enemies based on difficulty
     */
    class EnemyFactory {
    public:
        enum class Difficulty { Easy, Normal, Hard };
        
        static void setDifficulty(Difficulty d) { difficulty_ = d; }
        
        static std::unique_ptr<Enemy> createRandom() {
            int roll = rand() % 100;
            
            switch (difficulty_) {
                case Difficulty::Easy:
                    if (roll < 70) return std::make_unique<Goblin>();
                    if (roll < 95) return std::make_unique<Orc>();
                    return std::make_unique<Dragon>();
                    
                case Difficulty::Normal:
                    if (roll < 50) return std::make_unique<Goblin>();
                    if (roll < 85) return std::make_unique<Orc>();
                    return std::make_unique<Dragon>();
                    
                case Difficulty::Hard:
                    if (roll < 20) return std::make_unique<Goblin>();
                    if (roll < 60) return std::make_unique<Orc>();
                    return std::make_unique<Dragon>();
            }
            return std::make_unique<Goblin>();
        }
        
        static std::vector<std::unique_ptr<Enemy>> createWave(int count) {
            std::vector<std::unique_ptr<Enemy>> wave;
            for (int i = 0; i < count; ++i) {
                wave.push_back(createRandom());
            }
            return wave;
        }
        
    private:
        static Difficulty difficulty_;
    };
    
    EnemyFactory::Difficulty EnemyFactory::difficulty_ = EnemyFactory::Difficulty::Normal;
    
    void run() {
        std::cout << "\n=== Task 5: Factory with Configuration ===\n";
        
        srand(42);  // Seed for reproducibility
        
        std::cout << "\nEasy difficulty (mostly goblins):\n";
        EnemyFactory::setDifficulty(EnemyFactory::Difficulty::Easy);
        auto easyWave = EnemyFactory::createWave(5);
        for (const auto& enemy : easyWave) {
            std::cout << "  " << enemy->type() << " (HP: " << enemy->health() << ")\n";
        }
        
        std::cout << "\nNormal difficulty:\n";
        EnemyFactory::setDifficulty(EnemyFactory::Difficulty::Normal);
        auto normalWave = EnemyFactory::createWave(5);
        for (const auto& enemy : normalWave) {
            std::cout << "  " << enemy->type() << " (HP: " << enemy->health() << ")\n";
        }
        
        std::cout << "\nHard difficulty (more dragons):\n";
        EnemyFactory::setDifficulty(EnemyFactory::Difficulty::Hard);
        auto hardWave = EnemyFactory::createWave(5);
        for (const auto& enemy : hardWave) {
            std::cout << "  " << enemy->type() << " (HP: " << enemy->health() << ")\n";
            enemy->attack();
        }
    }
}

// ============================================================================
// Bonus: Factory + Builder Combination
// ============================================================================

namespace Bonus {
    /**
     * @brief Pizza with configurable toppings
     */
    class Pizza {
    public:
        void setDough(const std::string& d) { dough_ = d; }
        void setSauce(const std::string& s) { sauce_ = s; }
        void addTopping(const std::string& t) { toppings_.push_back(t); }
        
        void describe() const {
            std::cout << "  Pizza with " << dough_ << " dough, " << sauce_ << " sauce\n";
            std::cout << "  Toppings: ";
            for (const auto& t : toppings_) std::cout << t << " ";
            std::cout << "\n";
        }
        
    private:
        std::string dough_;
        std::string sauce_;
        std::vector<std::string> toppings_;
    };
    
    /**
     * @brief Builder for pizza
     */
    class PizzaBuilder {
    public:
        virtual ~PizzaBuilder() = default;
        virtual void buildDough() = 0;
        virtual void buildSauce() = 0;
        virtual void buildToppings() = 0;
        
        void createNew() { pizza_ = std::make_unique<Pizza>(); }
        std::unique_ptr<Pizza> getPizza() { return std::move(pizza_); }
        
    protected:
        std::unique_ptr<Pizza> pizza_;
    };
    
    class MargheritaBuilder : public PizzaBuilder {
    public:
        void buildDough() override { pizza_->setDough("thin"); }
        void buildSauce() override { pizza_->setSauce("tomato"); }
        void buildToppings() override {
            pizza_->addTopping("mozzarella");
            pizza_->addTopping("basil");
        }
    };
    
    class MeatLoversBuilder : public PizzaBuilder {
    public:
        void buildDough() override { pizza_->setDough("thick"); }
        void buildSauce() override { pizza_->setSauce("BBQ"); }
        void buildToppings() override {
            pizza_->addTopping("pepperoni");
            pizza_->addTopping("sausage");
            pizza_->addTopping("bacon");
            pizza_->addTopping("ham");
        }
    };
    
    /**
     * @brief Director/Factory that uses builders
     */
    class PizzaFactory {
    public:
        static std::unique_ptr<Pizza> createMargherita() {
            MargheritaBuilder builder;
            return construct(builder);
        }
        
        static std::unique_ptr<Pizza> createMeatLovers() {
            MeatLoversBuilder builder;
            return construct(builder);
        }
        
    private:
        static std::unique_ptr<Pizza> construct(PizzaBuilder& builder) {
            builder.createNew();
            builder.buildDough();
            builder.buildSauce();
            builder.buildToppings();
            return builder.getPizza();
        }
    };
    
    void run() {
        std::cout << "\n=== Bonus: Factory + Builder ===\n";
        
        std::cout << "\nMargherita Pizza:\n";
        auto margherita = PizzaFactory::createMargherita();
        margherita->describe();
        
        std::cout << "\nMeat Lovers Pizza:\n";
        auto meatLovers = PizzaFactory::createMeatLovers();
        meatLovers->describe();
    }
}

// ============================================================================
// Main
// ============================================================================

int main() {
    std::cout << "=================================================\n";
    std::cout << "   Day 89: Design Pattern - Factory              \n";
    std::cout << "=================================================\n";

    Task1::run();
    Task2::run();
    Task3::run();
    Task4::run();
    Task5::run();
    Bonus::run();

    std::cout << "\n=== All tasks completed! ===\n";
    return 0;
}
