#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

// Node for chaining (linked list at each bucket)
struct HashNode {
    int key;
    int value;
    HashNode* next;
    
    HashNode(int k, int v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
private:
    HashNode** buckets;  // Array of pointers to linked lists
    int numBuckets;
    int count;
    
    // Hash function
    int hash(int key) const;
    
    // Rehash when load factor is too high
    void rehash();

public:
    // Constructor
    HashTable(int initialCapacity = 10);
    
    // Destructor
    ~HashTable();
    
    // Core operations
    void insert(int key, int value);
    bool remove(int key);
    int get(int key) const;
    bool contains(int key) const;
    
    // Update existing key
    bool update(int key, int newValue);
    
    // Status checks
    bool isEmpty() const;
    int size() const;
    int bucketCount() const;
    double loadFactor() const;
    
    // Display
    void display() const;
    void displayStats() const;
    
    // Clear
    void clear();
    
    // Get all keys
    std::vector<int> keys() const;
    
    // Get all values
    std::vector<int> values() const;
};

// Bonus: String Hash Table
struct StringHashNode {
    std::string key;
    std::string value;
    StringHashNode* next;
    
    StringHashNode(const std::string& k, const std::string& v) 
        : key(k), value(v), next(nullptr) {}
};

class StringHashTable {
private:
    StringHashNode** buckets;
    int numBuckets;
    int count;
    
    int hash(const std::string& key) const;

public:
    StringHashTable(int initialCapacity = 10);
    ~StringHashTable();
    
    void insert(const std::string& key, const std::string& value);
    bool remove(const std::string& key);
    std::string get(const std::string& key) const;
    bool contains(const std::string& key) const;
    
    bool isEmpty() const;
    int size() const;
    void display() const;
};

#endif // HASH_TABLE_H
