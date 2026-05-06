# Day 100: Capstone Project - Mini Database Engine

## 🎉 Congratulations on reaching Day 100! 🎉

This capstone project combines all the concepts learned throughout the 100 Days of Code challenge.

## Learning Objectives
- Apply all previously learned C++ concepts
- Build a complete, functional application
- Practice software architecture and design
- Implement a persistent data store
- Create a command-line interface

## Project Overview

Build a **Mini Database Engine** that supports:
- Creating and dropping tables
- CRUD operations (Create, Read, Update, Delete)
- Simple query language
- Data persistence to files
- Indexing for fast lookups

## Concepts Applied
- **File I/O** (Days 34-36): Persistence
- **Data Structures** (Days 13-14): Tables, indexes
- **OOP** (Days 22-33): Database, Table, Record classes
- **Exception Handling** (Days 37-38): Error handling
- **Command-line Interface** (Day 96): Query parser
- **Memory Management** (Day 20): Efficient storage

## Features to Implement

### Core Features
1. **Table Management**
   - CREATE TABLE name (col1, col2, ...)
   - DROP TABLE name
   - SHOW TABLES

2. **Data Operations**
   - INSERT INTO table VALUES (v1, v2, ...)
   - SELECT * FROM table [WHERE condition]
   - UPDATE table SET col=val [WHERE condition]
   - DELETE FROM table [WHERE condition]

3. **Persistence**
   - Save tables to disk automatically
   - Load database on startup
   - Data file format (binary or text)

4. **Indexing**
   - Primary key index (auto ID)
   - Fast lookup by key

### Bonus Features
- Multiple data types (int, string, float)
- ORDER BY and LIMIT
- JOIN operations (simple)
- Transactions (BEGIN, COMMIT, ROLLBACK)
- Export to CSV

## Architecture

```
MiniDB/
├── include/
│   ├── Database.hpp      # Database engine
│   ├── Table.hpp         # Table structure
│   ├── Record.hpp        # Row/record class
│   ├── Index.hpp         # Indexing
│   ├── QueryParser.hpp   # SQL-like parser
│   ├── Storage.hpp       # File persistence
│   └── CLI.hpp           # Command interface
└── src/
    └── main.cpp          # Entry point
```

## Example Session
```
MiniDB> CREATE TABLE users (id, name, email, age)
Table 'users' created.

MiniDB> INSERT INTO users VALUES (1, 'Alice', 'alice@email.com', 25)
Inserted 1 row.

MiniDB> INSERT INTO users VALUES (2, 'Bob', 'bob@email.com', 30)
Inserted 1 row.

MiniDB> SELECT * FROM users
+----+-------+-----------------+-----+
| id | name  | email           | age |
+----+-------+-----------------+-----+
| 1  | Alice | alice@email.com | 25  |
| 2  | Bob   | bob@email.com   | 30  |
+----+-------+-----------------+-----+
2 rows returned.

MiniDB> SELECT * FROM users WHERE age > 26
+----+------+---------------+-----+
| id | name | email         | age |
+----+------+---------------+-----+
| 2  | Bob  | bob@email.com | 30  |
+----+------+---------------+-----+
1 row returned.

MiniDB> UPDATE users SET age = 26 WHERE name = 'Alice'
Updated 1 row.

MiniDB> DELETE FROM users WHERE id = 2
Deleted 1 row.

MiniDB> SAVE
Database saved.

MiniDB> EXIT
Goodbye!
```

## Implementation Tips

1. Start with the data model (Table, Record)
2. Implement basic CRUD without persistence
3. Add the query parser
4. Implement file storage
5. Add indexing for performance
6. Polish the CLI

## Assessment Criteria
- Code compiles without warnings
- All basic operations work correctly
- Data persists across sessions
- Error handling is robust
- Code is well-organized and documented

## 🏆 You've completed 100 Days of C++! 🏆
