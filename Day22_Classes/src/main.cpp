/**
 * Day 22: Classes Introduction - Data + Methods
 * 
 * Learn to create classes that combine data and behavior.
 * Complete the TODO tasks below.
 */

#include <iostream>
#include <string>

// ============================================
// TODO 1: Create a BankAccount Class
// Create a class called BankAccount with:
// - std::string accountNumber
// - std::string ownerName  
// - double balance
// Make all members public for now
// ============================================

class BankAccount {
public:
    // TODO 1: Add member variables here
    
    
    // ============================================
    // TODO 2: Add a Deposit Method
    // void deposit(double amount)
    // - Only add to balance if amount > 0
    // - Print a message showing the deposit
    // ============================================
    
    
    // ============================================
    // TODO 3: Add a Withdraw Method
    // bool withdraw(double amount)
    // - Check if amount > 0 and amount <= balance
    // - If valid, subtract from balance and return true
    // - If invalid, print error and return false
    // ============================================
    
    
    // ============================================
    // TODO 4: Add a Display Method
    // void display()
    // - Print account number, owner name, and balance
    // - Format balance with 2 decimal places
    // ============================================
    
};

// ============================================
// TODO 5: Create a Transfer Function
// bool transfer(BankAccount& from, BankAccount& to, double amount)
// - Withdraw from 'from' account
// - If successful, deposit to 'to' account
// - Return true if transfer succeeded, false otherwise
// ============================================



int main() {
    std::cout << "=== Day 22: Classes Introduction ===" << std::endl;
    std::cout << std::endl;

    // Test TODO 1: Create BankAccount objects
    std::cout << "--- Creating Bank Accounts ---" << std::endl;
    // Uncomment after completing TODO 1:
    // BankAccount acc1;
    // acc1.accountNumber = "ACC001";
    // acc1.ownerName = "Alice";
    // acc1.balance = 1000.00;
    
    // BankAccount acc2;
    // acc2.accountNumber = "ACC002";
    // acc2.ownerName = "Bob";
    // acc2.balance = 500.00;
    std::cout << std::endl;

    // Test TODO 2: Deposit
    std::cout << "--- Testing Deposit ---" << std::endl;
    // Uncomment after completing TODO 2:
    // acc1.deposit(250.00);
    // acc1.deposit(-50.00);  // Should be rejected
    std::cout << std::endl;

    // Test TODO 3: Withdraw
    std::cout << "--- Testing Withdraw ---" << std::endl;
    // Uncomment after completing TODO 3:
    // bool success1 = acc1.withdraw(200.00);
    // std::cout << "Withdrawal successful: " << (success1 ? "Yes" : "No") << std::endl;
    // bool success2 = acc1.withdraw(5000.00);  // Should fail
    // std::cout << "Withdrawal successful: " << (success2 ? "Yes" : "No") << std::endl;
    std::cout << std::endl;

    // Test TODO 4: Display
    std::cout << "--- Account Information ---" << std::endl;
    // Uncomment after completing TODO 4:
    // acc1.display();
    // acc2.display();
    std::cout << std::endl;

    // Test TODO 5: Transfer
    std::cout << "--- Testing Transfer ---" << std::endl;
    // Uncomment after completing TODO 5:
    // std::cout << "Transferring $300 from Alice to Bob..." << std::endl;
    // bool transferred = transfer(acc1, acc2, 300.00);
    // std::cout << "Transfer successful: " << (transferred ? "Yes" : "No") << std::endl;
    // std::cout << std::endl;
    // std::cout << "After transfer:" << std::endl;
    // acc1.display();
    // acc2.display();
    std::cout << std::endl;

    return 0;
}
