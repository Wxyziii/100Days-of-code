#ifndef PAYMENT_STRATEGY_HPP
#define PAYMENT_STRATEGY_HPP

#include <string>
#include <memory>
#include <iostream>

// ============================================
// Strategy Interface
// ============================================

class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    virtual void pay(double amount) = 0;
    virtual std::string getName() const = 0;
};

// ============================================
// Concrete Strategies
// ============================================

// TODO: Implement CreditCardPayment strategy
// - Store card number, CVV, expiry date
// - Implement pay() to simulate card payment
// - Mask card number when displaying (show last 4 digits)

class CreditCardPayment : public PaymentStrategy {
private:
    std::string cardNumber;
    std::string cvv;
    std::string expiryDate;
    
public:
    CreditCardPayment(const std::string& card, const std::string& cvv, 
                      const std::string& expiry)
        : cardNumber(card), cvv(cvv), expiryDate(expiry) {}
    
    void pay(double amount) override {
        // TODO: Implement credit card payment
        // 1. Display masked card number
        // 2. Simulate payment processing
        // 3. Print success message with amount
    }
    
    std::string getName() const override {
        return "Credit Card";
    }
};

// TODO: Implement PayPalPayment strategy
// - Store email address
// - Implement pay() to simulate PayPal payment

class PayPalPayment : public PaymentStrategy {
private:
    std::string email;
    
public:
    explicit PayPalPayment(const std::string& email) : email(email) {}
    
    void pay(double amount) override {
        // TODO: Implement PayPal payment
        // 1. Display email
        // 2. Simulate redirect to PayPal
        // 3. Print success message
    }
    
    std::string getName() const override {
        return "PayPal";
    }
};

// TODO: Implement CryptoPayment strategy
// - Store wallet address
// - Implement pay() to simulate crypto transfer

class CryptoPayment : public PaymentStrategy {
private:
    std::string walletAddress;
    
public:
    explicit CryptoPayment(const std::string& wallet) : walletAddress(wallet) {}
    
    void pay(double amount) override {
        // TODO: Implement cryptocurrency payment
        // 1. Display wallet address (truncated)
        // 2. Simulate blockchain transaction
        // 3. Print transaction hash (can be fake)
    }
    
    std::string getName() const override {
        return "Cryptocurrency";
    }
};

// ============================================
// Context Class
// ============================================

// TODO: Implement ShoppingCart context
// - Maintain list of items with prices
// - Store current payment strategy
// - Allow changing strategy at runtime

class ShoppingCart {
private:
    std::unique_ptr<PaymentStrategy> paymentStrategy;
    double total = 0.0;
    
public:
    void setPaymentStrategy(std::unique_ptr<PaymentStrategy> strategy) {
        // TODO: Set the payment strategy
    }
    
    void addItem(const std::string& item, double price) {
        // TODO: Add item to cart and update total
        std::cout << "Added: " << item << " - $" << price << "\n";
    }
    
    void checkout() {
        // TODO: Process payment using current strategy
        // 1. Check if strategy is set
        // 2. Display total
        // 3. Call strategy's pay method
    }
    
    double getTotal() const { return total; }
    
    void clear() {
        total = 0.0;
    }
};

#endif // PAYMENT_STRATEGY_HPP
