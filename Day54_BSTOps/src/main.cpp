#include <iostream>
#include <vector>
#include <cassert>
#include "BSTOperations.h"

// Helper to build a standard test tree
//        50
//       /  \
//      30   70
//     / \   / \
//    20 40 60  80
BST<int> buildTestTree() {
    BST<int> tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    return tree;
}

// Test deletion of leaf node (Case 1)
void testDeleteLeaf() {
    std::cout << "=== Test Delete Leaf Node (Case 1) ===" << std::endl;
    
    BST<int> tree = buildTestTree();
    
    std::cout << "Before deletion:" << std::endl;
    tree.print();
    
    // TODO: Delete a leaf node (e.g., 20, 40, 60, or 80)
    std::cout << "\nDeleting 20 (leaf)..." << std::endl;
    // tree.remove(20);
    
    std::cout << "After deletion:" << std::endl;
    tree.print();
    
    // Verify
    // std::cout << "Contains 20: " << (tree.contains(20) ? "yes" : "no") << std::endl;
    // std::cout << "Size: " << tree.size() << std::endl;
    
    std::cout << std::endl;
}

// Test deletion of node with one child (Case 2)
void testDeleteOneChild() {
    std::cout << "=== Test Delete Node with One Child (Case 2) ===" << std::endl;
    
    BST<int> tree;
    // Build a tree with a node that has only one child
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    // 30 has only left child (20)
    
    std::cout << "Before deletion:" << std::endl;
    tree.print();
    
    std::cout << "\nDeleting 30 (has one child: 20)..." << std::endl;
    // tree.remove(30);
    
    std::cout << "After deletion:" << std::endl;
    tree.print();
    
    std::cout << std::endl;
}

// Test deletion of node with two children (Case 3)
void testDeleteTwoChildren() {
    std::cout << "=== Test Delete Node with Two Children (Case 3) ===" << std::endl;
    
    BST<int> tree = buildTestTree();
    
    std::cout << "Before deletion:" << std::endl;
    tree.print();
    
    // TODO: Delete a node with two children
    std::cout << "\nDeleting 30 (has two children: 20 and 40)..." << std::endl;
    // tree.remove(30);
    // Inorder successor of 30 is 40, so 40 replaces 30
    
    std::cout << "After deletion:" << std::endl;
    tree.print();
    
    std::cout << "\nDeleting root 50 (has two children)..." << std::endl;
    // tree.remove(50);
    // Inorder successor of 50 is 60, so 60 replaces 50
    
    std::cout << "After deletion:" << std::endl;
    tree.print();
    
    std::cout << std::endl;
}

// Test multiple deletions
void testMultipleDeletions() {
    std::cout << "=== Test Multiple Deletions ===" << std::endl;
    
    BST<int> tree = buildTestTree();
    
    std::cout << "Initial tree:" << std::endl;
    tree.print();
    std::cout << "Inorder: ";
    tree.printInorder();
    
    // Delete several nodes
    std::vector<int> toDelete = {20, 70, 50};
    
    for (int val : toDelete) {
        std::cout << "\nDeleting " << val << "..." << std::endl;
        // tree.remove(val);
        tree.print();
        std::cout << "Inorder: ";
        tree.printInorder();
    }
    
    std::cout << std::endl;
}

