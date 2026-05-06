#include <iostream>
#include <vector>
#include "AVLTree.h"

// Helper to print a vector
template <typename T>
void printVector(const std::vector<T>& vec, const std::string& label) {
    std::cout << label << ": ";
    for (const auto& val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

// Test basic insertion (no rotations needed)
void testBasicInsertion() {
    std::cout << "=== Test Basic Insertion (No Rotations) ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert in order that creates balanced tree naturally
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    
    std::cout << "After inserting 50, 30, 70:" << std::endl;
    tree.print();
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    std::cout << "Rotations: " << tree.getRotationCount() << std::endl;
    
    std::cout << std::endl;
}

// Test LL case (Right rotation)
void testLLCase() {
    std::cout << "=== Test LL Case (Right Rotation) ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert in decreasing order to trigger LL case
    std::cout << "Inserting: 30" << std::endl;
    tree.insert(30);
    tree.print();
    
    std::cout << "\nInserting: 20" << std::endl;
    tree.insert(20);
    tree.print();
    
    std::cout << "\nInserting: 10 (triggers LL rotation)" << std::endl;
    tree.insert(10);
    tree.print();
    
    // Expected after rotation:
    //     20
    //    /  \
    //   10   30
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    std::cout << "Rotations: " << tree.getRotationCount() << std::endl;
    
    std::cout << std::endl;
}

// Test RR case (Left rotation)
void testRRCase() {
    std::cout << "=== Test RR Case (Left Rotation) ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert in increasing order to trigger RR case
    std::cout << "Inserting: 10" << std::endl;
    tree.insert(10);
    tree.print();
    
    std::cout << "\nInserting: 20" << std::endl;
    tree.insert(20);
    tree.print();
    
    std::cout << "\nInserting: 30 (triggers RR rotation)" << std::endl;
    tree.insert(30);
    tree.print();
    
    // Expected after rotation:
    //     20
    //    /  \
    //   10   30
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    std::cout << "Rotations: " << tree.getRotationCount() << std::endl;
    
    std::cout << std::endl;
}

// Test LR case (Left-Right double rotation)
void testLRCase() {
    std::cout << "=== Test LR Case (Left-Right Rotation) ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert to trigger LR case
    std::cout << "Inserting: 30" << std::endl;
    tree.insert(30);
    tree.print();
    
    std::cout << "\nInserting: 10" << std::endl;
    tree.insert(10);
    tree.print();
    
    std::cout << "\nInserting: 20 (triggers LR rotation)" << std::endl;
    tree.insert(20);
    tree.print();
    
    // Expected after double rotation:
    //     20
    //    /  \
    //   10   30
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    std::cout << "Rotations: " << tree.getRotationCount() << std::endl;
    
    std::cout << std::endl;
}

// Test RL case (Right-Left double rotation)
void testRLCase() {
    std::cout << "=== Test RL Case (Right-Left Rotation) ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert to trigger RL case
    std::cout << "Inserting: 10" << std::endl;
    tree.insert(10);
    tree.print();
    
    std::cout << "\nInserting: 30" << std::endl;
    tree.insert(30);
    tree.print();
    
    std::cout << "\nInserting: 20 (triggers RL rotation)" << std::endl;
    tree.insert(20);
    tree.print();
    
    // Expected after double rotation:
    //     20
    //    /  \
    //   10   30
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    std::cout << "Rotations: " << tree.getRotationCount() << std::endl;
    
    std::cout << std::endl;
}

// Test multiple insertions with various rotations
void testMultipleInsertions() {
    std::cout << "=== Test Multiple Insertions ===" << std::endl;
    
    AVLTree<int> tree;
    
    std::vector<int> values = {50, 25, 75, 10, 30, 60, 80, 5, 15, 27, 55, 90};
    
    for (int val : values) {
        std::cout << "Inserting " << val << "..." << std::endl;
        tree.insert(val);
    }
    
    std::cout << "\nFinal tree:" << std::endl;
    tree.print();
    
    std::cout << "\nInorder (should be sorted): ";
    tree.printInorder();
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Size: " << tree.size() << std::endl;
    std::cout << "Total rotations: " << tree.getRotationCount() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Compare AVL vs regular BST with sorted input
void compareWithBST() {
    std::cout << "=== Compare AVL vs BST with Sorted Input ===" << std::endl;
    
    // Inserting 1-10 in order
    std::cout << "Inserting 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 in order" << std::endl;
    
    AVLTree<int> avl;
    for (int i = 1; i <= 10; ++i) {
        avl.insert(i);
    }
    
    std::cout << "\nAVL Tree:" << std::endl;
    avl.print();
    std::cout << "Height: " << avl.height() << std::endl;
    std::cout << "Rotations needed: " << avl.getRotationCount() << std::endl;
    
    std::cout << "\nWithout AVL balancing, a regular BST would be:" << std::endl;
    std::cout << "1" << std::endl;
    std::cout << " \\" << std::endl;
    std::cout << "  2" << std::endl;
    std::cout << "   \\" << std::endl;
    std::cout << "    3" << std::endl;
    std::cout << "     \\" << std::endl;
    std::cout << "      ... (height = 9!)" << std::endl;
    
    std::cout << "\nAVL height: " << avl.height() << " vs BST height: 9" << std::endl;
    
    std::cout << std::endl;
}

// Test search operations
void testSearch() {
    std::cout << "=== Test Search Operations ===" << std::endl;
    
    AVLTree<int> tree;
    std::vector<int> values = {50, 25, 75, 10, 30, 60, 80};
    
    for (int val : values) {
        tree.insert(val);
    }
    
    tree.print();
    
    // Test search
    std::cout << "\nSearch tests:" << std::endl;
    std::cout << "Contains 30: " << (tree.contains(30) ? "yes" : "no") << std::endl;
    std::cout << "Contains 60: " << (tree.contains(60) ? "yes" : "no") << std::endl;
    std::cout << "Contains 45: " << (tree.contains(45) ? "yes" : "no") << std::endl;
    std::cout << "Contains 100: " << (tree.contains(100) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    // Empty tree
    AVLTree<int> empty;
    std::cout << "Empty tree:" << std::endl;
    empty.print();
    std::cout << "Height: " << empty.height() << std::endl;
    std::cout << "Is valid AVL: " << (empty.isValidAVL() ? "yes" : "no") << std::endl;
    
    // Single node
    AVLTree<int> single;
    single.insert(42);
    std::cout << "\nSingle node:" << std::endl;
    single.print();
    std::cout << "Height: " << single.height() << std::endl;
    
    // Duplicate insertion
    AVLTree<int> dups;
    dups.insert(10);
    dups.insert(10);
    dups.insert(10);
    std::cout << "\nAfter inserting 10 three times:" << std::endl;
    dups.print();
    std::cout << "Size: " << dups.size() << std::endl;  // Should be 1 or 3 depending on policy
    
    std::cout << std::endl;
}

// Stress test with many insertions
void stressTest() {
    std::cout << "=== Stress Test ===" << std::endl;
    
    AVLTree<int> tree;
    
    // Insert 100 values in order (worst case for regular BST)
    for (int i = 1; i <= 100; ++i) {
        tree.insert(i);
    }
    
    std::cout << "Inserted 1 to 100 in order" << std::endl;
    std::cout << "Height: " << tree.height() << " (expected ~7 for log2(100))" << std::endl;
    std::cout << "Size: " << tree.size() << std::endl;
    std::cout << "Total rotations: " << tree.getRotationCount() << std::endl;
    std::cout << "Is valid AVL: " << (tree.isValidAVL() ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 56: AVL Tree Concepts" << std::endl;
    std::cout << "=========================" << std::endl << std::endl;
    
    testBasicInsertion();
    testLLCase();
    testRRCase();
    testLRCase();
    testRLCase();
    testMultipleInsertions();
    compareWithBST();
    testSearch();
    testEdgeCases();
    stressTest();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
