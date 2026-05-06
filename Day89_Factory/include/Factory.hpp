#ifndef FACTORY_HPP
#define FACTORY_HPP

#include <iostream>
#include <memory>
#include <string>
#include <map>
#include <functional>
#include <vector>
#include <stdexcept>

// ============================================================================
// Simple Factory - Vehicle Example
// ============================================================================

namespace simple_factory {
    /**
     * @brief Base class for vehicles
     */
    class Vehicle {
    public:
        virtual ~Vehicle() = default;
        virtual void drive() const = 0;
        virtual std::string type() const = 0;
    };

    class Car : public Vehicle {
    public:
        void drive() const override {
            std::cout << "    Vroom! Driving a car\n";
        }
        std::string type() const override { return "Car"; }
    };

    class Motorcycle : public Vehicle {
    public:
        void drive() const override {
            std::cout << "    Brrmm! Riding a motorcycle\n";
        }
        std::string type() const override { return "Motorcycle"; }
    };

    class Truck : public Vehicle {
    public:
        void drive() const override {
            std::cout << "    Rumble! Driving a truck\n";
        }
        std::string type() const override { return "Truck"; }
    };

    /**
     * @brief Simple factory for creating vehicles
     * 
     * TODO: Implement the create method
     */
    class VehicleFactory {
    public:
        enum class Type { Car, Motorcycle, Truck };
        
        static std::unique_ptr<Vehicle> create(Type type) {
            switch (type) {
                case Type::Car:
                    std::cout << "  Factory creating Car\n";
                    return std::make_unique<Car>();
                case Type::Motorcycle:
                    std::cout << "  Factory creating Motorcycle\n";
                    return std::make_unique<Motorcycle>();
                case Type::Truck:
                    std::cout << "  Factory creating Truck\n";
                    return std::make_unique<Truck>();
            }
            throw std::invalid_argument("Unknown vehicle type");
        }
        
        // Alternative: String-based creation
        static std::unique_ptr<Vehicle> create(const std::string& type) {
            if (type == "car") return create(Type::Car);
            if (type == "motorcycle") return create(Type::Motorcycle);
            if (type == "truck") return create(Type::Truck);
            throw std::invalid_argument("Unknown vehicle type: " + type);
        }
    };
}


// ============================================================================
// Factory Method Pattern - Document Example
// ============================================================================

namespace factory_method {
    /**
     * @brief Product interface
     */
    class Document {
    public:
        virtual ~Document() = default;
        virtual void open() = 0;
        virtual void close() = 0;
        virtual void save() = 0;
        virtual std::string name() const = 0;
    };

    class TextDocument : public Document {
        std::string content_;
    public:
        void open() override { 
            std::cout << "    Opening text document\n"; 
        }
        void close() override { 
            std::cout << "    Closing text document\n"; 
        }
        void save() override { 
            std::cout << "    Saving text document\n"; 
        }
        std::string name() const override { return "TextDocument"; }
    };

    class SpreadsheetDocument : public Document {
        int rows_ = 100, cols_ = 26;
    public:
        void open() override { 
            std::cout << "    Opening spreadsheet (" << rows_ << "x" << cols_ << ")\n"; 
        }
        void close() override { 
            std::cout << "    Closing spreadsheet\n"; 
        }
        void save() override { 
            std::cout << "    Saving spreadsheet\n"; 
        }
        std::string name() const override { return "Spreadsheet"; }
    };

    class PresentationDocument : public Document {
        int slides_ = 0;
    public:
        void open() override { 
            std::cout << "    Opening presentation\n"; 
        }
        void close() override { 
            std::cout << "    Closing presentation\n"; 
        }
        void save() override { 
            std::cout << "    Saving presentation\n"; 
        }
        std::string name() const override { return "Presentation"; }
    };

    /**
     * @brief Creator (abstract) with factory method
     */
    class Application {
    public:
        virtual ~Application() = default;
        
        // Factory method - subclasses override this
        virtual std::unique_ptr<Document> createDocument() = 0;
        
        // Template method using the factory method
        void newDocument() {
            std::cout << "  Creating new document...\n";
            auto doc = createDocument();
            doc->open();
            documents_.push_back(std::move(doc));
        }
        
        void closeAll() {
            for (auto& doc : documents_) {
                doc->close();
            }
            documents_.clear();
        }
        
        size_t documentCount() const { return documents_.size(); }

    protected:
        std::vector<std::unique_ptr<Document>> documents_;
    };

    /**
     * @brief Concrete creator for text documents
     */
    class TextApplication : public Application {
    public:
        std::unique_ptr<Document> createDocument() override {
            return std::make_unique<TextDocument>();
        }
    };

    class SpreadsheetApplication : public Application {
    public:
        std::unique_ptr<Document> createDocument() override {
            return std::make_unique<SpreadsheetDocument>();
        }
    };

    class PresentationApplication : public Application {
    public:
        std::unique_ptr<Document> createDocument() override {
            return std::make_unique<PresentationDocument>();
        }
    };
}


// ============================================================================
// Abstract Factory Pattern - GUI Toolkit Example
// ============================================================================

namespace abstract_factory {
    // ----- Abstract Products -----
    
    class Button {
    public:
        virtual ~Button() = default;
        virtual void render() const = 0;
        virtual void onClick() const = 0;
    };

    class Checkbox {
    public:
        virtual ~Checkbox() = default;
        virtual void render() const = 0;
        virtual void toggle() = 0;
        virtual bool isChecked() const = 0;
    };

