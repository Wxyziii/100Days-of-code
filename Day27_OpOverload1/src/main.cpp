/**
 * Day 27: Operator Overloading Basics (+, -, ==)
 * 
 * Learn to customize operators for your classes.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// Money class for Tasks 1-4
// Represents currency with dollars and cents
// ============================================

class Money {
private:
    int dollars;
    int cents;
    
    void normalize() {
        if (cents >= 100) {
            dollars += cents / 100;
            cents = cents % 100;
        }
        while (cents < 0 && dollars > 0) {
            dollars--;
            cents += 100;
        }
    }
    
public:
    Money(int d = 0, int c = 0) : dollars(d), cents(c) {
        normalize();
    }
    
    int getDollars() const { return dollars; }
    int getCents() const { return cents; }
    
    // ============================================
    // TODO 1: Overload + Operator
    // Add two Money objects together
    // Remember to normalize the result!
    // ============================================
    
    Money operator+(const Money& other) const {
        // TODO 1: Implement addition
        return Money();  // Change this
    }
    
    // ============================================
    // TODO 2: Overload - Operator
    // Subtract one Money object from another
    // ============================================
    
    Money operator-(const Money& other) const {
        // TODO 2: Implement subtraction
        return Money();  // Change this
    }
    
    // ============================================
    // TODO 3: Overload == and != Operators
    // Compare two Money objects for equality
    // ============================================
    
    bool operator==(const Money& other) const {
        // TODO 3: Implement equality comparison
        return false;  // Change this
    }
    
    bool operator!=(const Money& other) const {
        // TODO 3: Implement using == operator
        return false;  // Change this
    }
    
    // ============================================
    // TODO 4: Overload < and > Operators
    // Compare two Money objects
    // Hint: Convert to total cents for easy comparison
    // ============================================
    
    bool operator<(const Money& other) const {
        // TODO 4: Implement less-than comparison
        return false;  // Change this
    }
    
    bool operator>(const Money& other) const {
        // TODO 4: Implement greater-than comparison
        return false;  // Change this
    }
    
    void display() const {
        std::cout << "$" << dollars << "." 
                  << (cents < 10 ? "0" : "") << cents;
    }
};

// ============================================
// TODO 5: Create a Fraction Class
// Create a Fraction class with:
// - int numerator, denominator
// - Constructor with validation (denominator != 0)
// - operator+ to add fractions
// - operator- to subtract fractions
// - operator== to compare fractions
// - Optional: simplify() method using GCD
// ============================================

class Fraction {
private:
    int numerator;
    int denominator;
    
    // Helper function to find GCD (for simplification)
    static int gcd(int a, int b) {
        a = (a < 0) ? -a : a;
        b = (b < 0) ? -b : b;
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
    
    void simplify() {
        int g = gcd(numerator, denominator);
        numerator /= g;
        denominator /= g;
        // Keep denominator positive
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }
    
public:
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) {
        if (denominator == 0) {
            std::cout << "Error: Denominator cannot be 0!" << std::endl;
            denominator = 1;
        }
        simplify();
    }
    
    int getNumerator() const { return numerator; }
    int getDenominator() const { return denominator; }
    
    // TODO 5: Implement operator+
    // Formula: a/b + c/d = (a*d + c*b) / (b*d)
    Fraction operator+(const Fraction& other) const {
        // TODO 5: Implement fraction addition
        return Fraction();  // Change this
    }
    
    // TODO 5: Implement operator-
    // Formula: a/b - c/d = (a*d - c*b) / (b*d)
    Fraction operator-(const Fraction& other) const {
        // TODO 5: Implement fraction subtraction
        return Fraction();  // Change this
    }
    
    // TODO 5: Implement operator==
    // Two simplified fractions are equal if both parts match
    bool operator==(const Fraction& other) const {
        // TODO 5: Implement equality comparison
        return false;  // Change this
    }
    
    void display() const {
        if (denominator == 1) {
            std::cout << numerator;
        } else {
            std::cout << numerator << "/" << denominator;
        }
    }
};

int main() {
    std::cout << "=== Day 27: Operator Overloading Basics ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Addition
    std::cout << "--- Testing Money Addition ---" << std::endl;
    Money m1(10, 50);  // $10.50
    Money m2(5, 75);   // $5.75
    Money sum = m1 + m2;
    m1.display(); std::cout << " + "; m2.display();
    std::cout << " = "; sum.display(); std::cout << std::endl;
    // Expected: $16.25
    std::cout << std::endl;

    // Test TODO 2: Subtraction
    std::cout << "--- Testing Money Subtraction ---" << std::endl;
    Money diff = m1 - m2;
    m1.display(); std::cout << " - "; m2.display();
    std::cout << " = "; diff.display(); std::cout << std::endl;
    // Expected: $4.75
    std::cout << std::endl;

    // Test TODO 3: Equality
    std::cout << "--- Testing Money Equality ---" << std::endl;
    Money m3(10, 50);
    std::cout << "m1 == m3: " << (m1 == m3 ? "true" : "false") << std::endl;  // true
    std::cout << "m1 == m2: " << (m1 == m2 ? "true" : "false") << std::endl;  // false
    std::cout << "m1 != m2: " << (m1 != m2 ? "true" : "false") << std::endl;  // true
    std::cout << std::endl;

    // Test TODO 4: Comparison
    std::cout << "--- Testing Money Comparison ---" << std::endl;
    std::cout << "m1 > m2: " << (m1 > m2 ? "true" : "false") << std::endl;   // true
    std::cout << "m2 < m1: " << (m2 < m1 ? "true" : "false") << std::endl;   // true
    std::cout << "m1 < m2: " << (m1 < m2 ? "true" : "false") << std::endl;   // false
    std::cout << std::endl;

    // Test TODO 5: Fraction Class
    std::cout << "--- Testing Fraction Class ---" << std::endl;
    Fraction f1(1, 2);   // 1/2
    Fraction f2(1, 4);   // 1/4
    
    std::cout << "f1 = "; f1.display(); std::cout << std::endl;
    std::cout << "f2 = "; f2.display(); std::cout << std::endl;
    
    Fraction fsum = f1 + f2;
    f1.display(); std::cout << " + "; f2.display();
    std::cout << " = "; fsum.display(); std::cout << std::endl;
    // Expected: 3/4
    
    Fraction fdiff = f1 - f2;
    f1.display(); std::cout << " - "; f2.display();
    std::cout << " = "; fdiff.display(); std::cout << std::endl;
    // Expected: 1/4
    
    Fraction f3(2, 4);  // Same as 1/2 when simplified
    std::cout << "f1 == f3: " << (f1 == f3 ? "true" : "false") << std::endl;
    // Expected: true
    std::cout << std::endl;

    return 0;
}
