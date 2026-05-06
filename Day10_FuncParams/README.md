# 📌 Day 10: Functions - Parameters & Return Values

Master passing data to functions and getting results back.

---

## 🎯 Learning Objectives
1. Pass parameters to functions
2. Return values from functions
3. Understand pass-by-value semantics
4. Use multiple parameters effectively

## 🧠 Concepts Covered
| Concept | Description |
|---------|-------------|
| Parameters | Input values to a function |
| Arguments | Actual values passed when calling |
| Return statement | Sends value back to caller |
| Pass-by-value | Copy of argument is made |
| Default parameters | `int f(int x = 10)` |

## 🛠 Requirements
- C++17 compatible compiler
- CMake 3.16+

## ▶️ How to Build & Run
```bash
mkdir build && cd build
cmake .. && cmake --build .
./func_params
```

## 📚 Tasks to Complete
1. **Task 1**: Write `add(int a, int b)` that returns sum
2. **Task 2**: Write `max(int a, int b)` returning larger value
3. **Task 3**: Write `isEven(int n)` returning bool
4. **Task 4**: Write `power(int base, int exp)` for exponentiation
5. **Task 5**: Write `clamp(int val, int min, int max)`

## 🚀 Bonus Challenges
- Write a `factorial(int n)` function
- Create `isPrime(int n)` function
- Write `gcd(int a, int b)` for greatest common divisor

## ❗ Common Mistakes to Avoid
| Mistake | Solution |
|---------|----------|
| Forgetting return | Non-void functions must return |
| Not using returned value | Store or use: `int result = add(1,2);` |
| Wrong return type | Match return type to returned value |
