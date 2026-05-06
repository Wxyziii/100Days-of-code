#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <list>
#include <string>
#include <optional>
#include <functional>
#include <stdexcept>

// ============================================================================
// Chaining Hash Table - Uses linked lists for collision resolution
// ============================================================================
template <typename K, typename V>
class ChainingHashTable {
private:
    // Each bucket is a list of key-value pairs
    struct Entry {
        K key;
        V value;
        Entry(const K& k, const V& v) : key(k), value(v) {}
    };
    
    std::vector<std::list<Entry>> buckets;
    size_t numElements;
    float maxLoadFactor;
    
    // Hash function - converts key to index
    size_t hash(const K& key) const {
        return std::hash<K>{}(key) % buckets.size();
    }
    
    // TODO: Implement rehash function
    // Called when load factor exceeds threshold
    // 1. Create new buckets vector with double the size
    // 2. Rehash all existing elements into new buckets
    // 3. Replace old buckets with new ones
    void rehash() {
        // YOUR CODE HERE
    }
    
public:
    // Constructor with initial capacity
    explicit ChainingHashTable(size_t initialCapacity = 16, float loadFactor = 0.75f)
        : buckets(initialCapacity), numElements(0), maxLoadFactor(loadFactor) {}
    
    // TODO: Implement insert
    // 1. Calculate hash index
    // 2. Check if key already exists in the bucket's list
    //    - If yes, update the value
    //    - If no, add new entry to the list
    // 3. Increment numElements if new key
    // 4. Check load factor and rehash if needed
    void insert(const K& key, const V& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Implement get
    // 1. Calculate hash index
    // 2. Search through the bucket's list for the key
    // 3. Return the value if found
    // 4. Throw exception or return optional if not found
    std::optional<V> get(const K& key) const {
        // YOUR CODE HERE
        return std::nullopt;
    }
    
    // TODO: Implement remove
    // 1. Calculate hash index
    // 2. Search through the bucket's list for the key
    // 3. Remove the entry if found
    // 4. Decrement numElements
    // Returns true if key was found and removed
    bool remove(const K& key) {
        // YOUR CODE HERE
        return false;
    }
    
    // TODO: Implement contains
    // Returns true if key exists in the table
    bool contains(const K& key) const {
        // YOUR CODE HERE
        return false;
    }
    
    // Get current number of elements
    size_t size() const { return numElements; }
    
    // Check if table is empty
    bool empty() const { return numElements == 0; }
    
    // Get current load factor
    float loadFactor() const {
        return static_cast<float>(numElements) / buckets.size();
    }
    
    // Get bucket count
    size_t bucketCount() const { return buckets.size(); }
    
    // TODO: Implement display for debugging
    // Print each bucket and its contents
    void display() const {
        // YOUR CODE HERE
    }
};


// ============================================================================
// Linear Probing Hash Table - Uses open addressing
// ============================================================================
template <typename K, typename V>
class LinearProbingHashTable {
private:
    enum class SlotStatus { EMPTY, OCCUPIED, DELETED };
    
    struct Slot {
        K key;
        V value;
        SlotStatus status;
        
        Slot() : status(SlotStatus::EMPTY) {}
    };
    
    std::vector<Slot> table;
    size_t numElements;
    float maxLoadFactor;
    
    // Hash function
    size_t hash(const K& key) const {
        return std::hash<K>{}(key) % table.size();
    }
    
    // TODO: Implement findSlot helper
    // Find the slot for a key (for insert or search)
    // Returns index of: existing key, first DELETED slot (for insert), or EMPTY slot
    // Parameter 'forInsert': if true, can return DELETED slots
    size_t findSlot(const K& key, bool forInsert = false) const {
        // YOUR CODE HERE
        // Use linear probing: (hash + i) % size for i = 0, 1, 2, ...
        return 0;
    }
    
    // TODO: Implement rehash for linear probing
    // 1. Create new table with double size
    // 2. Re-insert all OCCUPIED entries (skip DELETED)
    // 3. Replace old table
    void rehash() {
        // YOUR CODE HERE
    }
    
public:
    explicit LinearProbingHashTable(size_t initialCapacity = 16, float loadFactor = 0.7f)
        : table(initialCapacity), numElements(0), maxLoadFactor(loadFactor) {}
    
    // TODO: Implement insert with linear probing
    // 1. Check load factor, rehash if needed
    // 2. Find appropriate slot using linear probing
    // 3. Insert or update key-value pair
    void insert(const K& key, const V& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Implement get with linear probing
    // 1. Start at hash(key)
    // 2. Probe linearly until: key found, or EMPTY slot (not found)
    // 3. Skip over DELETED slots during search
    std::optional<V> get(const K& key) const {
        // YOUR CODE HERE
        return std::nullopt;
    }
    
    // TODO: Implement remove with tombstone
    // 1. Find the key using linear probing
    // 2. Mark slot as DELETED (tombstone), don't actually remove
    // 3. Decrement numElements
    bool remove(const K& key) {
        // YOUR CODE HERE
        return false;
    }
    
    // TODO: Implement contains
    bool contains(const K& key) const {
        // YOUR CODE HERE
        return false;
    }
    
    size_t size() const { return numElements; }
    bool empty() const { return numElements == 0; }
    
    float loadFactor() const {
        return static_cast<float>(numElements) / table.size();
    }
    
    // TODO: Implement display for debugging
    // Show each slot's status and contents
    void display() const {
        // YOUR CODE HERE
    }
    
    // TODO: Implement probe count statistics
    // Count how many probes needed to find a key (for analysis)
    int probeCount(const K& key) const {
        // YOUR CODE HERE
        return 0;
    }
};

#endif // HASHTABLE_H
