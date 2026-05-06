/**
 * Day 75: Class Templates
 * 
 * Learn to create generic classes that work with any type.
 * Class templates are the foundation of the STL containers.
 */

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <type_traits>
#include <sstream>

// ============================================================
// TASK 1: Basic Class Template - Box<T>
// ============================================================

// TODO: Complete the Box class template
template<typename T>
class Box {
private:
    T value;
    bool hasValue;

public:
    // Default constructor - empty box
    Box() : value{}, hasValue(false) {}
    
    // Constructor with value
    Box(const T& val) : value(val), hasValue(true) {}
    
    // TODO: Implement getValue() - throws if empty
    T getValue() const {
        if (!hasValue) {
            throw std::runtime_error("Box is empty!");
        }
        // TODO: Return the value
        return value;
    }
    
    // TODO: Implement setValue()
    void setValue(const T& val) {
        // TODO: Set value and mark as having value
    }
    
    // TODO: Implement isEmpty()
    bool isEmpty() const {
        // TODO: Return whether box is empty
        return false;  // Placeholder
    }
    
    // TODO: Implement clear()
    void clear() {
        // TODO: Reset to empty state
    }
    
    // TODO: Implement comparison operators
    bool operator==(const Box<T>& other) const {
        // TODO: Compare two boxes
        // Both empty = equal, both have same value = equal
        return false;  // Placeholder
    }
    
    bool operator!=(const Box<T>& other) const {
        return !(*this == other);
    }
};

void task1_box_template() {
    std::cout << "=== Task 1: Box<T> Class Template ===" << std::endl;
    
    // Test with int
    Box<int> intBox(42);
    std::cout << "intBox value: " << intBox.getValue() << std::endl;
    
    // Test with string
    Box<std::string> strBox("Hello, Templates!");
    std::cout << "strBox value: " << strBox.getValue() << std::endl;
    
    // Test empty box
    Box<double> emptyBox;
    std::cout << "emptyBox isEmpty: " << (emptyBox.isEmpty() ? "true" : "false") << std::endl;
    
    // Test setValue
    emptyBox.setValue(3.14159);
    std::cout << "After setValue: " << emptyBox.getValue() << std::endl;
    
    // Test comparison
    Box<int> box1(10);
    Box<int> box2(10);
    Box<int> box3(20);
    std::cout << "box1 == box2: " << (box1 == box2 ? "true" : "false") << std::endl;
    std::cout << "box1 == box3: " << (box1 == box3 ? "true" : "false") << std::endl;
}

// ============================================================
// TASK 2: Generic Data Structures
// ============================================================

// TODO: Implement Stack<T> class template
template<typename T>
class Stack {
private:
    std::vector<T> elements;

public:
    // TODO: Implement push() - add element to top
    void push(const T& elem) {
        // TODO: Implement
    }
    
    // TODO: Implement pop() - remove and return top element
    T pop() {
        // TODO: Implement (throw if empty)
        return T{};  // Placeholder
    }
    
    // TODO: Implement top() - return top element without removing
    T& top() {
        // TODO: Implement (throw if empty)
        static T dummy{};
        return dummy;  // Placeholder
    }
    
    const T& top() const {
        // TODO: Implement
        static T dummy{};
        return dummy;  // Placeholder
    }
    
    // TODO: Implement empty()
    bool empty() const {
        return true;  // Placeholder
    }
    
    // TODO: Implement size()
    size_t size() const {
        return 0;  // Placeholder
    }
};

// TODO: Implement Pair<K, V> class template
template<typename K, typename V>
class Pair {
private:
    K first;
    V second;

public:
    Pair() : first{}, second{} {}
    Pair(const K& k, const V& v) : first(k), second(v) {}
    
    // TODO: Implement getters
    K& getFirst() { return first; }
    const K& getFirst() const { return first; }
    
    V& getSecond() { return second; }
    const V& getSecond() const { return second; }
    
    // TODO: Implement setters
    void setFirst(const K& k) { first = k; }
    void setSecond(const V& v) { second = v; }
};

void task2_data_structures() {
    std::cout << "\n=== Task 2: Generic Data Structures ===" << std::endl;
    
    // Test Stack
    std::cout << "Stack<int> test:" << std::endl;
    Stack<int> intStack;
    
    intStack.push(10);
    intStack.push(20);
    intStack.push(30);
    
    std::cout << "Size: " << intStack.size() << std::endl;
    std::cout << "Top: " << intStack.top() << std::endl;
    
    std::cout << "Popping: ";
    while (!intStack.empty()) {
        std::cout << intStack.pop() << " ";
    }
    std::cout << std::endl;
    
    // Test Stack with strings
    std::cout << "\nStack<string> test:" << std::endl;
    Stack<std::string> strStack;
    strStack.push("First");
    strStack.push("Second");
    strStack.push("Third");
    
    while (!strStack.empty()) {
        std::cout << strStack.pop() << " ";
    }
    std::cout << std::endl;
    
    // Test Pair
    std::cout << "\nPair<string, int> test:" << std::endl;
    Pair<std::string, int> score("Alice", 100);
    std::cout << score.getFirst() << ": " << score.getSecond() << std::endl;
    
    Pair<int, double> indexed(1, 3.14159);
    std::cout << "Index " << indexed.getFirst() << " -> " << indexed.getSecond() << std::endl;
}

