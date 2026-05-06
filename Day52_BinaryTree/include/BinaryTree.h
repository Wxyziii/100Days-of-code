#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <iostream>
#include <queue>
#include <algorithm>
#include <functional>

// ============================================================================
// Tree Node Structure
// ============================================================================
template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    
    // TODO: Implement constructor
    // Initialize data with value, left and right with nullptr
    explicit TreeNode(const T& value) {
        // YOUR CODE HERE
    }
};

// ============================================================================
// Binary Tree Class
// ============================================================================
template <typename T>
class BinaryTree {
private:
    TreeNode<T>* root;
    
    // ========== Private Helper Functions ==========
    
    // TODO: Implement recursive height calculation
    // Height of empty tree is -1
    // Height of a node = 1 + max(height of left, height of right)
    int heightHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return -1;
    }
    
    // TODO: Implement recursive size calculation
    // Size = 1 + size of left subtree + size of right subtree
    int sizeHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Implement recursive leaf counting
    // A leaf has no children (both left and right are nullptr)
    int countLeavesHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Implement recursive sum calculation
    // Sum = node's data + sum of left subtree + sum of right subtree
    T sumHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return T{};
    }
    
    // TODO: Implement recursive maximum finding
    // Compare node's data with max of left and right subtrees
    T maxHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return T{};
    }
    
    // TODO: Implement recursive minimum finding
    T minHelper(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return T{};
    }
    
    // TODO: Implement recursive tree destruction
    // Use post-order: delete children first, then the node
    void destroyTree(TreeNode<T>* node) {
        // YOUR CODE HERE
    }
    
    // TODO: Implement recursive deep copy
    // Create a new node, recursively copy left and right subtrees
    TreeNode<T>* copyTree(TreeNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Implement recursive equality check
    // Two trees are equal if roots are equal and subtrees are equal
    bool isEqualHelper(TreeNode<T>* node1, TreeNode<T>* node2) const {
        // YOUR CODE HERE
        return false;
    }
    
    // TODO: Implement mirror check helper
    // Check if left subtree is mirror of right subtree
    bool isMirrorHelper(TreeNode<T>* left, TreeNode<T>* right) const {
        // YOUR CODE HERE
        return false;
    }
    
    // TODO: Implement recursive depth finder
    // Returns -1 if value not found, otherwise returns depth
    int findDepthHelper(TreeNode<T>* node, const T& value, int currentDepth) const {
        // YOUR CODE HERE
        return -1;
    }
    
    // Helper for pretty printing
    void printHelper(TreeNode<T>* node, std::string prefix, bool isLeft) const {
        if (node == nullptr) return;
        
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << node->data << std::endl;
        
        printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
        printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }
    
public:
    // Constructor
    BinaryTree() : root(nullptr) {}
    
    // Destructor
    ~BinaryTree() {
        destroyTree(root);
    }
    
    // Copy constructor
    BinaryTree(const BinaryTree& other) {
        root = copyTree(other.root);
    }
    
    // Copy assignment operator
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            destroyTree(root);
            root = copyTree(other.root);
        }
        return *this;
    }
    
    // ========== Tree Building Functions ==========
    
    // TODO: Insert root node
    // Only works if tree is empty
    void insertRoot(const T& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Insert left child of a node
    // Only works if node exists and has no left child
    void insertLeft(TreeNode<T>* parent, const T& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Insert right child of a node
    // Only works if node exists and has no right child
    void insertRight(TreeNode<T>* parent, const T& value) {
        // YOUR CODE HERE
    }
    
    // TODO: Level-order insertion (fills level by level, left to right)
    // Uses a queue to find the first node with an empty child slot
    void insertLevelOrder(const T& value) {
        // YOUR CODE HERE
        // Hint: Use BFS to find first available position
    }
    
    // ========== Accessor Functions ==========
    
    TreeNode<T>* getRoot() const { return root; }
    
    bool isEmpty() const { return root == nullptr; }
    
    // ========== Tree Property Functions ==========
    
    int getHeight() const {
        return heightHelper(root);
    }
    
    int getSize() const {
        return sizeHelper(root);
    }
    
    int countLeaves() const {
        return countLeavesHelper(root);
    }
    
    T getSum() const {
        return sumHelper(root);
    }
    
    T getMax() const {
        if (isEmpty()) throw std::runtime_error("Tree is empty");
        return maxHelper(root);
    }
    
    T getMin() const {
        if (isEmpty()) throw std::runtime_error("Tree is empty");
        return minHelper(root);
    }
    
    // ========== Search and Comparison ==========
    
    // TODO: Check if value exists in tree
    bool contains(const T& value) const {
        return findDepthHelper(root, value, 0) != -1;
    }
    
    // Find depth of a value
    int findDepth(const T& value) const {
        return findDepthHelper(root, value, 0);
    }
    
    // Check if two trees are equal
    bool isEqual(const BinaryTree& other) const {
        return isEqualHelper(root, other.root);
    }
    
    // TODO: Check if tree is symmetric (mirror of itself)
    bool isSymmetric() const {
        // YOUR CODE HERE
        // Hint: Check if left subtree is mirror of right subtree
        return false;
    }
    
    // ========== Tree Transformation ==========
    
    // TODO: Create and return a mirrored copy of this tree
    BinaryTree<T> mirror() const {
        BinaryTree<T> mirrored;
        // YOUR CODE HERE
        // Create a mirrored copy where left and right are swapped
        return mirrored;
    }
    
    // TODO: Invert tree in place (swap left and right children recursively)
    void invert() {
        // YOUR CODE HERE
    }
    
    // ========== Display Functions ==========
    
    void print() const {
        if (isEmpty()) {
            std::cout << "(empty tree)" << std::endl;
            return;
        }
        printHelper(root, "", false);
    }
    
    // TODO: Print tree level by level
    void printLevelOrder() const {
        // YOUR CODE HERE
        // Use BFS with a queue
    }
};

#endif // BINARYTREE_H