    class TextBox {
    public:
        virtual ~TextBox() = default;
        virtual void render() const = 0;
        virtual void setText(const std::string& text) = 0;
        virtual std::string getText() const = 0;
    };

    // ----- Concrete Products: Windows -----
    
    class WindowsButton : public Button {
    public:
        void render() const override {
            std::cout << "    [====Windows Button====]\n";
        }
        void onClick() const override {
            std::cout << "    Windows button clicked!\n";
        }
    };

    class WindowsCheckbox : public Checkbox {
        bool checked_ = false;
    public:
        void render() const override {
            std::cout << "    [" << (checked_ ? "X" : " ") << "] Windows Checkbox\n";
        }
        void toggle() override { checked_ = !checked_; }
        bool isChecked() const override { return checked_; }
    };

    class WindowsTextBox : public TextBox {
        std::string text_;
    public:
        void render() const override {
            std::cout << "    |" << text_ << "| (Windows TextBox)\n";
        }
        void setText(const std::string& text) override { text_ = text; }
        std::string getText() const override { return text_; }
    };

    // ----- Concrete Products: Mac -----
    
    class MacButton : public Button {
    public:
        void render() const override {
            std::cout << "    (  Mac Button  )\n";
        }
        void onClick() const override {
            std::cout << "    Mac button clicked!\n";
        }
    };

    class MacCheckbox : public Checkbox {
        bool checked_ = false;
    public:
        void render() const override {
            std::cout << "    (" << (checked_ ? "●" : "○") << ") Mac Checkbox\n";
        }
        void toggle() override { checked_ = !checked_; }
        bool isChecked() const override { return checked_; }
    };

    class MacTextBox : public TextBox {
        std::string text_;
    public:
        void render() const override {
            std::cout << "    ⌜" << text_ << "⌟ (Mac TextBox)\n";
        }
        void setText(const std::string& text) override { text_ = text; }
        std::string getText() const override { return text_; }
    };

    // ----- Abstract Factory -----
    
    class GUIFactory {
    public:
        virtual ~GUIFactory() = default;
        virtual std::unique_ptr<Button> createButton() const = 0;
        virtual std::unique_ptr<Checkbox> createCheckbox() const = 0;
        virtual std::unique_ptr<TextBox> createTextBox() const = 0;
    };

    // ----- Concrete Factories -----
    
    class WindowsFactory : public GUIFactory {
    public:
        std::unique_ptr<Button> createButton() const override {
            return std::make_unique<WindowsButton>();
        }
        std::unique_ptr<Checkbox> createCheckbox() const override {
            return std::make_unique<WindowsCheckbox>();
        }
        std::unique_ptr<TextBox> createTextBox() const override {
            return std::make_unique<WindowsTextBox>();
        }
    };

    class MacFactory : public GUIFactory {
    public:
        std::unique_ptr<Button> createButton() const override {
            return std::make_unique<MacButton>();
        }
        std::unique_ptr<Checkbox> createCheckbox() const override {
            return std::make_unique<MacCheckbox>();
        }
        std::unique_ptr<TextBox> createTextBox() const override {
            return std::make_unique<MacTextBox>();
        }
    };
}


// ============================================================================
// Registration-Based Factory
// ============================================================================

namespace registration_factory {
    class Shape {
    public:
        virtual ~Shape() = default;
        virtual void draw() const = 0;
        virtual double area() const = 0;
        virtual std::string name() const = 0;
    };

    class Circle : public Shape {
        double radius_;
    public:
        explicit Circle(double r = 1.0) : radius_(r) {}
        void draw() const override { std::cout << "    Drawing circle (r=" << radius_ << ")\n"; }
        double area() const override { return 3.14159 * radius_ * radius_; }
        std::string name() const override { return "Circle"; }
    };

    class Rectangle : public Shape {
        double width_, height_;
    public:
        Rectangle(double w = 1.0, double h = 1.0) : width_(w), height_(h) {}
        void draw() const override { 
            std::cout << "    Drawing rectangle (" << width_ << "x" << height_ << ")\n"; 
        }
        double area() const override { return width_ * height_; }
        std::string name() const override { return "Rectangle"; }
    };

    class Triangle : public Shape {
        double base_, height_;
    public:
        Triangle(double b = 1.0, double h = 1.0) : base_(b), height_(h) {}
        void draw() const override {
            std::cout << "    Drawing triangle (b=" << base_ << ", h=" << height_ << ")\n";
        }
        double area() const override { return 0.5 * base_ * height_; }
        std::string name() const override { return "Triangle"; }
    };

    /**
     * @brief Registration-based factory (extensible)
     * 
     * New shapes can be registered at runtime without modifying factory code.
     */
    class ShapeFactory {
    public:
        using Creator = std::function<std::unique_ptr<Shape>()>;
        
        // Register a creator function
        void registerShape(const std::string& name, Creator creator) {
            creators_[name] = std::move(creator);
            std::cout << "  Registered shape: " << name << "\n";
        }
        
        // Create a shape by name
        std::unique_ptr<Shape> create(const std::string& name) const {
            auto it = creators_.find(name);
            if (it == creators_.end()) {
                throw std::invalid_argument("Unknown shape: " + name);
            }
            return it->second();
        }
        
        // Check if shape is registered
        bool isRegistered(const std::string& name) const {
            return creators_.find(name) != creators_.end();
        }
        
        // List all registered shapes
        std::vector<std::string> registeredShapes() const {
            std::vector<std::string> names;
            for (const auto& [name, _] : creators_) {
                names.push_back(name);
            }
            return names;
        }

    private:
        std::map<std::string, Creator> creators_;
    };
}

#endif // FACTORY_HPP
