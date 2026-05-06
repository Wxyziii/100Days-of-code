#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <algorithm>
#include <iostream>
#include <memory>
#include <initializer_list>
#include <stdexcept>

/**
 * @brief Dynamic array demonstrating Rule of Five
 * 
 * A simple resizable array that owns heap-allocated memory.
 * This class demonstrates proper implementation of:
 * - Destructor
 * - Copy constructor
 * - Copy assignment operator
 * - Move constructor
 * - Move assignment operator
 */
class DynamicArray {
public:
    /**
     * Default constructor - creates empty array
     */
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {
        std::cout << "  [Default constructor]\n";
    }

    /**
     * Constructor with initial capacity
     */
    explicit DynamicArray(size_t capacity) 
        : data_(new int[capacity]), size_(0), capacity_(capacity) {
        std::cout << "  [Capacity constructor: " << capacity << "]\n";
    }

    /**
     * Initializer list constructor
     */
    DynamicArray(std::initializer_list<int> init) 
        : data_(new int[init.size()]), size_(init.size()), capacity_(init.size()) {
        std::cout << "  [Initializer list constructor: " << size_ << " elements]\n";
        std::copy(init.begin(), init.end(), data_);
    }

    /**
     * TODO: Implement destructor (Rule 1/5)
     * 
     * Free the allocated memory
     */
    ~DynamicArray() {
        std::cout << "  [Destructor: freeing " << capacity_ << " capacity]\n";
        // TODO: Delete the data array
        // delete[] data_;
    }

    /**
     * TODO: Implement copy constructor (Rule 2/5)
     * 
     * Create a DEEP copy of the other array:
     * 1. Allocate new memory of same capacity
     * 2. Copy all elements
     * 3. Copy size and capacity
     */
    DynamicArray(const DynamicArray& other) 
        : data_(nullptr), size_(0), capacity_(0) {
        std::cout << "  [Copy constructor]\n";
        // TODO: Implement deep copy
        // 1. Allocate new array: data_ = new int[other.capacity_];
        // 2. Copy elements: std::copy(other.data_, other.data_ + other.size_, data_);
        // 3. Set size_ and capacity_
    }

    /**
     * TODO: Implement copy assignment operator (Rule 3/5)
     * 
     * Option 1: Traditional approach with self-assignment check
     * Option 2: Copy-and-swap idiom (preferred)
     * 
     * Using copy-and-swap:
     * 1. Take parameter by VALUE (triggers copy constructor)
     * 2. Swap contents with the copy
     * 3. Return *this (copy is destroyed, freeing old data)
     */
    DynamicArray& operator=(DynamicArray other) {  // Pass by value for copy-and-swap
        std::cout << "  [Copy assignment (copy-and-swap)]\n";
        // TODO: Implement using swap
        // swap(*this, other);
        return *this;
    }

    /**
     * TODO: Implement move constructor (Rule 4/5)
     * 
     * Transfer ownership from other:
     * 1. Take other's data pointer
     * 2. Take other's size and capacity
     * 3. Set other to valid empty state (nullptr, 0, 0)
     * 
     * IMPORTANT: Mark as noexcept!
     */
    DynamicArray(DynamicArray&& other) noexcept 
        : data_(nullptr), size_(0), capacity_(0) {
        std::cout << "  [Move constructor]\n";
        // TODO: Steal other's resources
        // data_ = other.data_;
        // size_ = other.size_;
        // capacity_ = other.capacity_;
        // other.data_ = nullptr;
        // other.size_ = 0;
        // other.capacity_ = 0;
    }

    /**
     * TODO: Implement move assignment operator (Rule 5/5)
     * 
     * Using copy-and-swap, this is already handled by the
     * copy assignment operator (which takes by value).
     * 
     * Alternative: Explicit move assignment
     * 1. Check for self-assignment
     * 2. Free current resources
     * 3. Steal other's resources
     * 4. Leave other in valid state
     */
    // Note: With copy-and-swap idiom, move assignment is handled
    // by the copy assignment operator. If you want explicit move
    // assignment, uncomment and implement:
    /*
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        std::cout << "  [Move assignment]\n";
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }
    */

