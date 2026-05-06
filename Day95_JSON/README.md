# Day 95: JSON Parsing (Simple Implementation)

## Learning Objectives
- Understand JSON data format and structure
- Learn parsing techniques for structured data
- Implement a recursive descent parser
- Practice building Abstract Syntax Trees
- Handle various JSON data types

## Concepts Covered
- JSON specification and data types
- Lexical analysis (tokenization)
- Recursive descent parsing
- Variant types for dynamic data
- Error handling in parsers
- Tree traversal and manipulation
- String escaping and Unicode

## JSON Data Types
- **null**: Null value
- **boolean**: true or false
- **number**: Integer or floating-point
- **string**: Double-quoted text
- **array**: Ordered list [...]
- **object**: Key-value pairs {...}

## Tasks

### Task 1: JSON Value Class
Create a class to represent JSON values:
- Store any JSON type (null, bool, number, string, array, object)
- Use std::variant or similar for type safety
- Provide type checking methods (isString, isNumber, etc.)
- Implement accessor methods

### Task 2: Tokenizer
Build a JSON tokenizer:
- Read input character by character
- Identify tokens (braces, brackets, colons, strings, numbers)
- Handle string escapes (\", \\, \n, etc.)
- Skip whitespace

### Task 3: Parser
Implement recursive descent parser:
- Parse objects, arrays, and primitives
- Handle nested structures
- Return JSON value tree
- Report syntax errors with position

### Task 4: Serializer
Write JSON back to string:
- Implement toString/stringify method
- Support pretty printing (indentation)
- Handle all JSON types
- Escape special characters in strings

## Bonus Challenges
1. Add JSON path queries ($.store.book[0].title)
2. Implement JSON merge/diff operations
3. Add streaming parser for large files
4. Support JSON comments (non-standard)

## Common Mistakes to Avoid
- Not handling escaped characters in strings
- Forgetting to skip whitespace between tokens
- Not validating number format properly
- Memory leaks with recursive structures
- Not handling UTF-8 encoding

## Expected Output
```
=== JSON Parser Demo ===
Parsing: {"name": "John", "age": 30, "active": true}

Result:
  Type: object
  Keys: name, age, active
  name = "John" (string)
  age = 30 (number)
  active = true (boolean)

Pretty print:
{
    "name": "John",
    "age": 30,
    "active": true
}
```