// ============================================================
// TASK 3: Template Specialization
// ============================================================

// Primary template for Serializer
template<typename T>
class Serializer {
public:
    static std::string serialize(const T& value) {
        // Default: use stream operator
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }
    
    static T deserialize(const std::string& str) {
        std::istringstream iss(str);
        T value;
        iss >> value;
        return value;
    }
};

// TODO: Create full specialization for bool
// serialize(true) -> "true", serialize(false) -> "false"
// deserialize("true") -> true, deserialize("false") -> false
template<>
class Serializer<bool> {
public:
    static std::string serialize(const bool& value) {
        // TODO: Return "true" or "false"
        return value ? "1" : "0";  // Placeholder
    }
    
    static bool deserialize(const std::string& str) {
        // TODO: Parse "true"/"false" (case insensitive)
        return str == "1";  // Placeholder
    }
};

// TODO: Create full specialization for std::string
// Should handle strings with spaces (add quotes in serialize)
template<>
class Serializer<std::string> {
public:
    static std::string serialize(const std::string& value) {
        // TODO: Return quoted string: "hello world" -> "\"hello world\""
        return value;  // Placeholder
    }
    
    static std::string deserialize(const std::string& str) {
        // TODO: Remove quotes if present
        return str;  // Placeholder
    }
};

// Primary template for TypeName
template<typename T>
struct TypeName {
    static constexpr const char* value = "unknown";
};

// TODO: Create specializations for common types
template<> struct TypeName<int> { static constexpr const char* value = "int"; };
template<> struct TypeName<double> { static constexpr const char* value = "double"; };
template<> struct TypeName<float> { static constexpr const char* value = "float"; };
template<> struct TypeName<bool> { static constexpr const char* value = "bool"; };
template<> struct TypeName<char> { static constexpr const char* value = "char"; };
template<> struct TypeName<std::string> { static constexpr const char* value = "std::string"; };

void task3_specialization() {
    std::cout << "\n=== Task 3: Template Specialization ===" << std::endl;
    
    // Test Serializer
    std::cout << "Serializer tests:" << std::endl;
    
    // int
    std::cout << "int 42: \"" << Serializer<int>::serialize(42) << "\"" << std::endl;
    std::cout << "parse \"42\": " << Serializer<int>::deserialize("42") << std::endl;
    
    // double
    std::cout << "double 3.14: \"" << Serializer<double>::serialize(3.14) << "\"" << std::endl;
    
    // bool (specialized)
    std::cout << "bool true: \"" << Serializer<bool>::serialize(true) << "\"" << std::endl;
    std::cout << "bool false: \"" << Serializer<bool>::serialize(false) << "\"" << std::endl;
    
    // string (specialized)
    std::cout << "string: \"" << Serializer<std::string>::serialize("Hello World") << "\"" << std::endl;
    
    // Test TypeName
    std::cout << "\nTypeName tests:" << std::endl;
    std::cout << "TypeName<int>: " << TypeName<int>::value << std::endl;
    std::cout << "TypeName<double>: " << TypeName<double>::value << std::endl;
    std::cout << "TypeName<bool>: " << TypeName<bool>::value << std::endl;
    std::cout << "TypeName<std::string>: " << TypeName<std::string>::value << std::endl;
}

// ============================================================
// TASK 4: Advanced Templates - Optional<T> and Result<T, E>
// ============================================================

// TODO: Implement Optional<T> - a value that may or may not exist
template<typename T>
class Optional {
private:
    T value;
    bool engaged;

public:
    // Default constructor - no value
    Optional() : value{}, engaged(false) {}
    
    // Constructor with value
    Optional(const T& val) : value(val), engaged(true) {}
    
    // TODO: Implement hasValue()
    bool hasValue() const {
        return engaged;
    }
    
    // TODO: Implement getValue() - throws if no value
    T& getValue() {
        if (!engaged) throw std::runtime_error("No value present");
        return value;
    }
    
    const T& getValue() const {
        if (!engaged) throw std::runtime_error("No value present");
        return value;
    }
    
    // TODO: Implement valueOr() - returns value or default
    T valueOr(const T& defaultValue) const {
        // TODO: Return value if engaged, otherwise defaultValue
        return defaultValue;  // Placeholder
    }
    
    // TODO: Implement operator bool for easy checking
    explicit operator bool() const {
        return engaged;
    }
    
    // TODO: Implement reset()
    void reset() {
        engaged = false;
    }
};

