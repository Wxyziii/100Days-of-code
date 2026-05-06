#include "HashTable.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// =============================================================================
// HashTable - Constructor
// =============================================================================
HashTable::HashTable(int initialCapacity) {
    // TODO: Set numBuckets (use a prime number for better distribution)
    // TODO: Allocate array of HashNode pointers
    // TODO: Initialize all bucket pointers to nullptr
    // TODO: Set count to 0
}

// =============================================================================
// HashTable - Destructor
// =============================================================================
HashTable::~HashTable() {
    // TODO: For each bucket:
    //       - Delete all nodes in the linked list
    // TODO: Delete the buckets array
}

// =============================================================================
// HashTable - Hash Function
// =============================================================================
int HashTable::hash(int key) const {
    // TODO: Implement division method: h(k) = k mod m
    // TODO: Handle negative keys: ((key % numBuckets) + numBuckets) % numBuckets
    return 0;
}

// =============================================================================
// HashTable - Insert - Average O(1)
// =============================================================================
void HashTable::insert(int key, int value) {
    // TODO: Calculate bucket index using hash function
    // TODO: Check if key already exists in the chain
    //       - If yes, update the value (don't create duplicate)
    //       - If no, create new node at head of chain
    // TODO: Increment count if new key
    // TODO: (Bonus) Check load factor and rehash if needed
}

// =============================================================================
// HashTable - Remove - Average O(1)
// =============================================================================
bool HashTable::remove(int key) {
    // TODO: Calculate bucket index
    // TODO: Search for key in the chain
    //       - Keep track of previous node for deletion
    // TODO: If found:
    //       - Update pointers to skip the node
    //       - Delete the node
    //       - Decrement count
    //       - Return true
    // TODO: If not found, return false
    return false;
}

// =============================================================================
// HashTable - Get - Average O(1)
// =============================================================================
int HashTable::get(int key) const {
    // TODO: Calculate bucket index
    // TODO: Search for key in the chain
    // TODO: If found, return the value
    // TODO: If not found, throw runtime_error
    return 0;
}

// =============================================================================
// HashTable - Contains - Average O(1)
// =============================================================================
bool HashTable::contains(int key) const {
    // TODO: Calculate bucket index
    // TODO: Search for key in the chain
    // TODO: Return true if found, false otherwise
    return false;
}

// =============================================================================
// HashTable - Update
// =============================================================================
bool HashTable::update(int key, int newValue) {
    // TODO: Calculate bucket index
    // TODO: Search for key in the chain
    // TODO: If found, update value and return true
    // TODO: If not found, return false
    return false;
}

// =============================================================================
// HashTable - Status Checks
// =============================================================================
bool HashTable::isEmpty() const {
    // TODO: Return true if count is 0
    return true;
}

int HashTable::size() const {
    // TODO: Return count
    return 0;
}

int HashTable::bucketCount() const {
    // TODO: Return numBuckets
    return 0;
}

double HashTable::loadFactor() const {
    // TODO: Return count / numBuckets (as double)
    return 0.0;
}

// =============================================================================
// HashTable - Display
// =============================================================================
void HashTable::display() const {
    // TODO: For each bucket, print index and chain
    // Format:
    // Bucket 0: empty
    // Bucket 1: (10, 100) -> (21, 210)
    // Bucket 2: (22, 220)
    // ...
}

void HashTable::displayStats() const {
    // TODO: Print statistics:
    // - Number of elements
    // - Number of buckets
    // - Load factor
    // - Number of empty buckets
    // - Longest chain length
}

// =============================================================================
// HashTable - Clear
// =============================================================================
void HashTable::clear() {
    // TODO: Delete all nodes in all chains
    // TODO: Reset all bucket pointers to nullptr
    // TODO: Reset count to 0
}

// =============================================================================
// HashTable - Get All Keys
// =============================================================================
vector<int> HashTable::keys() const {
    // TODO: Traverse all buckets and collect all keys
    vector<int> result;
    return result;
}

// =============================================================================
// HashTable - Get All Values
// =============================================================================
vector<int> HashTable::values() const {
    // TODO: Traverse all buckets and collect all values
    vector<int> result;
    return result;
}

// =============================================================================
// HashTable - BONUS: Rehash
// =============================================================================
void HashTable::rehash() {
    // TODO: Called when load factor exceeds threshold (e.g., 0.75)
    // 
    // Algorithm:
    // 1. Store old buckets and count
    // 2. Create new larger bucket array (typically double + find next prime)
    // 3. Reset count to 0
    // 4. Re-insert all elements from old buckets
    // 5. Delete old bucket array
}

// =============================================================================
// StringHashTable - Implementation
// =============================================================================
StringHashTable::StringHashTable(int initialCapacity) {
    // TODO: Similar to int hash table
}

StringHashTable::~StringHashTable() {
    // TODO: Clean up all nodes and buckets
}

