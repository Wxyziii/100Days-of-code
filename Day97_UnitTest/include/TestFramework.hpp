#ifndef TEST_FRAMEWORK_HPP
#define TEST_FRAMEWORK_HPP

#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <exception>
#include <memory>
#include <map>

// ============================================
// Test Result
// ============================================

struct TestResult {
    bool passed = true;
    std::string message;
    std::string file;
    int line = 0;
    
    TestResult() = default;
    TestResult(bool p, const std::string& msg = "", 
               const std::string& f = "", int l = 0)
        : passed(p), message(msg), file(f), line(l) {}
};

// ============================================
// Assertion Exception
// ============================================

class AssertionFailure : public std::exception {
private:
    std::string message;
    std::string file;
    int line;
    
public:
    AssertionFailure(const std::string& msg, const std::string& f, int l)
        : message(msg), file(f), line(l) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
    
    const std::string& getFile() const { return file; }
    int getLine() const { return line; }
};

// ============================================
// Assertion Macros
// ============================================

#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            throw AssertionFailure( \
                "ASSERT_TRUE failed: " #condition, \
                __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            throw AssertionFailure( \
                "ASSERT_FALSE failed: " #condition, \
                __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_EQ(expected, actual) \
    do { \
        auto _exp = (expected); \
        auto _act = (actual); \
        if (_exp != _act) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_EQ failed: " << #expected << " == " << #actual \
                 << "\n  Expected: " << _exp << "\n  Actual: " << _act; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_NE(expected, actual) \
    do { \
        if ((expected) == (actual)) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_NE failed: " << #expected << " != " << #actual; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_LT(a, b) \
    do { \
        if (!((a) < (b))) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_LT failed: " << #a << " < " << #b \
                 << " (" << (a) << " < " << (b) << ")"; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_GT(a, b) \
    do { \
        if (!((a) > (b))) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_GT failed: " << #a << " > " << #b \
                 << " (" << (a) << " > " << (b) << ")"; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_LE(a, b) \
    do { \
        if (!((a) <= (b))) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_LE failed: " << #a << " <= " << #b; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_GE(a, b) \
    do { \
        if (!((a) >= (b))) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_GE failed: " << #a << " >= " << #b; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_NEAR(expected, actual, tolerance) \
    do { \
        double _diff = std::abs((expected) - (actual)); \
        if (_diff > (tolerance)) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_NEAR failed: |" << #expected << " - " << #actual \
                 << "| <= " << #tolerance << "\n  Difference: " << _diff; \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_THROWS(expr, exception_type) \
    do { \
        bool _caught = false; \
        try { \
            expr; \
        } catch (const exception_type&) { \
            _caught = true; \
        } catch (...) { \
            throw AssertionFailure( \
                "ASSERT_THROWS: Wrong exception type thrown", \
                __FILE__, __LINE__); \
        } \
        if (!_caught) { \
            throw AssertionFailure( \
                "ASSERT_THROWS: No exception thrown for " #expr, \
                __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_NO_THROW(expr) \
    do { \
        try { \
            expr; \
        } catch (const std::exception& e) { \
            std::ostringstream _oss; \
            _oss << "ASSERT_NO_THROW failed: " << e.what(); \
            throw AssertionFailure(_oss.str(), __FILE__, __LINE__); \
        } catch (...) { \
            throw AssertionFailure( \
                "ASSERT_NO_THROW: Unknown exception thrown", \
                __FILE__, __LINE__); \
        } \
    } while (false)

#define ASSERT_STR_EQ(expected, actual) \
    ASSERT_EQ(std::string(expected), std::string(actual))

#define FAIL(message) \
    throw AssertionFailure(message, __FILE__, __LINE__)

// ============================================
// Test Case
// ============================================

class TestCase {
public:
    std::string name;
    std::string suite;
    std::function<void()> testFunc;
    std::function<void()> setUp;
    std::function<void()> tearDown;
    
    TestCase(const std::string& n, const std::string& s, 
             std::function<void()> f)
        : name(n), suite(s), testFunc(f) {}
    
    TestResult run() {
        try {
            if (setUp) setUp();
            testFunc();
            if (tearDown) tearDown();
            return TestResult(true);
        } catch (const AssertionFailure& e) {
            return TestResult(false, e.what(), e.getFile(), e.getLine());
        } catch (const std::exception& e) {
            return TestResult(false, std::string("Unexpected exception: ") + e.what());
        } catch (...) {
            return TestResult(false, "Unknown exception thrown");
        }
    }
};

// ============================================
// Test Registry (Singleton)
// ============================================

class TestRegistry {
private:
    std::vector<TestCase> tests;
    
    TestRegistry() = default;
    
public:
    static TestRegistry& instance() {
        static TestRegistry registry;
        return registry;
    }
    
    void addTest(const TestCase& test) {
        tests.push_back(test);
    }
    
    const std::vector<TestCase>& getTests() const {
        return tests;
    }
    
    void clear() {
        tests.clear();
    }
};

// ============================================
// Test Registration Macro
// ============================================

#define TEST(suite, name) \
    void suite##_##name##_TestBody(); \
    namespace { \
        struct suite##_##name##_Registrar { \
            suite##_##name##_Registrar() { \
                TestRegistry::instance().addTest( \
                    TestCase(#name, #suite, suite##_##name##_TestBody)); \
            } \
        } suite##_##name##_registrar; \
    } \
    void suite##_##name##_TestBody()

// ============================================
// Test Fixture Base Class
// ============================================

class TestFixture {
public:
    virtual ~TestFixture() = default;
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// ============================================
// Test Runner
// ============================================

class TestRunner {
private:
    int passed = 0;
    int failed = 0;
    int skipped = 0;
    std::string filter;
    bool verbose = true;
    
    void printHeader() {
        std::cout << "\n=======================================\n";
        std::cout << "Running Unit Tests\n";
        std::cout << "=======================================\n\n";
    }
    
    void printFooter() {
        std::cout << "\n=======================================\n";
        std::cout << "Results: " << passed << " passed, " 
                  << failed << " failed";
        if (skipped > 0) {
            std::cout << ", " << skipped << " skipped";
        }
        std::cout << ", " << (passed + failed + skipped) << " total\n";
        std::cout << "=======================================\n";
    }
    
    bool matchesFilter(const std::string& suite, const std::string& name) {
        if (filter.empty()) return true;
        std::string fullName = suite + "." + name;
        return fullName.find(filter) != std::string::npos;
    }
    
public:
    void setFilter(const std::string& f) { filter = f; }
    void setVerbose(bool v) { verbose = v; }
    
    int run() {
        // TODO: Run all registered tests
        printHeader();
        
        const auto& tests = TestRegistry::instance().getTests();
        std::string currentSuite;
        
        for (const auto& test : tests) {
            // Check filter
            if (!matchesFilter(test.suite, test.name)) {
                ++skipped;
                continue;
            }
            
            // Print suite header if changed
            if (test.suite != currentSuite) {
                currentSuite = test.suite;
                std::cout << "[SUITE] " << currentSuite << "\n";
            }
            
            // Run test
            TestResult result = const_cast<TestCase&>(test).run();
            
            if (result.passed) {
                ++passed;
                if (verbose) {
                    std::cout << "  [PASS] " << test.name << "\n";
                }
            } else {
                ++failed;
                std::cout << "  [FAIL] " << test.name << "\n";
                std::cout << "         " << result.message << "\n";
                if (!result.file.empty()) {
                    std::cout << "         at " << result.file 
                              << ":" << result.line << "\n";
                }
            }
        }
        
        printFooter();
        return failed > 0 ? 1 : 0;
    }
    
    int getPassed() const { return passed; }
    int getFailed() const { return failed; }
};

// Convenience function to run all tests
inline int RUN_ALL_TESTS() {
    TestRunner runner;
    return runner.run();
}

#endif // TEST_FRAMEWORK_HPP
