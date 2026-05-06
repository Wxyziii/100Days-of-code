#ifndef BST_H
#define BST_H

#include <iostream>
#include <functional>
#include <limits>
#include <queue>

// ============================================================================
// BST Node Structure
// ============================================================================
template <typename T>
struct BSTNode {
    T data;
    BSTNode* left;
    BSTNode* right;
    
    explicit BSTNode(const T& value) 
        : data(value), left(nullptr), right(nullptr) {}
};

// ============================================================================
// Binary Search Tree Class
// ============================================================================
template <typename T>
class BST {
private:
    BSTNode<T>* root;
    size_t nodeCount;
    
    // ========== Private Helper Functions ==========
    
    // TODO: Implement recursive insert
    // If node is null, create new node with value
    // If value < node->data, go left
    // If value > node->data, go right
    // Return the node (important for linking)
    BSTNode<T>* insertHelper(BSTNode<T>* node, const T& value) {
        // YOUR CODE HERE
        // Base case: null node means we found insertion point
        
        // Recursive case: compare and go left or right
        
        return node;
    }
    
    // TODO: Implement recursive search
    // Return pointer to node if found, nullptr otherwise
    BSTNode<T>* searchHelper(BSTNode<T>* node, const T& value) const {
        // YOUR CODE HERE
        // Base case: null (not found) or found
        
        // Recursive case: go left or right based on comparison
        
        return nullptr;
    }
    
    // TODO: Implement find minimum node
    // Keep going left until no more left child
    BSTNode<T>* findMinNode(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Implement find maximum node
    // Keep going right until no more right child
    BSTNode<T>* findMaxNode(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Implement inorder traversal helper
    // Left -> Node -> Right
    void inorderHelper(BSTNode<T>* node, std::function<void(const T&)> visit) const {
        // YOUR CODE HERE
    }
    
    // TODO: Implement preorder traversal helper
    // Node -> Left -> Right
    void preorderHelper(BSTNode<T>* node, std::function<void(const T&)> visit) const {
        // YOUR CODE HERE
    }
    
    // TODO: Implement postorder traversal helper
    // Left -> Right -> Node
    void postorderHelper(BSTNode<T>* node, std::function<void(const T&)> visit) const {
        // YOUR CODE HERE
    }
    
    // TODO: Implement BST validation helper
    // Check if all values are within valid range
    // For left subtree: max becomes current node's value
    // For right subtree: min becomes current node's value
    bool isValidBSTHelper(BSTNode<T>* node, const T* minVal, const T* maxVal) const {
        // YOUR CODE HERE
        // Base case: empty tree is valid
        
        // Check current node against bounds
        
        // Recursively check subtrees with updated bounds
        
        return true;
    }
    
    // TODO: Implement tree destruction (post-order deletion)
    void destroyTree(BSTNode<T>* node) {
        // YOUR CODE HERE
    }
    
    // TODO: Implement deep copy helper
    BSTNode<T>* copyTree(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Implement height calculation
    int heightHelper(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return -1;
    }
    
    // Helper for pretty printing
    void printHelper(BSTNode<T>* node, std::string prefix, bool isLeft) const {
        if (node == nullptr) return;
        
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << node->data << std::endl;
        
        printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
        printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }
    
public:
    // Constructor
    BST() : root(nullptr), nodeCount(0) {}
    
    // Destructor
    ~BST() {
        destroyTree(root);
    }
    
    // Copy constructor
    BST(const BST& other) : nodeCount(other.nodeCount) {
        root = copyTree(other.root);
    }
    
    // Copy assignment
    BST& operator=(const BST& other) {
        if (this != &other) {
            destroyTree(root);
            root = copyTree(other.root);
            nodeCount = other.nodeCount;
        }
        return *this;
    }
    
    // ========== Core BST Operations ==========
    
    // TODO: Insert a value into the BST
    void insert(const T& value) {
        // YOUR CODE HERE
        // Call insertHelper and update root
        // Increment nodeCount
    }
    
    // TODO: Search for a value
    // Returns true if found, false otherwise
    bool contains(const T& value) const {
        return searchHelper(root, value) != nullptr;
    }
    
    // TODO: Get pointer to node with value (for advanced operations)
    BSTNode<T>* search(const T& value) const {
        return searchHelper(root, value);
    }
    
    // TODO: Find minimum value
    T findMin() const {
        if (isEmpty()) {
            throw std::runtime_error("Tree is empty");
        }
        // YOUR CODE HERE
        return T{};
    }
    
    // TODO: Find maximum value
    T findMax() const {
        if (isEmpty()) {
            throw std::runtime_error("Tree is empty");
        }
        // YOUR CODE HERE
        return T{};
    }
    
    // ========== Tree Properties ==========
    
    bool isEmpty() const { return root == nullptr; }
    
    size_t size() const { return nodeCount; }
    
    int height() const { return heightHelper(root); }
    
    // TODO: Validate that tree satisfies BST property
    bool isValidBST() const {
        return isValidBSTHelper(root, nullptr, nullptr);
    }
    
    // ========== Traversals ==========
    
    // Inorder traversal (produces sorted output for BST)
    void inorder(std::function<void(const T&)> visit) const {
        inorderHelper(root, visit);
    }
    
    // Preorder traversal
    void preorder(std::function<void(const T&)> visit) const {
        preorderHelper(root, visit);
    }
    
    // Postorder traversal
    void postorder(std::function<void(const T&)> visit) const {
        postorderHelper(root, visit);
    }
    
    // Print inorder (sorted)
    void printInorder() const {
        inorder([](const T& val) { std::cout << val << " "; });
        std::cout << std::endl;
    }
    
    // ========== Display ==========
    
    void print() const {
        if (isEmpty()) {
            std::cout << "(empty tree)" << std::endl;
            return;
        }
        printHelper(root, "", false);
    }
    
    // ========== Bonus Operations ==========
    
    // TODO: Count nodes in range [low, high]
    int countInRange(const T& low, const T& high) const {
        // YOUR CODE HERE
        // Hint: Use BST property to prune search
        return 0;
    }
    
    // TODO: Find floor (largest value <= key)
    // Returns pointer to node, nullptr if no floor exists
    BSTNode<T>* floor(const T& key) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Find ceiling (smallest value >= key)
    // Returns pointer to node, nullptr if no ceiling exists
    BSTNode<T>* ceiling(const T& key) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // Get root for external access (testing purposes)
    BSTNode<T>* getRoot() const { return root; }
};

#endif // BST_H