// Test predecessor and successor
void testPredecessorSuccessor() {
    std::cout << "=== Test Predecessor and Successor ===" << std::endl;
    
    BST<int> tree = buildTestTree();
    //        50
    //       /  \
    //      30   70
    //     / \   / \
    //    20 40 60  80
    
    tree.print();
    
    // TODO: Test successor
    // std::cout << "\nSuccessor tests:" << std::endl;
    // auto succ50 = tree.successor(50);
    // std::cout << "Successor of 50: " << (succ50 ? std::to_string(*succ50) : "none") << std::endl;  // 60
    
    // auto succ40 = tree.successor(40);
    // std::cout << "Successor of 40: " << (succ40 ? std::to_string(*succ40) : "none") << std::endl;  // 50
    
    // auto succ80 = tree.successor(80);
    // std::cout << "Successor of 80: " << (succ80 ? std::to_string(*succ80) : "none") << std::endl;  // none
    
    // TODO: Test predecessor
    // std::cout << "\nPredecessor tests:" << std::endl;
    // auto pred50 = tree.predecessor(50);
    // std::cout << "Predecessor of 50: " << (pred50 ? std::to_string(*pred50) : "none") << std::endl;  // 40
    
    // auto pred60 = tree.predecessor(60);
    // std::cout << "Predecessor of 60: " << (pred60 ? std::to_string(*pred60) : "none") << std::endl;  // 50
    
    // auto pred20 = tree.predecessor(20);
    // std::cout << "Predecessor of 20: " << (pred20 ? std::to_string(*pred20) : "none") << std::endl;  // none
    
    std::cout << std::endl;
}

// Test iterative operations
void testIterativeOperations() {
    std::cout << "=== Test Iterative Operations ===" << std::endl;
    
    BST<int> tree;
    
    // TODO: Test iterative insert
    std::cout << "Iterative insert: 50, 30, 70, 20, 40" << std::endl;
    // tree.insertIterative(50);
    // tree.insertIterative(30);
    // tree.insertIterative(70);
    // tree.insertIterative(20);
    // tree.insertIterative(40);
    
    // tree.print();
    
    // TODO: Test iterative search
    // std::cout << "\nIterative search:" << std::endl;
    // std::cout << "Contains 30: " << (tree.containsIterative(30) ? "yes" : "no") << std::endl;
    // std::cout << "Contains 35: " << (tree.containsIterative(35) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test building BST from sorted array
void testBuildFromSorted() {
    std::cout << "=== Test Build from Sorted Array ===" << std::endl;
    
    std::vector<int> sorted = {10, 20, 30, 40, 50, 60, 70};
    
    std::cout << "Sorted array: ";
    for (int v : sorted) std::cout << v << " ";
    std::cout << std::endl;
    
    BST<int> tree;
    // tree.buildFromSorted(sorted);
    
    // Expected balanced tree:
    //        40
    //       /  \
    //      20   60
    //     / \   / \
    //    10 30 50  70
    
    std::cout << "\nBalanced BST from sorted array:" << std::endl;
    tree.print();
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    BST<int> tree;
    
    // Delete from empty tree
    std::cout << "Delete from empty tree: " << (tree.remove(10) ? "success" : "failed") << std::endl;
    
    // Single node tree
    tree.insert(50);
    std::cout << "\nSingle node tree:" << std::endl;
    tree.print();
    
    // tree.remove(50);
    std::cout << "After deleting only node:" << std::endl;
    tree.print();
    
    // Delete non-existent value
    tree.insert(30);
    std::cout << "\nDelete non-existent value 100: " << (tree.remove(100) ? "success" : "failed") << std::endl;
    
    std::cout << std::endl;
}

// Comprehensive deletion test
void testComprehensiveDeletion() {
    std::cout << "=== Comprehensive Deletion Test ===" << std::endl;
    
    BST<int> tree = buildTestTree();
    
    std::cout << "Starting tree:" << std::endl;
    tree.print();
    
    // Delete all nodes one by one
    std::vector<int> deleteOrder = {30, 70, 20, 80, 40, 60, 50};
    
    for (int val : deleteOrder) {
        std::cout << "\n--- Deleting " << val << " ---" << std::endl;
        // bool result = tree.remove(val);
        // std::cout << "Success: " << (result ? "yes" : "no") << std::endl;
        // std::cout << "Tree:" << std::endl;
        tree.print();
        // std::cout << "Size: " << tree.size() << std::endl;
    }
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 54: BST Operations" << std::endl;
    std::cout << "======================" << std::endl << std::endl;
    
    testDeleteLeaf();
    testDeleteOneChild();
    testDeleteTwoChildren();
    testMultipleDeletions();
    testPredecessorSuccessor();
    testIterativeOperations();
    testBuildFromSorted();
    testEdgeCases();
    testComprehensiveDeletion();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
