/**
 * Day 40: OOP Mini Project - Bank Account System
 * 
 * This integrative project combines:
 * - Classes and Objects
 * - Inheritance and Polymorphism
 * - Abstract Classes
 * - File I/O
 * - Exception Handling
 * - Namespaces
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <map>

// ============================================================================
// BANKING NAMESPACE - All banking classes organized in one namespace
// ============================================================================
namespace Banking {

// ============================================================================
// TASK 1: Custom Exception Classes
// ============================================================================
// TODO: Create a base BankingException class
// - Inherits from std::exception
// - Stores error message
// - Overrides what()

class BankingException : public std::exception {
protected:
    std::string message;
public:
    BankingException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

// TODO: Create InsufficientFundsException
// - Stores requested amount and available balance
// - Provides meaningful error message

class InsufficientFundsException : public BankingException {
    // TODO: Add members for amount and balance
    // double requestedAmount;
    // double availableBalance;
public:
    // TODO: Implement constructor
    // InsufficientFundsException(double requested, double available)
    //     : BankingException("Insufficient funds: requested $" + 
    //                        std::to_string(requested) + ", available $" +
    //                        std::to_string(available)),
    //       requestedAmount(requested), availableBalance(available) {}
    
    InsufficientFundsException(const std::string& msg) : BankingException(msg) {}
};

// TODO: Create InvalidAmountException
// - For negative or zero amounts

class InvalidAmountException : public BankingException {
public:
    // TODO: Implement
    // InvalidAmountException(double amount)
    //     : BankingException("Invalid amount: $" + std::to_string(amount)) {}
    
    InvalidAmountException(const std::string& msg) : BankingException(msg) {}
};

// TODO: Create AccountNotFoundException

class AccountNotFoundException : public BankingException {
public:
    // TODO: Implement
    // AccountNotFoundException(const std::string& accountNumber)
    //     : BankingException("Account not found: " + accountNumber) {}
    
    AccountNotFoundException(const std::string& msg) : BankingException(msg) {}
};

// TODO: Create MinimumBalanceException

class MinimumBalanceException : public BankingException {
public:
    // TODO: Implement
    // MinimumBalanceException(double minimum, double resultingBalance)
    //     : BankingException("Transaction would result in balance ($" +
    //                        std::to_string(resultingBalance) + 
    //                        ") below minimum ($" + std::to_string(minimum) + ")") {}
    
    MinimumBalanceException(const std::string& msg) : BankingException(msg) {}
};

// ============================================================================
// Transaction Class - Records each transaction
// ============================================================================
struct Transaction {
    std::string type;       // "DEPOSIT", "WITHDRAW", "TRANSFER", "INTEREST"
    double amount;
    std::string timestamp;
    double balanceAfter;
    
    Transaction(const std::string& t, double amt, double bal)
        : type(t), amount(amt), balanceAfter(bal) {
        // Get current timestamp
        time_t now = time(nullptr);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
        timestamp = buffer;
    }
    
    void display() const {
        std::cout << std::left << std::setw(12) << type
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << amount
                  << std::setw(15) << balanceAfter
                  << "  " << timestamp << "\n";
    }
};

// ============================================================================
// TASK 2: Abstract Account Base Class
// ============================================================================
// TODO: Create an abstract Account class with:
// - Protected members: accountNumber, holderName, balance, transactions vector
// - Pure virtual methods: getAccountType(), calculateInterest()
// - Virtual methods: deposit(), withdraw(), displayInfo()
// - Concrete methods: getBalance(), getAccountNumber(), addTransaction()

class Account {
protected:
    std::string accountNumber;
    std::string holderName;
    double balance;
    std::vector<Transaction> transactions;
    
public:
    Account(const std::string& accNum, const std::string& holder, double initialBalance = 0.0)
        : accountNumber(accNum), holderName(holder), balance(initialBalance) {
        if (initialBalance > 0) {
            transactions.emplace_back("OPENING", initialBalance, balance);
        }
    }
    
    virtual ~Account() = default;
    
    // TODO: Implement pure virtual methods
    // virtual std::string getAccountType() const = 0;
    // virtual double calculateInterest() const = 0;
    
    // TODO: Implement virtual deposit method
    // virtual void deposit(double amount) {
    //     if (amount <= 0) {
    //         throw InvalidAmountException(amount);
    //     }
    //     balance += amount;
    //     transactions.emplace_back("DEPOSIT", amount, balance);
    // }
    
    // TODO: Implement virtual withdraw method
    // virtual void withdraw(double amount) {
    //     if (amount <= 0) {
    //         throw InvalidAmountException(amount);
    //     }
    //     if (amount > balance) {
    //         throw InsufficientFundsException(amount, balance);
    //     }
    //     balance -= amount;
    //     transactions.emplace_back("WITHDRAW", amount, balance);
    // }
    
    // TODO: Implement displayInfo method
    // virtual void displayInfo() const {
    //     std::cout << "Account Type: " << getAccountType() << "\n";
    //     std::cout << "Account Number: " << accountNumber << "\n";
    //     std::cout << "Holder Name: " << holderName << "\n";
    //     std::cout << "Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
    // }
    
    // Getters
    std::string getAccountNumber() const { return accountNumber; }
    std::string getHolderName() const { return holderName; }
    double getBalance() const { return balance; }
    
    // Display transaction history
    void displayTransactions() const {
        std::cout << "\n--- Transaction History for " << accountNumber << " ---\n";
        std::cout << std::left << std::setw(12) << "Type"
                  << std::right << std::setw(12) << "Amount"
                  << std::setw(15) << "Balance"
                  << "  Timestamp\n";
        std::cout << std::string(60, '-') << "\n";
        for (const auto& t : transactions) {
            t.display();
        }
    }
    
    // Placeholder implementations (remove when implementing TODOs)
    virtual std::string getAccountType() const { return "Base Account"; }
    virtual double calculateInterest() const { return 0.0; }
    virtual void deposit(double amount) { 
        balance += amount;
        std::cout << "[Implement deposit with validation]\n";
    }
    virtual void withdraw(double amount) {
        balance -= amount;
        std::cout << "[Implement withdraw with validation]\n";
    }
    virtual void displayInfo() const {
        std::cout << "[Implement displayInfo]\n";
    }
};

// ============================================================================
// TASK 3: Derived Account Classes
// ============================================================================

// TODO: Create SavingsAccount class
// - Additional members: interestRate, minimumBalance
// - Override withdraw to enforce minimum balance
// - Implement calculateInterest based on interest rate

class SavingsAccount : public Account {
private:
    double interestRate;      // Annual interest rate (e.g., 0.05 for 5%)
    double minimumBalance;    // Minimum required balance
    
public:
    SavingsAccount(const std::string& accNum, const std::string& holder,
                   double initialBalance = 0.0, double rate = 0.03, double minBal = 100.0)
        : Account(accNum, holder, initialBalance), 
          interestRate(rate), minimumBalance(minBal) {}
    
    // TODO: Override getAccountType
    // std::string getAccountType() const override { return "Savings Account"; }
    
    // TODO: Override calculateInterest
    // double calculateInterest() const override {
    //     return balance * interestRate;
    // }
    
    // TODO: Override withdraw to check minimum balance
    // void withdraw(double amount) override {
    //     if (amount <= 0) throw InvalidAmountException(amount);
    //     if (balance - amount < minimumBalance) {
    //         throw MinimumBalanceException(minimumBalance, balance - amount);
    //     }
    //     Account::withdraw(amount);
    // }
    
    // TODO: Add method to apply interest
    // void applyInterest() {
    //     double interest = calculateInterest();
    //     balance += interest;
    //     transactions.emplace_back("INTEREST", interest, balance);
    // }
    
    // TODO: Override displayInfo
    // void displayInfo() const override {
    //     Account::displayInfo();
    //     std::cout << "Interest Rate: " << (interestRate * 100) << "%\n";
    //     std::cout << "Minimum Balance: $" << minimumBalance << "\n";
    // }
    
    std::string getAccountType() const override { return "Savings Account"; }
    double calculateInterest() const override { return balance * interestRate; }
};

// TODO: Create CheckingAccount class
// - Additional members: overdraftLimit, transactionFee
// - Override withdraw to allow overdraft up to limit
// - Apply transaction fee on withdrawals

class CheckingAccount : public Account {
private:
    double overdraftLimit;    // How much can go negative
    double transactionFee;    // Fee per withdrawal
    
public:
    CheckingAccount(const std::string& accNum, const std::string& holder,
                    double initialBalance = 0.0, double overdraft = 500.0, double fee = 1.50)
        : Account(accNum, holder, initialBalance),
          overdraftLimit(overdraft), transactionFee(fee) {}
    
    // TODO: Implement overrides
    // std::string getAccountType() const override { return "Checking Account"; }
    // 
    // void withdraw(double amount) override {
    //     if (amount <= 0) throw InvalidAmountException(amount);
    //     double totalDeduction = amount + transactionFee;
    //     if (balance - totalDeduction < -overdraftLimit) {
    //         throw InsufficientFundsException(totalDeduction, balance + overdraftLimit);
    //     }
    //     balance -= totalDeduction;
    //     transactions.emplace_back("WITHDRAW", amount, balance);
    //     transactions.emplace_back("FEE", transactionFee, balance);
    // }
    // 
    // void displayInfo() const override {
    //     Account::displayInfo();
    //     std::cout << "Overdraft Limit: $" << overdraftLimit << "\n";
    //     std::cout << "Transaction Fee: $" << transactionFee << "\n";
    // }
    
    std::string getAccountType() const override { return "Checking Account"; }
    double calculateInterest() const override { return 0.0; }
};

// TODO: Create FixedDepositAccount class
// - Additional members: maturityPeriod (months), earlyWithdrawalPenalty
// - Override withdraw to apply penalty if before maturity
// - Higher interest rate

class FixedDepositAccount : public Account {
private:
    int maturityMonths;
    double penaltyRate;       // Percentage of interest lost for early withdrawal
    double interestRate;
    std::string depositDate;
    
public:
    FixedDepositAccount(const std::string& accNum, const std::string& holder,
                        double amount, int months = 12, double rate = 0.06)
        : Account(accNum, holder, amount),
          maturityMonths(months), penaltyRate(0.5), interestRate(rate) {
        time_t now = time(nullptr);
        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", localtime(&now));
        depositDate = buffer;
    }
    
    // TODO: Implement overrides
    // std::string getAccountType() const override { return "Fixed Deposit"; }
    // 
    // double calculateInterest() const override {
    //     return balance * interestRate * (maturityMonths / 12.0);
    // }
    // 
    // void withdraw(double amount) override {
    //     // Can only withdraw entire amount
    //     if (amount != balance) {
    //         throw InvalidAmountException("Fixed deposits must be withdrawn in full");
    //     }
    //     // Apply penalty for early withdrawal (simplified - always applies)
    //     double penalty = calculateInterest() * penaltyRate;
    //     balance -= penalty;
    //     transactions.emplace_back("PENALTY", penalty, balance);
    //     Account::withdraw(balance);
    // }
    
    std::string getAccountType() const override { return "Fixed Deposit"; }
    double calculateInterest() const override { return balance * interestRate; }
};

// ============================================================================
// TASK 4: Bank Class - Manages Multiple Accounts
// ============================================================================
// TODO: Create a Bank class that:
// - Stores accounts using smart pointers
// - Can create different account types
// - Find accounts by number
// - Transfer between accounts
// - Save/load accounts to/from file

class Bank {
private:
    std::string bankName;
    std::vector<std::unique_ptr<Account>> accounts;
    int nextAccountNumber;
    
    std::string generateAccountNumber() {
        std::ostringstream oss;
        oss << "ACC" << std::setw(6) << std::setfill('0') << nextAccountNumber++;
        return oss.str();
    }
    
public:
    Bank(const std::string& name) : bankName(name), nextAccountNumber(1001) {}
    
    // TODO: Implement createSavingsAccount
    // Account* createSavingsAccount(const std::string& holder, double initialDeposit,
    //                               double interestRate = 0.03) {
    //     auto acc = std::make_unique<SavingsAccount>(
    //         generateAccountNumber(), holder, initialDeposit, interestRate);
    //     Account* ptr = acc.get();
    //     accounts.push_back(std::move(acc));
    //     return ptr;
    // }
    
    // TODO: Implement createCheckingAccount
    // Account* createCheckingAccount(const std::string& holder, double initialDeposit,
    //                                double overdraft = 500.0) {
    //     auto acc = std::make_unique<CheckingAccount>(
    //         generateAccountNumber(), holder, initialDeposit, overdraft);
    //     Account* ptr = acc.get();
    //     accounts.push_back(std::move(acc));
    //     return ptr;
    // }
    
    // TODO: Implement findAccount
    // Account* findAccount(const std::string& accountNumber) {
    //     for (auto& acc : accounts) {
    //         if (acc->getAccountNumber() == accountNumber) {
    //             return acc.get();
    //         }
    //     }
    //     throw AccountNotFoundException(accountNumber);
    // }
    
    // TODO: Implement transfer
    // void transfer(const std::string& fromAcc, const std::string& toAcc, double amount) {
    //     Account* from = findAccount(fromAcc);
    //     Account* to = findAccount(toAcc);
    //     from->withdraw(amount);
    //     to->deposit(amount);
    // }
    
    // TODO: Implement displayAllAccounts
    // void displayAllAccounts() const {
    //     std::cout << "\n===== " << bankName << " - All Accounts =====\n";
    //     for (const auto& acc : accounts) {
    //         std::cout << "\n";
    //         acc->displayInfo();
    //         std::cout << std::string(40, '-') << "\n";
    //     }
    // }
    
    // Placeholder implementations
    Account* createSavingsAccount(const std::string& holder, double deposit) {
        auto acc = std::make_unique<SavingsAccount>(generateAccountNumber(), holder, deposit);
        Account* ptr = acc.get();
        accounts.push_back(std::move(acc));
        std::cout << "[Implement full createSavingsAccount]\n";
        return ptr;
    }
    
    Account* createCheckingAccount(const std::string& holder, double deposit) {
        auto acc = std::make_unique<CheckingAccount>(generateAccountNumber(), holder, deposit);
        Account* ptr = acc.get();
        accounts.push_back(std::move(acc));
        std::cout << "[Implement full createCheckingAccount]\n";
        return ptr;
    }
    
    void displayAllAccounts() const {
        std::cout << "\n===== " << bankName << " - All Accounts =====\n";
        for (const auto& acc : accounts) {
            std::cout << "Account: " << acc->getAccountNumber() 
                      << " | Holder: " << acc->getHolderName()
                      << " | Balance: $" << acc->getBalance()
                      << " | Type: " << acc->getAccountType() << "\n";
        }
    }
    
    size_t getAccountCount() const { return accounts.size(); }
    std::string getBankName() const { return bankName; }
};

// ============================================================================
// TASK 5: File Persistence
// ============================================================================
// TODO: Implement saveAccounts and loadAccounts functions

bool saveAccounts(const Bank& bank, const std::string& filename) {
    std::cout << "\n--- Saving accounts to " << filename << " ---\n";
    
    // TODO: Open file for writing
    // std::ofstream file(filename);
    // if (!file) return false;
    
    // TODO: Write header and account data
    // file << "# " << bank.getBankName() << " Account Data\n";
    // file << "# Format: type,number,holder,balance,specific_data\n";
    // 
    // for (const auto& acc : accounts) {
    //     file << acc->getAccountType() << ","
    //          << acc->getAccountNumber() << ","
    //          << acc->getHolderName() << ","
    //          << acc->getBalance() << "\n";
    // }
    
    std::cout << "[Implement file saving]\n";
    return false;
}

bool loadAccounts(Bank& bank, const std::string& filename) {
    std::cout << "\n--- Loading accounts from " << filename << " ---\n";
    
    // TODO: Open file for reading
    // std::ifstream file(filename);
    // if (!file) return false;
    
    // TODO: Read and parse account data
    // TODO: Create appropriate account types
    
    std::cout << "[Implement file loading]\n";
    return false;
}

} // namespace Banking

// ============================================================================
// Menu-Driven Interface
// ============================================================================
void displayMenu() {
    std::cout << "\n========== BANK MENU ==========\n";
    std::cout << "1. Create Savings Account\n";
    std::cout << "2. Create Checking Account\n";
    std::cout << "3. Deposit Money\n";
    std::cout << "4. Withdraw Money\n";
    std::cout << "5. Transfer Money\n";
    std::cout << "6. View Account Details\n";
    std::cout << "7. View All Accounts\n";
    std::cout << "8. View Transaction History\n";
    std::cout << "9. Save Accounts to File\n";
    std::cout << "10. Load Accounts from File\n";
    std::cout << "0. Exit\n";
    std::cout << "================================\n";
    std::cout << "Enter choice: ";
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    std::cout << "=== Day 40: Bank Account System ===\n";
    std::cout << "Combining: Classes, Inheritance, Polymorphism,\n";
    std::cout << "File I/O, Exceptions, and Namespaces\n\n";
    
    // Create bank instance
    Banking::Bank bank("First National Bank");
    
    // Demo: Create some accounts
    std::cout << "--- Creating Sample Accounts ---\n";
    auto* savings1 = bank.createSavingsAccount("Alice Johnson", 1000.0);
    auto* checking1 = bank.createCheckingAccount("Bob Smith", 500.0);
    auto* savings2 = bank.createSavingsAccount("Charlie Brown", 2500.0);
    
    std::cout << "\nCreated " << bank.getAccountCount() << " accounts.\n";
    
    // Display all accounts
    bank.displayAllAccounts();
    
    // Demo: Perform transactions
    std::cout << "\n--- Performing Transactions ---\n";
    
    try {
        // Deposit
        std::cout << "\nDepositing $200 to " << savings1->getAccountNumber() << "\n";
        savings1->deposit(200);
        std::cout << "New balance: $" << savings1->getBalance() << "\n";
        
        // Withdraw
        std::cout << "\nWithdrawing $100 from " << checking1->getAccountNumber() << "\n";
        checking1->withdraw(100);
        std::cout << "New balance: $" << checking1->getBalance() << "\n";
        
        // Try invalid operations (uncomment to test exceptions)
        // std::cout << "\nTrying to withdraw too much...\n";
        // savings1->withdraw(10000);  // Should throw InsufficientFundsException
        
    } catch (const Banking::BankingException& e) {
        std::cerr << "Banking Error: " << e.what() << "\n";
    }
    
    // Show transaction history
    std::cout << "\n--- Transaction History Demo ---\n";
    savings1->displayTransactions();
    
    // File persistence demo
    std::cout << "\n--- File Persistence Demo ---\n";
    Banking::saveAccounts(bank, "accounts.txt");
    
    // Interactive menu (simplified for demo)
    std::cout << "\n--- Interactive Menu ---\n";
    std::cout << "(In a full implementation, this would be an interactive loop)\n";
    displayMenu();
    std::cout << "\n[Implement interactive menu loop]\n";
    
    // Summary
    std::cout << "\n=== Project Summary ===\n";
    std::cout << "This project demonstrates:\n";
    std::cout << "1. Abstract base class (Account)\n";
    std::cout << "2. Inheritance (SavingsAccount, CheckingAccount, etc.)\n";
    std::cout << "3. Polymorphism (virtual methods, base pointers)\n";
    std::cout << "4. Custom exceptions (BankingException hierarchy)\n";
    std::cout << "5. Namespaces (Banking::)\n";
    std::cout << "6. File I/O (save/load accounts)\n";
    std::cout << "7. Smart pointers (unique_ptr for account management)\n";
    
    std::cout << "\n=== Tasks to Complete ===\n";
    std::cout << "1. Implement full exception classes with details\n";
    std::cout << "2. Complete Account class virtual methods\n";
    std::cout << "3. Implement all derived account classes fully\n";
    std::cout << "4. Complete Bank class methods (find, transfer)\n";
    std::cout << "5. Implement file save/load functionality\n";
    std::cout << "6. Create interactive menu loop\n";
    
    return 0;
}