// TODO: Implement Result<T, E> - holds either a value or an error
template<typename T, typename E>
class Result {
private:
    T value;
    E error;
    bool isSuccess;

public:
    // Factory methods
    static Result success(const T& val) {
        Result r;
        r.value = val;
        r.isSuccess = true;
        return r;
    }
    
    static Result failure(const E& err) {
        Result r;
        r.error = err;
        r.isSuccess = false;
        return r;
    }
    
    // TODO: Implement isOk()
    bool isOk() const {
        return isSuccess;
    }
    
    // TODO: Implement isError()
    bool isError() const {
        return !isSuccess;
    }
    
    // TODO: Implement getValue() - throws if error
    T& getValue() {
        if (!isSuccess) throw std::runtime_error("Result contains error");
        return value;
    }
    
    // TODO: Implement getError() - throws if success
    E& getError() {
        if (isSuccess) throw std::runtime_error("Result contains value");
        return error;
    }

private:
    Result() : value{}, error{}, isSuccess(false) {}
};

// Example function using Result
Result<int, std::string> safeDivide(int a, int b) {
    if (b == 0) {
        return Result<int, std::string>::failure("Division by zero");
    }
    return Result<int, std::string>::success(a / b);
}

void task4_advanced_templates() {
    std::cout << "\n=== Task 4: Advanced Templates ===" << std::endl;
    
    // Test Optional
    std::cout << "Optional<int> tests:" << std::endl;
    
    Optional<int> opt1;
    Optional<int> opt2(42);
    
    std::cout << "opt1 hasValue: " << (opt1.hasValue() ? "true" : "false") << std::endl;
    std::cout << "opt2 hasValue: " << (opt2.hasValue() ? "true" : "false") << std::endl;
    std::cout << "opt2 value: " << opt2.getValue() << std::endl;
    std::cout << "opt1 valueOr(100): " << opt1.valueOr(100) << std::endl;
    
    // Test using bool conversion
    if (opt2) {
        std::cout << "opt2 is truthy!" << std::endl;
    }
    
    // Test Result
    std::cout << "\nResult<int, string> tests:" << std::endl;
    
    auto result1 = safeDivide(10, 2);
    auto result2 = safeDivide(10, 0);
    
    if (result1.isOk()) {
        std::cout << "10 / 2 = " << result1.getValue() << std::endl;
    }
    
    if (result2.isError()) {
        std::cout << "10 / 0 error: " << result2.getError() << std::endl;
    }
}

// ============================================================
// BONUS: Partial Specialization
// ============================================================

// Primary template
template<typename T>
class PointerTraits {
public:
    static bool isPointer() { return false; }
    using ValueType = T;
};

// TODO: Partial specialization for pointer types
template<typename T>
class PointerTraits<T*> {
public:
    static bool isPointer() { return true; }
    using ValueType = T;
    
    static T& dereference(T* ptr) {
        return *ptr;
    }
};

void bonus_partial_specialization() {
    std::cout << "\n=== Bonus: Partial Specialization ===" << std::endl;
    
    std::cout << "PointerTraits<int>::isPointer(): " 
              << (PointerTraits<int>::isPointer() ? "true" : "false") << std::endl;
    std::cout << "PointerTraits<int*>::isPointer(): " 
              << (PointerTraits<int*>::isPointer() ? "true" : "false") << std::endl;
    
    int x = 42;
    int* p = &x;
    std::cout << "Dereference p: " << PointerTraits<int*>::dereference(p) << std::endl;
}

// ============================================================
// DEMONSTRATION: Template with Static Members
// ============================================================

template<typename T>
class InstanceCounter {
private:
    static int count;
    
public:
    InstanceCounter() { ++count; }
    ~InstanceCounter() { --count; }
    InstanceCounter(const InstanceCounter&) { ++count; }
    
    static int getCount() { return count; }
};

// Must define static member outside class for each type
template<typename T>
int InstanceCounter<T>::count = 0;

void demo_static_members() {
    std::cout << "\n=== Demo: Template Static Members ===" << std::endl;
    
    {
        InstanceCounter<int> a, b, c;
        InstanceCounter<double> x, y;
        
        std::cout << "int instances: " << InstanceCounter<int>::getCount() << std::endl;
        std::cout << "double instances: " << InstanceCounter<double>::getCount() << std::endl;
    }
    
    std::cout << "After scope:" << std::endl;
    std::cout << "int instances: " << InstanceCounter<int>::getCount() << std::endl;
    std::cout << "double instances: " << InstanceCounter<double>::getCount() << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════╗" << std::endl;
    std::cout << "║  Day 75: Class Templates                   ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════╝" << std::endl;
    
    task1_box_template();
    task2_data_structures();
    task3_specialization();
    task4_advanced_templates();
    
    bonus_partial_specialization();
    demo_static_members();
    
    return 0;
}
