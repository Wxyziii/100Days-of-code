# Day 40: OOP Mini Project - Bank Account System

## Project Overview
This is an integrative project that combines all the OOP concepts learned in Days 21-39:
- Classes and Objects (Day 22-26)
- Inheritance (Day 30-31)
- Polymorphism and Virtual Functions (Day 32)
- Abstract Classes (Day 33)
- File I/O (Day 34-36)
- Exception Handling (Day 37-38)
- Namespaces (Day 39)

## Learning Objectives
By the end of this project, you will:
- Design a complete object-oriented system
- Implement inheritance hierarchies for different account types
- Use polymorphism for flexible account operations
- Handle errors gracefully with custom exceptions
- Persist data using file I/O
- Organize code with namespaces

## System Requirements

### Account Types
1. **SavingsAccount**: Has interest rate, minimum balance requirement
2. **CheckingAccount**: Has overdraft limit, transaction fee
3. **FixedDepositAccount**: Has maturity period, penalty for early withdrawal

### Core Features
- Create new accounts (different types)
- Deposit and withdraw money
- Transfer between accounts
- View account details and transaction history
- Calculate and apply interest
- Save/load account data from files

### Exception Handling
- InsufficientFundsException
- InvalidAmountException
- AccountNotFoundException
- MinimumBalanceException
- TransactionLimitException

## Tasks
1. Create base `Account` class and derived account types
2. Implement `Bank` class to manage multiple accounts
3. Create custom exception classes for banking errors
4. Implement file persistence (save/load accounts)
5. Create a menu-driven interface for the banking system

## Class Diagram
```
Banking (namespace)
├── Account (abstract)
│   ├── SavingsAccount
│   ├── CheckingAccount
│   └── FixedDepositAccount
├── Transaction
├── Bank
└── Exceptions
    ├── BankingException (base)
    ├── InsufficientFundsException
    ├── InvalidAmountException
    └── AccountNotFoundException
```

## Bonus Challenges
- [ ] Add transaction history with timestamps
- [ ] Implement account statements generation
- [ ] Add user authentication (PIN/password)
- [ ] Create multiple account holders (customers)
- [ ] Add monthly statement generation to file

## Grading Criteria
- Proper use of inheritance and polymorphism
- Effective exception handling
- Clean code organization with namespaces
- Working file persistence
- User-friendly interface
- Code quality and documentation

## Key Takeaways
This project demonstrates how all OOP concepts work together in a real-world application. Good software design involves:
- Separation of concerns
- Proper abstraction levels
- Defensive programming with exceptions
- Data persistence for user data
- Clean, maintainable code structure
