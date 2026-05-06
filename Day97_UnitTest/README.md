# Day 97: Unit Testing with Assertions (Simple Test Framework)

## Learning Objectives
- Understand unit testing principles
- Learn assertion-based testing techniques
- Implement a simple test framework
- Practice test-driven development concepts
- Handle test discovery and reporting

## Concepts Covered
- Unit test structure (Arrange-Act-Assert)
- Assertion macros and functions
- Test fixtures and setup/teardown
- Test discovery and registration
- Test suites and organization
- Test reporting and output
- Exception testing

## Tasks

### Task 1: Basic Assertions
Implement fundamental assertion functions:
- ASSERT_TRUE / ASSERT_FALSE
- ASSERT_EQ / ASSERT_NE
- ASSERT_LT / ASSERT_GT / ASSERT_LE / ASSERT_GE
- ASSERT_NEAR (for floating point)
- ASSERT_THROWS

### Task 2: Test Registration
Create test registration system:
- TEST macro for defining tests
- Automatic test discovery
- Test naming and identification
- Group tests into suites

### Task 3: Test Runner
Build a test runner:
- Run all registered tests
- Catch and report failures
- Display pass/fail summary
- Support filtering tests by name

### Task 4: Fixtures and Setup
Implement test fixtures:
- SetUp and TearDown methods
- Shared state between related tests
- Test isolation guarantees
- Resource management

## Bonus Challenges
1. Add test timeout support
2. Implement parameterized tests
3. Add XML/JSON output format
4. Create code coverage tracking

## Common Mistakes to Avoid
- Tests that depend on execution order
- Tests that modify global state
- Not testing edge cases
- Tests that are too complex
- Ignoring test failures

## Expected Output
```
=======================================
Running Unit Tests
=======================================

[SUITE] MathTests
  [PASS] AddPositiveNumbers
  [PASS] AddNegativeNumbers
  [FAIL] DivideByZero
         Expected exception but none was thrown
         at math_tests.cpp:45
  [PASS] Multiply

[SUITE] StringTests
  [PASS] Concatenation
  [PASS] SubstringExtraction

=======================================
Results: 5 passed, 1 failed, 6 total
=======================================
```
