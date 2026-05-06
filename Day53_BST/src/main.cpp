#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include "BST.h"

// Test basic BST operations
void testBasicOperations() {
    std::cout << "=== Test Basic BST Operations ===" << std::endl;
    
    BST<int> tree;
    
    // TODO: Test insertion
    // Insert values: 50, 30, 70, 20, 40, 60, 80
    // This creates a balanced BST
    std::cout << "Inserting: 50, 30, 70, 20, 40, 60, 80" << std::endl;
    
    // tree.insert(50);
    // tree.insert(30);
    // tree.insert(70);
    // tree.insert(20);
    // tree.insert(40);
    // tree.insert(60);
    // tree.insert(80);
    
    // Expected tree:
    //        50
    //       /  \
    //      30   70
    //     / \   / \
    //    20 40 60  80
    
    std::cout << "Tree structure:" << std::endl;
    tree.print();
    
    std::cout << "Size: " << tree.size() << std::endl;
    std::cout << "Height: " << tree.height() << std::endl;
    
    std::cout << std::endl;
}

// Test search operations
void testSearch() {
    std::cout << "=== Test Search Operations ===" << std::endl;
    
    BST<int> tree;
    
    // Build tree
    std::vector<int> values = {50, 30, 70, 20, 40, 60, 80};
    for (int v : values) {
        tree.insert(v);
    }
    
    // TODO: Test search for existing values
    std::cout << "Searching for values:" << std::endl;
    
    // Test values that exist
    // std::cout << "Contains 40: " << (tree.contains(40) ? "yes" : "no") << std::endl;
    // std::cout << "Contains 70: " << (tree.contains(70) ? "yes" : "no") << std::endl;
    
    // Test values that don't exist
    // std::cout << "Contains 45: " << (tree.contains(45) ? "yes" : "no") << std::endl;
    // std::cout << "Contains 100: " << (tree.contains(100) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test min/max operations
void testMinMax() {
    std::cout << "=== Test Min/Max Operations ===" << std::endl;
    
    BST<int> tree;
    
    // Build tree
    std::vector<int> values = {50, 30, 70, 20, 40, 60, 80, 10, 90};
    for (int v : values) {
        tree.insert(v);
    }
    
    tree.print();
    
    // TODO: Test findMin and findMax
    // std::cout << "Minimum: " << tree.findMin() << std::endl;  // Expected: 10
    // std::cout << "Maximum: " << tree.findMax() << std::endl;  // Expected: 90
    
    std::cout << std::endl;
}

// Test inorder traversal (should be sorted)
void testInorderTraversal() {
    std::cout << "=== Test Inorder Traversal ===" << std::endl;
    
    BST<int> tree;
    
    // Insert in random order
    std::vector<int> values = {50, 30, 70, 20, 40, 60, 80};
    std::cout << "Insertion order: ";
    for (int v : values) {
        std::cout << v << " ";
        tree.insert(v);
    }
    std::cout << std::endl;
    
    // TODO: Print inorder (should be sorted)
    std::cout << "Inorder traversal: ";
    tree.printInorder();  // Expected: 20 30 40 50 60 70 80
    
    std::cout << std::endl;
}

// Test BST property validation
void testValidation() {
    std::cout << "=== Test BST Validation ===" << std::endl;
    
    BST<int> tree;
    
    // Build valid BST
    std::vector<int> values = {50, 30, 70, 20, 40, 60, 80};
    for (int v : values) {
        tree.insert(v);
    }
    
    // TODO: Test isValidBST
    // std::cout << "Is valid BST: " << (tree.isValidBST() ? "yes" : "no") << std::endl;
    
    // Note: With our implementation, the tree should always be valid
    // because we only use insert() which maintains BST property
    
    std::cout << std::endl;
}

// Test with skewed data (worst case)
void testSkewedTree() {
    std::cout << "=== Test Skewed Tree (Worst Case) ===" << std::endl;
    
    BST<int> tree;
    
    // Insert sorted data - creates a skewed tree
    std::cout << "Inserting sorted data: 10, 20, 30, 40, 50" << std::endl;
    
    // tree.insert(10);
    // tree.insert(20);
    // tree.insert(30);
    // tree.insert(40);
    // tree.insert(50);
    
    // Expected tree (skewed right):
    // 10
    //   \
    //    20
    //      \
    //       30
    //         \
    //          40
    //            \
    //             50
    
    tree.print();
    std::cout << "Height: " << tree.height() << std::endl;  // Height = n-1 (worst case!)
    
    std::cout << std::endl;
}

// Test with random data
void testRandomData() {
    std::cout << "=== Test with Random Data ===" << std::endl;
    
    BST<int> tree;
    
    // Generate random values
    std::vector<int> values;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);
    
    std::cout << "Inserting 10 random values: ";
    for (int i = 0; i < 10; ++i) {
        int val = dis(gen);
        std::cout << val << " ";
        tree.insert(val);
    }
    std::cout << std::endl;
    
    tree.print();
    std::cout << "Size: " << tree.size() << std::endl;
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Inorder: ";
    tree.printInorder();
    
    std::cout << std::endl;
}

// Test with different data types
void testDifferentTypes() {
    std::cout << "=== Test Different Data Types ===" << std::endl;
    
    // Test with strings
    BST<std::string> strTree;
    
    // strTree.insert("mango");
    // strTree.insert("apple");
    // strTree.insert("orange");
    // strTree.insert("banana");
    // strTree.insert("pear");
    
    // std::cout << "String BST:" << std::endl;
    // strTree.print();
    // std::cout << "Inorder: ";
    // strTree.printInorder();  // Should be alphabetical
    
    // Test with doubles
    BST<double> doubleTree;
    
    // doubleTree.insert(3.14);
    // doubleTree.insert(2.71);
    // doubleTree.insert(1.41);
    // doubleTree.insert(1.73);
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 53: Binary Search Tree" << std::endl;
    std::cout << "==========================" << std::endl << std::endl;
    
    testBasicOperations();
    testSearch();
    testMinMax();
    testInorderTraversal();
    testValidation();
    testSkewedTree();
    testRandomData();
    testDifferentTypes();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
