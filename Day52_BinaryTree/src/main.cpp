#include <iostream>
#include "BinaryTree.h"

// Function to build a sample tree for testing
//        10
//       /  \
//      5    15
//     / \     \
//    3   7    20
template <typename T>
void buildSampleTree(BinaryTree<T>& tree) {
    // TODO: Build the sample tree shown above
    // Use insertRoot, insertLeft, insertRight
    
    // YOUR CODE HERE
}

// Test basic tree construction
void testTreeConstruction() {
    std::cout << "=== Test Tree Construction ===" << std::endl;
    
    BinaryTree<int> tree;
    
    // TODO: Test isEmpty on new tree
    std::cout << "Empty tree: " << (tree.isEmpty() ? "yes" : "no") << std::endl;
    
    // TODO: Build the sample tree
    buildSampleTree(tree);
    
    // TODO: Print the tree
    std::cout << "Tree structure:" << std::endl;
    tree.print();
    
    std::cout << std::endl;
}

// Test tree properties
void testTreeProperties() {
    std::cout << "=== Test Tree Properties ===" << std::endl;
    
    BinaryTree<int> tree;
    buildSampleTree(tree);
    
    // TODO: Test and print each property
    // - Height
    // - Size
    // - Leaf count
    // - Sum
    // - Max
    // - Min
    
    std::cout << "Height: " << tree.getHeight() << std::endl;
    std::cout << "Size: " << tree.getSize() << std::endl;
    std::cout << "Leaf count: " << tree.countLeaves() << std::endl;
    // Add more tests...
    
    std::cout << std::endl;
}

// Test search functionality
void testSearch() {
    std::cout << "=== Test Search ===" << std::endl;
    
    BinaryTree<int> tree;
    buildSampleTree(tree);
    
    // TODO: Test contains for values that exist and don't exist
    // TODO: Test findDepth for various nodes
    
    // Example:
    // std::cout << "Contains 7: " << (tree.contains(7) ? "yes" : "no") << std::endl;
    // std::cout << "Contains 100: " << (tree.contains(100) ? "yes" : "no") << std::endl;
    // std::cout << "Depth of 7: " << tree.findDepth(7) << std::endl;
    
    std::cout << std::endl;
}

// Test tree comparison and transformation
void testComparisonAndTransformation() {
    std::cout << "=== Test Comparison and Transformation ===" << std::endl;
    
    // TODO: Create two trees and test isEqual
    BinaryTree<int> tree1;
    BinaryTree<int> tree2;
    
    buildSampleTree(tree1);
    buildSampleTree(tree2);
    
    // std::cout << "tree1 == tree2: " << (tree1.isEqual(tree2) ? "yes" : "no") << std::endl;
    
    // TODO: Test symmetric tree
    // Build a symmetric tree and test isSymmetric()
    //        1
    //       / \
    //      2   2
    //     / \ / \
    //    3  4 4  3
    
    // TODO: Test mirror/invert
    // std::cout << "\nOriginal tree:" << std::endl;
    // tree1.print();
    // std::cout << "\nMirrored tree:" << std::endl;
    // BinaryTree<int> mirrored = tree1.mirror();
    // mirrored.print();
    
    std::cout << std::endl;
}

// Test level-order insertion
void testLevelOrderInsertion() {
    std::cout << "=== Test Level-Order Insertion ===" << std::endl;
    
    BinaryTree<int> tree;
    
    // TODO: Insert values using insertLevelOrder
    // This should fill the tree level by level
    // tree.insertLevelOrder(1);
    // tree.insertLevelOrder(2);
    // tree.insertLevelOrder(3);
    // tree.insertLevelOrder(4);
    // tree.insertLevelOrder(5);
    // tree.insertLevelOrder(6);
    // tree.insertLevelOrder(7);
    
    // Expected result:
    //        1
    //       / \
    //      2   3
    //     / \ / \
    //    4  5 6  7
    
    // tree.print();
    // tree.printLevelOrder();
    
    std::cout << std::endl;
}

// Test with different data types
void testDifferentTypes() {
    std::cout << "=== Test Different Data Types ===" << std::endl;
    
    // TODO: Create a tree with strings
    BinaryTree<std::string> strTree;
    
    // Build a tree of names
    // strTree.insertRoot("Alice");
    // strTree.insertLeft(strTree.getRoot(), "Bob");
    // strTree.insertRight(strTree.getRoot(), "Carol");
    
    // strTree.print();
    // std::cout << "Size: " << strTree.getSize() << std::endl;
    
    // TODO: Create a tree with doubles
    BinaryTree<double> doubleTree;
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 52: Binary Tree Basics" << std::endl;
    std::cout << "==========================" << std::endl << std::endl;
    
    // Run all tests
    testTreeConstruction();
    testTreeProperties();
    testSearch();
    testComparisonAndTransformation();
    testLevelOrderInsertion();
    testDifferentTypes();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
