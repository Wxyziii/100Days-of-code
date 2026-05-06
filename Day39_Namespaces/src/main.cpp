/**
 * Day 39: Namespaces
 * 
 * This program demonstrates namespace creation, nesting,
 * using directives/declarations, and best practices.
 */

#include <iostream>
#include <string>
#include <cmath>

// ============================================================================
// TASK 1: Create Custom Namespace with Variables, Functions, and Classes
// ============================================================================
// TODO: Create a namespace called 'GameEngine' with:
// - A constant: const double VERSION = 1.0
// - A variable: std::string gameName
// - A function: void initialize(const std::string& name)
// - A class: Player with name and score

namespace GameEngine {
    // TODO: Add version constant
    // const double VERSION = 1.0;
    
    // TODO: Add game name variable
    // std::string gameName = "Unnamed Game";
    
    // TODO: Add initialize function
    // void initialize(const std::string& name) {
    //     gameName = name;
    //     std::cout << "GameEngine v" << VERSION << " initialized\n";
    //     std::cout << "Game: " << gameName << "\n";
    // }
    
    // TODO: Add Player class
    // class Player {
    // private:
    //     std::string name;
    //     int score;
    // public:
    //     Player(const std::string& n) : name(n), score(0) {}
    //     void addScore(int points) { score += points; }
    //     void display() const {
    //         std::cout << "Player: " << name << ", Score: " << score << "\n";
    //     }
    // };
    
    void placeholder() {
        std::cout << "[Implement GameEngine namespace]\n";
    }
}

// ============================================================================
// TASK 2: Implement Nested Namespaces
// ============================================================================
// TODO: Create a MathLib namespace with nested namespaces:
// - MathLib::Constants (pi, e, golden_ratio)
// - MathLib::Geometry (circleArea, rectangleArea)
// - MathLib::Algebra (quadratic solver)

// C++17 nested namespace syntax
namespace MathLib::Constants {
    // TODO: Add mathematical constants
    // constexpr double PI = 3.14159265358979;
    // constexpr double E = 2.71828182845905;
    // constexpr double GOLDEN_RATIO = 1.61803398874989;
}

namespace MathLib::Geometry {
    // TODO: Add geometry functions
    // double circleArea(double radius) {
    //     return Constants::PI * radius * radius;
    // }
    // 
    // double rectangleArea(double width, double height) {
    //     return width * height;
    // }
    // 
    // double triangleArea(double base, double height) {
    //     return 0.5 * base * height;
    // }
}

namespace MathLib::Algebra {
    // TODO: Add algebra functions
    // struct QuadraticResult {
    //     double x1, x2;
    //     bool hasRealRoots;
    // };
    // 
    // QuadraticResult solveQuadratic(double a, double b, double c) {
    //     QuadraticResult result;
    //     double discriminant = b * b - 4 * a * c;
    //     result.hasRealRoots = (discriminant >= 0);
    //     if (result.hasRealRoots) {
    //         result.x1 = (-b + std::sqrt(discriminant)) / (2 * a);
    //         result.x2 = (-b - std::sqrt(discriminant)) / (2 * a);
    //     }
    //     return result;
    // }
}

// ============================================================================
// TASK 3: Demonstrate using Declarations and Directives
// ============================================================================
void demonstrateUsing() {
    std::cout << "\n--- Using Declarations and Directives ---\n";
    
    // TODO: Use 'using' declaration for specific items
    // using MathLib::Constants::PI;
    // using MathLib::Geometry::circleArea;
    // 
    // std::cout << "PI = " << PI << "\n";
    // std::cout << "Circle area (r=5): " << circleArea(5) << "\n";
    
    // TODO: Use 'using' directive for entire namespace (in limited scope)
    // {
    //     using namespace MathLib::Geometry;
    //     std::cout << "Rectangle area: " << rectangleArea(4, 5) << "\n";
    //     std::cout << "Triangle area: " << triangleArea(6, 3) << "\n";
    // }
    
    // TODO: Use namespace alias for long paths
    // namespace Const = MathLib::Constants;
    // std::cout << "Golden ratio: " << Const::GOLDEN_RATIO << "\n";
    
    std::cout << "[Implement using demonstrations]\n";
}

// ============================================================================
// TASK 4: Anonymous Namespace for File-Local Variables
// ============================================================================
// TODO: Create an anonymous namespace with:
// - A helper function that's only visible in this file
// - A configuration variable that's file-local

namespace {
    // TODO: Add file-local variables and functions
    // int instanceCount = 0;
    // 
    // void incrementInstances() {
    //     instanceCount++;
    //     std::cout << "Instance count: " << instanceCount << "\n";
    // }
    // 
    // const std::string INTERNAL_VERSION = "internal-1.0";
    
    void anonymousPlaceholder() {
        std::cout << "[Items in anonymous namespace are file-local]\n";
    }
}

