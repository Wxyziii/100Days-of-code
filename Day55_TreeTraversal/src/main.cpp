#include <iostream>
#include <vector>
#include "TreeTraversal.h"

// Helper to build a sample tree
//        1
//       / \
//      2   3
//     / \   \
//    4   5   6
BinaryTree<int> buildSampleTree() {
    BinaryTree<int> tree;
    tree.insertRoot(1);
    tree.insertLeft(tree.getRoot(), 2);
    tree.insertRight(tree.getRoot(), 3);
    tree.insertLeft(tree.getRoot()->left, 4);
    tree.insertRight(tree.getRoot()->left, 5);
    tree.insertRight(tree.getRoot()->right, 6);
    return tree;
}

// Helper to print a vector
template <typename T>
void printVector(const std::vector<T>& vec, const std::string& label) {
    std::cout << label << ": ";
    for (const auto& val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

// Test all four recursive traversals
void testRecursiveTraversals() {
    std::cout << "=== Test Recursive Traversals ===" << std::endl;
    
    BinaryTree<int> tree = buildSampleTree();
    
    std::cout << "Tree structure:" << std::endl;
    tree.print();
    std::cout << std::endl;
    
    // TODO: Test each traversal
    // Expected results for tree:
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    
    printVector(tree.inorder(), "Inorder (L-N-R)");      // Expected: 4 2 5 1 3 6
    printVector(tree.preorder(), "Preorder (N-L-R)");    // Expected: 1 2 4 5 3 6
    printVector(tree.postorder(), "Postorder (L-R-N)");  // Expected: 4 5 2 6 3 1
    printVector(tree.levelOrder(), "Level-order (BFS)"); // Expected: 1 2 3 4 5 6
    
    std::cout << std::endl;
}

// Test iterative traversals
void testIterativeTraversals() {
    std::cout << "=== Test Iterative Traversals ===" << std::endl;
    
    BinaryTree<int> tree = buildSampleTree();
    
    tree.print();
    std::cout << std::endl;
    
    // TODO: Test iterative versions and compare with recursive
    std::cout << "Comparing recursive vs iterative:" << std::endl;
    
    printVector(tree.inorder(), "Inorder (recursive)");
    printVector(tree.inorderIterative(), "Inorder (iterative)");
    
    std::cout << std::endl;
    
    printVector(tree.preorder(), "Preorder (recursive)");
    printVector(tree.preorderIterative(), "Preorder (iterative)");
    
    std::cout << std::endl;
    
    printVector(tree.postorder(), "Postorder (recursive)");
    printVector(tree.postorderIterative(), "Postorder (iterative)");
    
    std::cout << std::endl;
}

// Test level-order variations
void testLevelOrderVariations() {
    std::cout << "=== Test Level-Order Variations ===" << std::endl;
    
    BinaryTree<int> tree = buildSampleTree();
    
    tree.print();
    std::cout << std::endl;
    
    // Standard level order
    printVector(tree.levelOrder(), "Level-order");
    
    // Level by level
    std::cout << "\nLevel by level:" << std::endl;
    tree.printLevels();
    
    // Reverse level order
    printVector(tree.reverseLevelOrder(), "Reverse level-order");
    
    // Zigzag level order
    printVector(tree.zigzagLevelOrder(), "Zigzag level-order");
    
    std::cout << std::endl;
}

// Test with BST (inorder should be sorted)
void testWithBST() {
    std::cout << "=== Test Traversals with BST ===" << std::endl;
    
    // Build a BST
    //        50
    //       /  \
    //      30   70
    //     / \   / \
    //    20 40 60  80
    
    BinaryTree<int> bst;
    bst.insertRoot(50);
    bst.insertLeft(bst.getRoot(), 30);
    bst.insertRight(bst.getRoot(), 70);
    bst.insertLeft(bst.getRoot()->left, 20);
    bst.insertRight(bst.getRoot()->left, 40);
    bst.insertLeft(bst.getRoot()->right, 60);
    bst.insertRight(bst.getRoot()->right, 80);
    
    bst.print();
    std::cout << std::endl;
    
    // Inorder of BST should be sorted!
    printVector(bst.inorder(), "Inorder (should be sorted)");
    
    // Other traversals
    printVector(bst.preorder(), "Preorder");
    printVector(bst.postorder(), "Postorder");
    printVector(bst.levelOrder(), "Level-order");
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    // Empty tree
    BinaryTree<int> emptyTree;
    std::cout << "Empty tree traversals:" << std::endl;
    printVector(emptyTree.inorder(), "Inorder");
    printVector(emptyTree.preorder(), "Preorder");
    printVector(emptyTree.postorder(), "Postorder");
    printVector(emptyTree.levelOrder(), "Level-order");
    
    // Single node
    BinaryTree<int> singleNode;
    singleNode.insertRoot(42);
    std::cout << "\nSingle node tree:" << std::endl;
    printVector(singleNode.inorder(), "Inorder");
    printVector(singleNode.levelOrder(), "Level-order");
    
    // Linear tree (like linked list)
    BinaryTree<int> linearTree;
    linearTree.insertRoot(1);
    linearTree.insertRight(linearTree.getRoot(), 2);
    linearTree.insertRight(linearTree.getRoot()->right, 3);
    linearTree.insertRight(linearTree.getRoot()->right->right, 4);
    
    std::cout << "\nLinear tree (right-skewed):" << std::endl;
    linearTree.print();
    printVector(linearTree.inorder(), "Inorder");
    printVector(linearTree.preorder(), "Preorder");
    
    std::cout << std::endl;
}

// Test tree properties using traversals
void testTreeProperties() {
    std::cout << "=== Test Tree Properties ===" << std::endl;
    
    BinaryTree<int> tree = buildSampleTree();
    
    tree.print();
    std::cout << std::endl;
    
    std::cout << "Height: " << tree.height() << std::endl;
    std::cout << "Size: " << tree.size() << std::endl;
    std::cout << "Leaf count: " << tree.countLeaves() << std::endl;
    
    printVector(tree.getLeaves(), "Leaf nodes");
    printVector(tree.getLeftBoundary(), "Left boundary");
    
    std::cout << std::endl;
}

// Test with different data types
void testDifferentTypes() {
    std::cout << "=== Test Different Data Types ===" << std::endl;
    
    // String tree
    BinaryTree<std::string> strTree;
    strTree.insertRoot("root");
    strTree.insertLeft(strTree.getRoot(), "left");
    strTree.insertRight(strTree.getRoot(), "right");
    strTree.insertLeft(strTree.getRoot()->left, "ll");
    strTree.insertRight(strTree.getRoot()->left, "lr");
    
    strTree.print();
    printVector(strTree.inorder(), "Inorder");
    printVector(strTree.levelOrder(), "Level-order");
    
    // Character tree for expression: (a + b) * c
    //        *
    //       / \
    //      +   c
    //     / \
    //    a   b
    
    BinaryTree<char> exprTree;
    exprTree.insertRoot('*');
    exprTree.insertLeft(exprTree.getRoot(), '+');
    exprTree.insertRight(exprTree.getRoot(), 'c');
    exprTree.insertLeft(exprTree.getRoot()->left, 'a');
    exprTree.insertRight(exprTree.getRoot()->left, 'b');
    
    std::cout << "\nExpression tree for (a + b) * c:" << std::endl;
    exprTree.print();
    printVector(exprTree.inorder(), "Inorder (infix)");    // a + b * c (need parens)
    printVector(exprTree.preorder(), "Preorder (prefix)");  // * + a b c
    printVector(exprTree.postorder(), "Postorder (postfix)"); // a b + c *
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 55: Tree Traversals" << std::endl;
    std::cout << "=======================" << std::endl << std::endl;
    
    testRecursiveTraversals();
    testIterativeTraversals();
    testLevelOrderVariations();
    testWithBST();
    testEdgeCases();
    testTreeProperties();
    testDifferentTypes();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
