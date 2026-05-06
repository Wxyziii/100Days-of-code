/**
 * Day 97: Unit Testing with Assertions
 * 
 * This program implements a simple unit testing framework with:
 * - Assertion macros (ASSERT_TRUE, ASSERT_EQ, etc.)
 * - Test registration (TEST macro)
 * - Test runner with pass/fail reporting
 * - Basic fixture support
 */

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include "TestFramework.hpp"

// ============================================
// Example: Code to be Tested
// ============================================

namespace Calculator {
    int add(int a, int b) { return a + b; }
    int subtract(int a, int b) { return a - b; }
    int multiply(int a, int b) { return a * b; }
    
    double divide(double a, double b) {
        if (b == 0) throw std::invalid_argument("Division by zero");
        return a / b;
    }
    
    int factorial(int n) {
        if (n < 0) throw std::invalid_argument("Negative input");
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }
}

namespace StringUtils {
    std::string toUpper(const std::string& s) {
        std::string result = s;
        for (char& c : result) {
            c = static_cast<char>(std::toupper(c));
        }
        return result;
    }
    
    std::string trim(const std::string& s) {
        auto start = s.find_first_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        auto end = s.find_last_not_of(" \t\n\r");
        return s.substr(start, end - start + 1);
    }
    
    bool startsWith(const std::string& s, const std::string& prefix) {
        return s.length() >= prefix.length() &&
               s.compare(0, prefix.length(), prefix) == 0;
    }
}

// ============================================
// Unit Tests: Calculator
// ============================================

TEST(Calculator, AddPositiveNumbers) {
    // Arrange
    int a = 5, b = 3;
    
    // Act
    int result = Calculator::add(a, b);
    
    // Assert
    ASSERT_EQ(8, result);
}

TEST(Calculator, AddNegativeNumbers) {
    ASSERT_EQ(-8, Calculator::add(-5, -3));
    ASSERT_EQ(2, Calculator::add(5, -3));
}

TEST(Calculator, AddZero) {
    ASSERT_EQ(5, Calculator::add(5, 0));
    ASSERT_EQ(5, Calculator::add(0, 5));
    ASSERT_EQ(0, Calculator::add(0, 0));
}

TEST(Calculator, Subtract) {
    ASSERT_EQ(2, Calculator::subtract(5, 3));
    ASSERT_EQ(-2, Calculator::subtract(3, 5));
    ASSERT_EQ(0, Calculator::subtract(5, 5));
}

TEST(Calculator, Multiply) {
    ASSERT_EQ(15, Calculator::multiply(5, 3));
    ASSERT_EQ(-15, Calculator::multiply(-5, 3));
    ASSERT_EQ(15, Calculator::multiply(-5, -3));
    ASSERT_EQ(0, Calculator::multiply(5, 0));
}

TEST(Calculator, DivideNormal) {
    ASSERT_NEAR(2.5, Calculator::divide(5, 2), 0.0001);
    ASSERT_NEAR(-2.5, Calculator::divide(-5, 2), 0.0001);
}

TEST(Calculator, DivideByZero) {
    ASSERT_THROWS(Calculator::divide(5, 0), std::invalid_argument);
}

TEST(Calculator, Factorial) {
    ASSERT_EQ(1, Calculator::factorial(0));
    ASSERT_EQ(1, Calculator::factorial(1));
    ASSERT_EQ(120, Calculator::factorial(5));
    ASSERT_EQ(3628800, Calculator::factorial(10));
}

TEST(Calculator, FactorialNegative) {
    ASSERT_THROWS(Calculator::factorial(-1), std::invalid_argument);
}

// ============================================
// Unit Tests: StringUtils
// ============================================

TEST(StringUtils, ToUpper) {
    ASSERT_STR_EQ("HELLO", StringUtils::toUpper("hello"));
    ASSERT_STR_EQ("HELLO WORLD", StringUtils::toUpper("Hello World"));
    ASSERT_STR_EQ("123ABC", StringUtils::toUpper("123abc"));
}

TEST(StringUtils, ToUpperEmpty) {
    ASSERT_STR_EQ("", StringUtils::toUpper(""));
}

TEST(StringUtils, TrimSpaces) {
    ASSERT_STR_EQ("hello", StringUtils::trim("  hello  "));
    ASSERT_STR_EQ("hello world", StringUtils::trim("  hello world  "));
}

TEST(StringUtils, TrimEmpty) {
    ASSERT_STR_EQ("", StringUtils::trim(""));
    ASSERT_STR_EQ("", StringUtils::trim("   "));
}

TEST(StringUtils, StartsWith) {
    ASSERT_TRUE(StringUtils::startsWith("hello world", "hello"));
    ASSERT_TRUE(StringUtils::startsWith("hello", "hello"));
    ASSERT_FALSE(StringUtils::startsWith("hello", "world"));
    ASSERT_TRUE(StringUtils::startsWith("hello", ""));
}