void demonstrateAnonymous() {
    std::cout << "\n--- Anonymous Namespace Demo ---\n";
    
    // TODO: Use the anonymous namespace items
    // incrementInstances();
    // incrementInstances();
    // std::cout << "Internal version: " << INTERNAL_VERSION << "\n";
    
    anonymousPlaceholder();
}

// ============================================================================
// TASK 5: API Versioning with Inline Namespaces
// ============================================================================
// TODO: Create a versioned API using inline namespaces

namespace MyAPI {
    // Version 1.0 (older, not inline)
    namespace v1 {
        // TODO: Add v1 implementation
        // struct Config {
        //     std::string name;
        //     int value;
        // };
        // 
        // void process(const Config& cfg) {
        //     std::cout << "v1::process: " << cfg.name << " = " << cfg.value << "\n";
        // }
    }
    
    // Version 2.0 (current, inline = default)
    inline namespace v2 {
        // TODO: Add v2 implementation with more features
        // struct Config {
        //     std::string name;
        //     int value;
        //     bool enabled;  // New in v2!
        //     
        //     Config(const std::string& n = "", int v = 0, bool e = true)
        //         : name(n), value(v), enabled(e) {}
        // };
        // 
        // void process(const Config& cfg) {
        //     std::cout << "v2::process: " << cfg.name << " = " << cfg.value;
        //     std::cout << (cfg.enabled ? " [enabled]" : " [disabled]") << "\n";
        // }
    }
}

void demonstrateInlineNamespaces() {
    std::cout << "\n--- Inline Namespaces (API Versioning) ---\n";
    
    // TODO: Show how inline namespace works
    // // Using default (v2)
    // MyAPI::Config cfg1("setting", 42, true);
    // MyAPI::process(cfg1);
    // 
    // // Explicitly using v1
    // MyAPI::v1::Config cfg2{"legacy", 10};
    // MyAPI::v1::process(cfg2);
    // 
    // // Explicitly using v2
    // MyAPI::v2::Config cfg3("explicit_v2", 100, false);
    // MyAPI::v2::process(cfg3);
    
    std::cout << "[Implement inline namespace demonstration]\n";
}

// ============================================================================
// Namespace Conflict Demonstration
// ============================================================================
namespace CompanyA {
    void process() { std::cout << "CompanyA::process()\n"; }
}

namespace CompanyB {
    void process() { std::cout << "CompanyB::process()\n"; }
}

void demonstrateConflictResolution() {
    std::cout << "\n--- Namespace Conflict Resolution ---\n";
    
    // Without namespaces, these would conflict!
    CompanyA::process();
    CompanyB::process();
    
    // Using declaration to bring one in
    using CompanyA::process;
    process();  // Calls CompanyA::process
    
    // Can still explicitly call the other
    CompanyB::process();
}

// ============================================================================
// Namespace Extension (adding to existing namespace)
// ============================================================================
namespace GameEngine {
    // TODO: Extend the GameEngine namespace with more functionality
    // namespace Audio {
    //     void playSound(const std::string& sound) {
    //         std::cout << "Playing sound: " << sound << "\n";
    //     }
    // }
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 39: Namespaces ===\n";
    
    // Task 1: Custom namespace
    std::cout << "\n--- Task 1: Custom Namespace ---\n";
    GameEngine::placeholder();
    // TODO: After implementing, use:
    // GameEngine::initialize("My Awesome Game");
    // GameEngine::Player player("Alice");
    // player.addScore(100);
    // player.display();
    
    // Task 2: Nested namespaces
    std::cout << "\n--- Task 2: Nested Namespaces ---\n";
    std::cout << "[Implement MathLib with nested namespaces]\n";
    // TODO: After implementing:
    // std::cout << "PI = " << MathLib::Constants::PI << "\n";
    // std::cout << "Circle area (r=3): " << MathLib::Geometry::circleArea(3) << "\n";
    // auto result = MathLib::Algebra::solveQuadratic(1, -5, 6);
    // if (result.hasRealRoots) {
    //     std::cout << "Roots: " << result.x1 << ", " << result.x2 << "\n";
    // }
    
    // Task 3: Using declarations and directives
    demonstrateUsing();
    
    // Task 4: Anonymous namespace
    demonstrateAnonymous();
    
    // Task 5: Inline namespaces
    demonstrateInlineNamespaces();
    
    // Bonus: Conflict resolution
    demonstrateConflictResolution();
    
    // Standard namespace usage reminder
    std::cout << "\n--- std Namespace Best Practices ---\n";
    std::cout << "1. In headers: Always use std::\n";
    std::cout << "2. In .cpp files: 'using namespace std;' is OK in limited scope\n";
    std::cout << "3. Better: 'using std::cout; using std::string;'\n";
    
    std::cout << "\n=== Key Points ===\n";
    std::cout << "1. Namespaces prevent naming conflicts\n";
    std::cout << "2. Use :: for scope resolution\n";
    std::cout << "3. 'using' brings names into scope\n";
    std::cout << "4. Anonymous namespaces = file-local\n";
    std::cout << "5. Inline namespaces for API versioning\n";
    
    return 0;
}
