/**
 * Day 26: Static Members and Methods
 * 
 * Learn about class-level data and methods shared by all objects.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>
#include <vector>

// ============================================
// TODO 1: Object Counter
// Create a Player class that:
// - Has static int playerCount
// - Increments count in constructor
// - Decrements count in destructor
// - Has static getPlayerCount() method
// ============================================

class Player {
private:
    std::string name;
    // TODO 1: Add static member for counting
    
public:
    Player(const std::string& n) : name(n) {
        // TODO 1: Increment counter
        std::cout << "Player " << name << " joined" << std::endl;
    }
    
    ~Player() {
        // TODO 1: Decrement counter
        std::cout << "Player " << name << " left" << std::endl;
    }
    
    // TODO 1: Add static getPlayerCount() method
    
    
    std::string getName() const { return name; }
};

// TODO 1: Initialize static member
// int Player::playerCount = 0;

// ============================================
// TODO 2: Shared Configuration
// Create a GameSettings class with:
// - static int volume (0-100)
// - static std::string difficulty ("Easy", "Normal", "Hard")
// - static void setVolume(int v) with validation
// - static void setDifficulty(const std::string& d)
// - static void displaySettings()
// ============================================

class GameSettings {
public:
    // TODO 2: Add static members
    
    
    // TODO 2: Add static setVolume() with validation (0-100)
    
    
    // TODO 2: Add static setDifficulty()
    
    
    // TODO 2: Add static displaySettings()
    static void displaySettings() {
        std::cout << "GameSettings not implemented" << std::endl;
    }
};

// TODO 2: Initialize static members
// int GameSettings::volume = 50;
// std::string GameSettings::difficulty = "Normal";

// ============================================
// TODO 3: Utility Class
// Create a StringUtils class with static methods:
// - static std::string toUpper(const std::string& s)
// - static std::string toLower(const std::string& s)
// - static bool contains(const std::string& s, char c)
// - static int countChar(const std::string& s, char c)
// ============================================

class StringUtils {
public:
    // TODO 3: Implement toUpper()
    static std::string toUpper(const std::string& s) {
        std::string result = s;
        // TODO 3: Convert each character to uppercase
        return result;
    }
    
    // TODO 3: Implement toLower()
    static std::string toLower(const std::string& s) {
        std::string result = s;
        // TODO 3: Convert each character to lowercase
        return result;
    }
    
    // TODO 3: Implement contains()
    static bool contains(const std::string& s, char c) {
        // TODO 3: Return true if s contains c
        return false;
    }
    
    // TODO 3: Implement countChar()
    static int countChar(const std::string& s, char c) {
        // TODO 3: Count occurrences of c in s
        return 0;
    }
};

// ============================================
// TODO 4: ID Generator
// Create an Entity class where:
// - Each object gets a unique ID automatically
// - static int nextId tracks the next available ID
// - int id stores this object's ID
// - Constructor assigns nextId to id, then increments nextId
// ============================================

class Entity {
private:
    int id;
    std::string name;
    // TODO 4: Add static nextId
    
public:
    Entity(const std::string& n) : name(n) {
        // TODO 4: Assign unique ID
        id = 0;  // Change this
    }
    
    int getId() const { return id; }
    std::string getName() const { return name; }
    
    void display() const {
        std::cout << "Entity #" << id << ": " << name << std::endl;
    }
};

// TODO 4: Initialize static member
// int Entity::nextId = 1;

// ============================================
// TODO 5: Simple Factory
// Create an Enemy class with:
// - private constructor
// - static Enemy createGoblin() - creates weak enemy
// - static Enemy createDragon() - creates strong enemy
// - name, health, damage members
// ============================================

class Enemy {
private:
    std::string name;
    int health;
    int damage;
    
    // TODO 5: Make constructor private
public:
    Enemy(const std::string& n, int h, int d) 
        : name(n), health(h), damage(d) {}
    
public:
    // TODO 5: Add static factory method createGoblin()
    // Returns Enemy("Goblin", 30, 5)
    
    
    // TODO 5: Add static factory method createDragon()
    // Returns Enemy("Dragon", 200, 50)
    
    
    void display() const {
        std::cout << name << " (HP: " << health 
                  << ", DMG: " << damage << ")" << std::endl;
    }
};

int main() {
    std::cout << "=== Day 26: Static Members ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Object Counter
    std::cout << "--- Testing Player Counter ---" << std::endl;
    // Uncomment after completing TODO 1:
    // std::cout << "Players: " << Player::getPlayerCount() << std::endl;
    // {
    //     Player p1("Alice");
    //     Player p2("Bob");
    //     std::cout << "Players in game: " << Player::getPlayerCount() << std::endl;
    //     {
    //         Player p3("Charlie");
    //         std::cout << "Players in game: " << Player::getPlayerCount() << std::endl;
    //     }
    //     std::cout << "Players in game: " << Player::getPlayerCount() << std::endl;
    // }
    // std::cout << "Players: " << Player::getPlayerCount() << std::endl;
    std::cout << std::endl;

    // Test TODO 2: Game Settings
    std::cout << "--- Testing Game Settings ---" << std::endl;
    GameSettings::displaySettings();
    // Uncomment after completing TODO 2:
    // GameSettings::setVolume(75);
    // GameSettings::setDifficulty("Hard");
    // GameSettings::displaySettings();
    // GameSettings::setVolume(150);  // Should clamp to 100
    // GameSettings::displaySettings();
    std::cout << std::endl;

    // Test TODO 3: String Utilities
    std::cout << "--- Testing String Utils ---" << std::endl;
    std::string test = "Hello World";
    std::cout << "Original: " << test << std::endl;
    std::cout << "Upper: " << StringUtils::toUpper(test) << std::endl;
    std::cout << "Lower: " << StringUtils::toLower(test) << std::endl;
    std::cout << "Contains 'o': " << (StringUtils::contains(test, 'o') ? "Yes" : "No") << std::endl;
    std::cout << "Count 'l': " << StringUtils::countChar(test, 'l') << std::endl;
    std::cout << std::endl;

    // Test TODO 4: ID Generator
    std::cout << "--- Testing Entity IDs ---" << std::endl;
    Entity e1("Sword");
    Entity e2("Shield");
    Entity e3("Potion");
    e1.display();
    e2.display();
    e3.display();
    std::cout << std::endl;

    // Test TODO 5: Factory Methods
    std::cout << "--- Testing Enemy Factory ---" << std::endl;
    // Uncomment after completing TODO 5:
    // Enemy goblin = Enemy::createGoblin();
    // Enemy dragon = Enemy::createDragon();
    // goblin.display();
    // dragon.display();
    std::cout << std::endl;

    return 0;
}