    /**
     * TODO: Implement swap function
     * 
     * Non-throwing swap of two DynamicArrays
     * Should swap all member variables
     */
    friend void swap(DynamicArray& a, DynamicArray& b) noexcept {
        using std::swap;
        // TODO: Swap all members
        // swap(a.data_, b.data_);
        // swap(a.size_, b.size_);
        // swap(a.capacity_, b.capacity_);
    }

    // ----- Array operations -----
    
    void push_back(int value) {
        if (size_ >= capacity_) {
            size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            int* new_data = new int[new_capacity];
            std::copy(data_, data_ + size_, new_data);
            delete[] data_;
            data_ = new_data;
            capacity_ = new_capacity;
        }
        data_[size_++] = value;
    }

    int& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of bounds");
        return data_[index];
    }

    const int& operator[](size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of bounds");
        return data_[index];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    // For printing
    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) {
        os << "[";
        for (size_t i = 0; i < arr.size_; ++i) {
            if (i > 0) os << ", ";
            os << arr.data_[i];
        }
        os << "]";
        return os;
    }

private:
    int* data_;
    size_t size_;
    size_t capacity_;
};


/**
 * @brief Rule of Zero example using smart pointers
 * 
 * By using std::unique_ptr, we don't need to define any
 * special member functions - the compiler generates correct ones.
 */
class SmartDynamicArray {
public:
    SmartDynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

    explicit SmartDynamicArray(size_t capacity) 
        : data_(std::make_unique<int[]>(capacity)), size_(0), capacity_(capacity) {}

    SmartDynamicArray(std::initializer_list<int> init) 
        : data_(std::make_unique<int[]>(init.size())), size_(init.size()), capacity_(init.size()) {
        std::copy(init.begin(), init.end(), data_.get());
    }

    // Rule of Zero: No destructor, copy, move operations needed!
    // unique_ptr makes this class move-only by default.
    
    // If we want copyability, we need to implement copy operations:
    SmartDynamicArray(const SmartDynamicArray& other) 
        : data_(std::make_unique<int[]>(other.capacity_))
        , size_(other.size_)
        , capacity_(other.capacity_) {
        std::copy(other.data_.get(), other.data_.get() + other.size_, data_.get());
    }

    SmartDynamicArray& operator=(const SmartDynamicArray& other) {
        if (this != &other) {
            data_ = std::make_unique<int[]>(other.capacity_);
            size_ = other.size_;
            capacity_ = other.capacity_;
            std::copy(other.data_.get(), other.data_.get() + other.size_, data_.get());
        }
        return *this;
    }

    // Move operations are auto-generated correctly!
    SmartDynamicArray(SmartDynamicArray&&) = default;
    SmartDynamicArray& operator=(SmartDynamicArray&&) = default;

    void push_back(int value) {
        if (size_ >= capacity_) {
            size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
            auto new_data = std::make_unique<int[]>(new_capacity);
            std::copy(data_.get(), data_.get() + size_, new_data.get());
            data_ = std::move(new_data);
            capacity_ = new_capacity;
        }
        data_[size_++] = value;
    }

    size_t size() const { return size_; }

private:
    std::unique_ptr<int[]> data_;
    size_t size_;
    size_t capacity_;
};


/**
 * @brief Move-only class example (like unique_ptr)
 */
class MoveOnly {
public:
    explicit MoveOnly(int value) : value_(new int(value)) {
        std::cout << "  MoveOnly constructed with " << *value_ << "\n";
    }

    ~MoveOnly() {
        if (value_) {
            std::cout << "  MoveOnly destroyed with " << *value_ << "\n";
            delete value_;
        }
    }

    // Disable copy
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;

    // Enable move
    MoveOnly(MoveOnly&& other) noexcept : value_(other.value_) {
        other.value_ = nullptr;
        std::cout << "  MoveOnly moved\n";
    }

    MoveOnly& operator=(MoveOnly&& other) noexcept {
        if (this != &other) {
            delete value_;
            value_ = other.value_;
            other.value_ = nullptr;
        }
        return *this;
    }

    int get() const { return value_ ? *value_ : 0; }

private:
    int* value_;
};

#endif // DYNAMIC_ARRAY_HPP
