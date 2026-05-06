# Day 91: Design Pattern - Strategy

## Learning Objectives
- Understand the Strategy design pattern and its purpose
- Learn to encapsulate algorithms in separate classes
- Practice runtime algorithm selection
- Apply composition over inheritance principle
- Implement interchangeable behaviors

## Concepts Covered
- Strategy pattern structure (Context, Strategy interface, Concrete strategies)
- Encapsulation of algorithms
- Open/Closed Principle (OCP)
- Dependency Injection
- Runtime behavior switching
- Composition vs Inheritance

## Tasks

### Task 1: Payment Strategy
Create a payment processing system:
- Define `PaymentStrategy` interface with `pay(double amount)` method
- Implement `CreditCardPayment`, `PayPalPayment`, `CryptoPayment` strategies
- Create `ShoppingCart` context that uses a payment strategy

### Task 2: Sorting Strategy
Implement interchangeable sorting algorithms:
- Define `SortStrategy` interface with `sort(vector<int>&)` method
- Implement `BubbleSort`, `QuickSort`, `MergeSort` strategies
- Create `Sorter` context that can switch strategies

### Task 3: Compression Strategy
Build a file compression system:
- Define `CompressionStrategy` interface
- Implement `ZipCompression`, `RarCompression`, `NoCompression`
- Create `FileCompressor` that uses strategies

### Task 4: Validation Strategy
Create a form validation system:
- Define `ValidationStrategy` interface
- Implement `EmailValidator`, `PhoneValidator`, `PasswordValidator`
- Allow combining multiple validators

## Bonus Challenges
1. Add a strategy that combines multiple strategies (composite)
2. Implement strategy caching for expensive operations
3. Create a strategy factory that selects strategy based on input
4. Add logging decorator for strategies

## Common Mistakes to Avoid
- Creating strategies with too much state
- Not defining a clear interface for all strategies
- Forgetting to handle null/default strategy
- Making the context too tightly coupled to specific strategies
- Overusing the pattern for simple conditional logic

## Expected Output
```
=== Payment Strategy Demo ===
Processing $100.50 via Credit Card...
Card: **** **** **** 1234
Payment successful!

Switching to PayPal...
Processing $50.25 via PayPal...
Email: user@example.com
Payment successful!

=== Sorting Strategy Demo ===
Original: 64 34 25 12 22 11 90
BubbleSort: 11 12 22 25 34 64 90
QuickSort: 11 12 22 25 34 64 90
```