// ============================================
// Demo: Assertion Types
// ============================================
void demoAssertionTypes() {
    std::cout << "\n=== Assertion Types Demo ===\n\n";
    
    std::cout << "Available assertions:\n";
    std::cout << "  ASSERT_TRUE(condition)       - Check condition is true\n";
    std::cout << "  ASSERT_FALSE(condition)      - Check condition is false\n";
    std::cout << "  ASSERT_EQ(expected, actual)  - Check equality\n";
    std::cout << "  ASSERT_NE(a, b)              - Check inequality\n";
    std::cout << "  ASSERT_LT(a, b)              - Check a < b\n";
    std::cout << "  ASSERT_GT(a, b)              - Check a > b\n";
    std::cout << "  ASSERT_LE(a, b)              - Check a <= b\n";
    std::cout << "  ASSERT_GE(a, b)              - Check a >= b\n";
    std::cout << "  ASSERT_NEAR(a, b, tol)       - Check |a - b| <= tolerance\n";
    std::cout << "  ASSERT_THROWS(expr, type)    - Check exception thrown\n";
    std::cout << "  ASSERT_NO_THROW(expr)        - Check no exception\n";
    std::cout << "  ASSERT_STR_EQ(a, b)          - String equality\n";
    std::cout << "  FAIL(message)                - Unconditional failure\n";
}

// ============================================
// Demo: Test Structure
// ============================================
void demoTestStructure() {
    std::cout << "\n=== Test Structure Demo ===\n\n";
    
    std::cout << "Test pattern: Arrange-Act-Assert (AAA)\n\n";
    
    std::cout << R"(
TEST(Calculator, AddPositiveNumbers) {
    // Arrange - Set up test data
    int a = 5, b = 3;
    
    // Act - Perform the operation
    int result = Calculator::add(a, b);
    
    // Assert - Verify the result
    ASSERT_EQ(8, result);
}
)";
    
    std::cout << "\nTest naming conventions:\n";
    std::cout << "  TEST(Suite, TestName)\n";
    std::cout << "  - Suite: Group related tests (Calculator, StringUtils)\n";
    std::cout << "  - TestName: Describe what's being tested\n";
}

// ============================================
// Demo: Fixture Example
// ============================================
class VectorFixture : public TestFixture {
protected:
    std::vector<int> vec;
    
public:
    void SetUp() override {
        vec = {1, 2, 3, 4, 5};
    }
    
    void TearDown() override {
        vec.clear();
    }
};

void demoFixtures() {
    std::cout << "\n=== Test Fixtures Demo ===\n\n";
    
    std::cout << "Fixtures provide shared setup/teardown:\n\n";
    
    std::cout << R"(
class DatabaseFixture : public TestFixture {
protected:
    Database* db;
    
public:
    void SetUp() override {
        db = new Database(":memory:");
        db->execute("CREATE TABLE users (id INT, name TEXT)");
    }
    
    void TearDown() override {
        delete db;
    }
};

// Tests using fixture share the same setup
TEST_F(DatabaseFixture, InsertUser) {
    db->execute("INSERT INTO users VALUES (1, 'Alice')");
    ASSERT_EQ(1, db->rowCount("users"));
}
)";
    
    std::cout << "\n(TEST_F macro for fixtures is a TODO)\n";
}

// ============================================
// Demo: Manual Test
// ============================================
void demoManualTests() {
    std::cout << "\n=== Manual Test Demo ===\n\n";
    
    std::cout << "Running inline assertions:\n\n";
    
    try {
        // Test 1
        std::cout << "  Testing 2 + 2 == 4... ";
        ASSERT_EQ(4, 2 + 2);
        std::cout << "PASS\n";
        
        // Test 2
        std::cout << "  Testing string equality... ";
        ASSERT_STR_EQ("hello", std::string("hello"));
        std::cout << "PASS\n";
        
        // Test 3
        std::cout << "  Testing floating point near... ";
        ASSERT_NEAR(3.14159, 3.14160, 0.0001);
        std::cout << "PASS\n";
        
        // Test 4
        std::cout << "  Testing exception... ";
        ASSERT_THROWS(throw std::runtime_error("test"), std::runtime_error);
        std::cout << "PASS\n";
        
    } catch (const AssertionFailure& e) {
        std::cout << "FAIL\n";
        std::cout << "    " << e.what() << "\n";
    }
}

// ============================================
// Intentional Failure Test
// ============================================
TEST(FailureDemo, IntentionalFailure) {
    // This test demonstrates failure reporting
    // Uncomment to see failure output:
    // ASSERT_EQ(5, 2 + 2);
    
    // For now, pass
    ASSERT_TRUE(true);
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 97: Unit Testing Framework\n";
    std::cout << "========================================\n";
    
    // Show demos first
    demoAssertionTypes();
    demoTestStructure();
    demoFixtures();
    demoManualTests();
    
    // Run all registered tests
    int result = RUN_ALL_TESTS();
    
    std::cout << "\n========================================\n";
    std::cout << "   Testing Best Practices:\n";
    std::cout << "   - Test one thing per test\n";
    std::cout << "   - Use descriptive names\n";
    std::cout << "   - Follow AAA pattern\n";
    std::cout << "   - Test edge cases\n";
    std::cout << "   - Keep tests independent\n";
    std::cout << "========================================\n";
    
    return result;
}
