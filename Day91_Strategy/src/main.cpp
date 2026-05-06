/**
 * Day 91: Design Pattern - Strategy
 * 
 * The Strategy pattern defines a family of algorithms, encapsulates each one,
 * and makes them interchangeable. Strategy lets the algorithm vary independently
 * from clients that use it.
 * 
 * Key participants:
 * - Strategy: Interface common to all supported algorithms
 * - ConcreteStrategy: Implements algorithm using Strategy interface
 * - Context: Maintains reference to Strategy, may define interface for Strategy
 */

#include <iostream>
#include <vector>
#include <memory>
#include "PaymentStrategy.hpp"
#include "SortStrategy.hpp"

// Helper function to print vector
void printVector(const std::vector<int>& vec, const std::string& label) {
    std::cout << label << ": ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << "\n";
}

// ============================================
// Demo: Payment Strategy
// ============================================
void demoPaymentStrategy() {
    std::cout << "\n=== Payment Strategy Demo ===\n\n";
    
    // TODO: Create a shopping cart
    ShoppingCart cart;
    
    // TODO: Add items to cart
    cart.addItem("Laptop", 999.99);
    cart.addItem("Mouse", 29.99);
    cart.addItem("Keyboard", 79.99);
    
    std::cout << "\nTotal: $" << cart.getTotal() << "\n\n";
    
    // TODO: Pay with credit card
    // 1. Create CreditCardPayment strategy
    // 2. Set it on the cart
    // 3. Call checkout()
    std::cout << "Paying with Credit Card...\n";
    // auto creditCard = std::make_unique<CreditCardPayment>("1234567890123456", "123", "12/25");
    // cart.setPaymentStrategy(std::move(creditCard));
    // cart.checkout();
    
    // Clear cart for next demo
    cart.clear();
    cart.addItem("Book", 19.99);
    
    // TODO: Switch to PayPal and pay
    std::cout << "\nPaying with PayPal...\n";
    // auto paypal = std::make_unique<PayPalPayment>("user@example.com");
    // cart.setPaymentStrategy(std::move(paypal));
    // cart.checkout();
    
    // Clear cart for next demo
    cart.clear();
    cart.addItem("NFT", 500.00);
    
    // TODO: Switch to Crypto and pay
    std::cout << "\nPaying with Cryptocurrency...\n";
    // auto crypto = std::make_unique<CryptoPayment>("0x742d35Cc6634C0532925a3b844Bc9e7595f");
    // cart.setPaymentStrategy(std::move(crypto));
    // cart.checkout();
}

// ============================================
// Demo: Sorting Strategy
// ============================================
void demoSortingStrategy() {
    std::cout << "\n=== Sorting Strategy Demo ===\n\n";
    
    // Original data
    std::vector<int> original = {64, 34, 25, 12, 22, 11, 90};
    printVector(original, "Original");
    
    // TODO: Create Sorter context
    Sorter sorter;
    
    // TODO: Test with BubbleSort
    std::cout << "\nUsing Bubble Sort:\n";
    std::vector<int> data1 = original;
    // sorter.setStrategy(std::make_unique<BubbleSort>());
    // sorter.sort(data1);
    // printVector(data1, "Sorted");
    
    // TODO: Test with QuickSort
    std::cout << "\nUsing Quick Sort:\n";
    std::vector<int> data2 = original;
    // sorter.setStrategy(std::make_unique<QuickSort>());
    // sorter.sort(data2);
    // printVector(data2, "Sorted");
    
    // TODO: Test with MergeSort
    std::cout << "\nUsing Merge Sort:\n";
    std::vector<int> data3 = original;
    // sorter.setStrategy(std::make_unique<MergeSort>());
    // sorter.sort(data3);
    // printVector(data3, "Sorted");
    
    // TODO: Performance comparison with larger dataset
    std::cout << "\n--- Performance Test ---\n";
    std::cout << "TODO: Create larger dataset and compare strategy times\n";
}

// ============================================
// Bonus: Compression Strategy
// ============================================

// TODO: Define CompressionStrategy interface
// class CompressionStrategy {
// public:
//     virtual ~CompressionStrategy() = default;
//     virtual std::string compress(const std::string& data) = 0;
//     virtual std::string decompress(const std::string& data) = 0;
//     virtual std::string getName() const = 0;
// };

// TODO: Implement concrete compression strategies
// - RunLengthEncoding: Simple RLE compression
// - NoCompression: Pass-through (no actual compression)

void demoCompressionStrategy() {
    std::cout << "\n=== Compression Strategy Demo (Bonus) ===\n\n";
    
    std::string testData = "AAABBBCCCCDDDDDEEEEE";
    std::cout << "Original: " << testData << " (length: " << testData.length() << ")\n";
    
    // TODO: Test with different compression strategies
    std::cout << "TODO: Implement compression strategies\n";
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 91: Strategy Design Pattern\n";
    std::cout << "========================================\n";
    
    demoPaymentStrategy();
    demoSortingStrategy();
    demoCompressionStrategy();
    
    std::cout << "\n========================================\n";
    std::cout << "   Strategy Pattern Benefits:\n";
    std::cout << "   - Algorithms encapsulated separately\n";
    std::cout << "   - Easy to add new strategies\n";
    std::cout << "   - Runtime algorithm switching\n";
    std::cout << "   - Follows Open/Closed Principle\n";
    std::cout << "========================================\n";
    
    return 0;
}
