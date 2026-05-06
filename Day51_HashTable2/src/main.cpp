#include <iostream>
#include <string>
#include "HashTable.h"

// Function to demonstrate chaining hash table
void demonstrateChainingHashTable() {
    std::cout << "=== Chaining Hash Table Demo ===" << std::endl;
    
    // TODO: Create a ChainingHashTable with small initial size (e.g., 5)
    // to easily observe collisions
    
    // TODO: Insert several key-value pairs
    // Use keys that will likely collide (e.g., strings of similar lengths)
    // Example: "cat", "act", "tac" might collide with simple hash functions
    
    // TODO: Display the table structure to visualize chains
    
    // TODO: Test retrieval of values
    
    // TODO: Test removal and verify the chain is updated
    
    // TODO: Test rehashing by inserting many elements
    
    std::cout << std::endl;
}

// Function to demonstrate linear probing hash table
void demonstrateLinearProbingHashTable() {
    std::cout << "=== Linear Probing Hash Table Demo ===" << std::endl;
    
    // TODO: Create a LinearProbingHashTable with small initial size
    
    // TODO: Insert key-value pairs and observe probing
    
    // TODO: Display the table to see how elements are distributed
    
    // TODO: Test the probe count for different keys
    
    // TODO: Remove some elements and observe tombstones
    
    // TODO: Insert new elements that reuse tombstone slots
    
    std::cout << std::endl;
}

// Function to compare performance of both implementations
void comparePerformance() {
    std::cout << "=== Performance Comparison ===" << std::endl;
    
    // TODO: Create both types of hash tables with the same initial size
    
    // TODO: Insert the same set of keys into both tables
    
    // TODO: Measure and compare:
    // - Load factors
    // - Average probe counts for linear probing
    // - Memory usage (rough estimate)
    
    // TODO: Test with increasing number of elements to observe
    // how performance degrades differently for each implementation
    
    std::cout << std::endl;
}

// Function to demonstrate collision scenarios
void demonstrateCollisions() {
    std::cout << "=== Collision Demonstration ===" << std::endl;
    
    // TODO: Create a very small hash table (size 3 or 4)
    
    // TODO: Insert more elements than the table size
    
    // TODO: Show how chaining handles this vs linear probing
    
    // TODO: Demonstrate what happens when linear probing table is nearly full
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 51: Hash Table - Collision Handling" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;
    
    // TODO: Uncomment these as you implement the hash tables
    
    // demonstrateChainingHashTable();
    // demonstrateLinearProbingHashTable();
    // demonstrateCollisions();
    // comparePerformance();
    
    // Quick test template - modify as needed
    std::cout << "Quick Test:" << std::endl;
    std::cout << "-----------" << std::endl;
    
    // Test Chaining Hash Table
    ChainingHashTable<std::string, int> chainTable(5);
    
    // TODO: Add your test code here
    // chainTable.insert("apple", 1);
    // chainTable.insert("banana", 2);
    // chainTable.display();
    
    std::cout << std::endl;
    
    // Test Linear Probing Hash Table
    LinearProbingHashTable<std::string, int> probeTable(5);
    
    // TODO: Add your test code here
    // probeTable.insert("cat", 10);
    // probeTable.insert("dog", 20);
    // probeTable.display();
    
    std::cout << std::endl;
    std::cout << "Implementation complete! Run tests above." << std::endl;
    
    return 0;
}