int StringHashTable::hash(const string& key) const {
    // TODO: Implement string hash function
    // 
    // Simple approach - sum of ASCII values:
    // int hash = 0;
    // for (char c : key) hash += c;
    // return hash % numBuckets;
    //
    // Better approach - polynomial rolling hash:
    // int hash = 0;
    // int p = 31;  // prime
    // for (char c : key) {
    //     hash = (hash * p + c) % numBuckets;
    // }
    // return hash;
    return 0;
}

void StringHashTable::insert(const string& key, const string& value) {
    // TODO: Similar to int hash table
}

bool StringHashTable::remove(const string& key) {
    // TODO: Similar to int hash table
    return false;
}

string StringHashTable::get(const string& key) const {
    // TODO: Similar to int hash table
    return "";
}

bool StringHashTable::contains(const string& key) const {
    // TODO: Similar to int hash table
    return false;
}

bool StringHashTable::isEmpty() const {
    return count == 0;
}

int StringHashTable::size() const {
    return count;
}

void StringHashTable::display() const {
    // TODO: Display string hash table
}

// =============================================================================
// Main Function - Test your implementation
// =============================================================================
int main() {
    cout << "===== Day 50: Hash Table Basics =====" << endl << endl;
    
    // Create hash table
    HashTable ht(10);
    
    // Test basic operations
    cout << "--- Insert Operations ---" << endl;
    cout << "Inserting (10, 100), (22, 220), (31, 310), (4, 40), (15, 150)" << endl;
    ht.insert(10, 100);
    ht.insert(22, 220);
    ht.insert(31, 310);
    ht.insert(4, 40);
    ht.insert(15, 150);
    
    ht.display();
    cout << endl;
    
    // Test get
    cout << "--- Get Operations ---" << endl;
    cout << "Get key 22: " << ht.get(22) << endl;
    cout << "Get key 10: " << ht.get(10) << endl;
    cout << "Get key 31: " << ht.get(31) << endl;
    cout << endl;
    
    // Test contains
    cout << "--- Contains Check ---" << endl;
    cout << "Contains 31? " << (ht.contains(31) ? "Yes" : "No") << endl;
    cout << "Contains 99? " << (ht.contains(99) ? "Yes" : "No") << endl;
    cout << endl;
    
    // Test update
    cout << "--- Update Operation ---" << endl;
    cout << "Updating key 22 to value 2200" << endl;
    ht.update(22, 2200);
    cout << "Get key 22 after update: " << ht.get(22) << endl;
    cout << endl;
    
    // Test remove
    cout << "--- Remove Operations ---" << endl;
    cout << "Removing key 22" << endl;
    ht.remove(22);
    cout << "Contains 22 after removal? " << (ht.contains(22) ? "Yes" : "No") << endl;
    ht.display();
    cout << endl;
    
    // Test statistics
    cout << "--- Statistics ---" << endl;
    ht.displayStats();
    cout << endl;
    
    // Test collision handling
    cout << "--- Collision Handling Demo ---" << endl;
    HashTable collisionHt(5);  // Small table to force collisions
    cout << "Using table with only 5 buckets" << endl;
    
    // These should collide (5, 10, 15, 20 all mod 5 = 0)
    collisionHt.insert(5, 50);
    collisionHt.insert(10, 100);
    collisionHt.insert(15, 150);
    collisionHt.insert(20, 200);
    collisionHt.insert(6, 60);
    
    cout << "Inserted keys: 5, 10, 15, 20, 6" << endl;
    collisionHt.display();
    cout << endl;
    
    // Test exception handling
    cout << "--- Exception Handling ---" << endl;
    cout << "Attempting to get non-existent key..." << endl;
    try {
        ht.get(999);
    } catch (const runtime_error& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
    
    // Test keys and values
    cout << "--- Keys and Values ---" << endl;
    cout << "All keys: ";
    vector<int> k = ht.keys();
    for (int key : k) cout << key << " ";
    cout << endl;
    
    cout << "All values: ";
    vector<int> v = ht.values();
    for (int val : v) cout << val << " ";
    cout << endl << endl;
    
    // Bonus: String Hash Table
    cout << "--- Bonus: String Hash Table ---" << endl;
    StringHashTable dict(10);
    
    dict.insert("apple", "a fruit");
    dict.insert("banana", "a yellow fruit");
    dict.insert("car", "a vehicle");
    dict.insert("dog", "a pet");
    
    dict.display();
    
    cout << "Get 'apple': " << dict.get("apple") << endl;
    cout << "Contains 'dog'? " << (dict.contains("dog") ? "Yes" : "No") << endl;
    cout << "Contains 'cat'? " << (dict.contains("cat") ? "Yes" : "No") << endl;
    
    cout << "\n--- Real-World Application: Phone Book ---" << endl;
    StringHashTable phoneBook(20);
    
    phoneBook.insert("Alice", "555-1234");
    phoneBook.insert("Bob", "555-5678");
    phoneBook.insert("Charlie", "555-9012");
    phoneBook.insert("Diana", "555-3456");
    
    cout << "Phone book:" << endl;
    phoneBook.display();
    
    cout << "\nLooking up Bob's number: " << phoneBook.get("Bob") << endl;
    
    return 0;
}
