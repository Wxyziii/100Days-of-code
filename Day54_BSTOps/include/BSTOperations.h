#ifndef BST_OPERATIONS_H
#define BST_OPERATIONS_H

#include <iostream>
#include <vector>
#include <queue>
#include <optional>
#include <functional>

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
// Binary Search Tree with Full Operations
// ============================================================================
template <typename T>
class BST {
private:
    BSTNode<T>* root;
    size_t nodeCount;
    
    // ========== Core Helper Functions ==========
    
    // TODO: Implement recursive insert
    BSTNode<T>* insertHelper(BSTNode<T>* node, const T& value) {
        // YOUR CODE HERE
        return node;
    }
    
    // TODO: Implement recursive search
    BSTNode<T>* searchHelper(BSTNode<T>* node, const T& value) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Find minimum node in subtree
    BSTNode<T>* findMinNode(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // TODO: Find maximum node in subtree
    BSTNode<T>* findMaxNode(BSTNode<T>* node) const {
        // YOUR CODE HERE
        return nullptr;
    }
    
    // ========== DELETION HELPERS ==========
    
    // TODO: Implement recursive delete
    // This is the main deletion algorithm handling all 3 cases:
    // Case 1: Node is a leaf (no children) - just delete it
    // Case 2: Node has one child - replace with that child
    // Case 3: Node has two children - replace with inorder successor
    BSTNode<T>* deleteHelper(BSTNode<T>* node, const T& value) {
        // Base case: empty subtree
        if (node == nullptr) {
            return nullptr;
        }
        
        // Navigate to the node to delete
        if (value < node->data) {
            // YOUR CODE HERE - recurse left
            node->left = deleteHelper(node->left, value);
        } 
        else if (value > node->data) {
            // YOUR CODE HERE - recurse right
            node->right = deleteHelper(node->right, value);
        }
        else {
            // Found the node to delete!
            
            // TODO: Case 1 & 2: Node has 0 or 1 child
            // If no left child, return right child (handles leaf case too)
            // If no right child, return left child
            
            // YOUR CODE HERE
            
            // TODO: Case 3: Node has two children
            // 1. Find the inorder successor (minimum in right subtree)
            // 2. Copy successor's data to this node
            // 3. Delete the successor from right subtree
            
            // YOUR CODE HERE
        }
        
        return node;
    }
    
    // ========== PREDECESSOR/SUCCESSOR HELPERS ==========
    
    // TODO: Find inorder successor of a node with given value
    // Successor = next larger value in BST
    // If right subtree exists: successor is minimum of right subtree
    // Otherwise: successor is the closest ancestor where node is in left subtree
    BSTNode<T>* successorHelper(BSTNode<T>* root, const T& value) const {
        // YOUR CODE HERE
        // Step 1: Find the node
        // Step 2: If right subtree exists, return findMinNode(node->right)
        // Step 3: Otherwise, track ancestors during search
        
        return nullptr;
    }
    
    // TODO: Find inorder predecessor of a node with given value
    // Predecessor = next smaller value in BST
    // If left subtree exists: predecessor is maximum of left subtree
    // Otherwise: predecessor is the closest ancestor where node is in right subtree
    BSTNode<T>* predecessorHelper(BSTNode<T>* root, const T& value) const {
        // YOUR CODE HERE
        
        return nullptr;
    }
    
    // ========== UTILITY HELPERS ==========
    
    void destroyTree(BSTNode<T>* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
    
    BSTNode<T>* copyTree(BSTNode<T>* node) const {
        if (node == nullptr) return nullptr;
        BSTNode<T>* newNode = new BSTNode<T>(node->data);
        newNode->left = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }
    
    void inorderHelper(BSTNode<T>* node, std::vector<T>& result) const {
        if (node == nullptr) return;
        inorderHelper(node->left, result);
        result.push_back(node->data);
        inorderHelper(node->right, result);
    }
    
    // Helper for pretty printing
    void printHelper(BSTNode<T>* node, std::string prefix, bool isLeft) const {
        if (node == nullptr) return;
        std::cout << prefix << (isLeft ? "├── " : "└── ") << node->data << std::endl;
        printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
        printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }
    
    // ========== BUILD FROM SORTED ARRAY ==========
    
    // TODO: Build balanced BST from sorted array
    // Use divide and conquer:
    // 1. Middle element becomes root
    // 2. Left half builds left subtree
    // 3. Right half builds right subtree
    BSTNode<T>* buildFromSortedArray(const std::vector<T>& arr, int start, int end) {
        // YOUR CODE HERE
        // Base case: start > end means empty subtree
        
        // Find middle index
        
        // Create node with middle element
        
        // Recursively build left and right subtrees
        
        return nullptr;
    }
    
public:
    // Constructor
    BST() : root(nullptr), nodeCount(0) {}
    
    // Destructor
    ~BST() { destroyTree(root); }
    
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
    
    // ========== RECURSIVE OPERATIONS ==========
    
    void insert(const T& value) {
        root = insertHelper(root, value);
        ++nodeCount;
    }
    
    bool contains(const T& value) const {
        return searchHelper(root, value) != nullptr;
    }
    
    // TODO: Implement remove
    bool remove(const T& value) {
        if (!contains(value)) return false;
        root = deleteHelper(root, value);
        --nodeCount;
        return true;
    }
    
    // ========== ITERATIVE OPERATIONS ==========
    
    // TODO: Implement iterative insert
    void insertIterative(const T& value) {
        // YOUR CODE HERE
        // Use a loop instead of recursion
        // Track current node and parent
    }
    
    // TODO: Implement iterative search
    bool containsIterative(const T& value) const {
        // YOUR CODE HERE
        // Use a loop to traverse down the tree
        return false;
    }
    
    // ========== MIN/MAX ==========
    
    T findMin() const {
        if (isEmpty()) throw std::runtime_error("Tree is empty");
        return findMinNode(root)->data;
    }
    
    T findMax() const {
        if (isEmpty()) throw std::runtime_error("Tree is empty");
        return findMaxNode(root)->data;
    }
    
    // ========== PREDECESSOR/SUCCESSOR ==========
    
    // TODO: Find successor (next larger value)
    std::optional<T> successor(const T& value) const {
        BSTNode<T>* succ = successorHelper(root, value);
        if (succ == nullptr) return std::nullopt;
        return succ->data;
    }
    
    // TODO: Find predecessor (next smaller value)
    std::optional<T> predecessor(const T& value) const {
        BSTNode<T>* pred = predecessorHelper(root, value);
        if (pred == nullptr) return std::nullopt;
        return pred->data;
    }
    
    // ========== BUILD FROM ARRAY ==========
    
    // Build balanced BST from sorted array
    void buildFromSorted(const std::vector<T>& sortedArray) {
        destroyTree(root);
        root = buildFromSortedArray(sortedArray, 0, sortedArray.size() - 1);
        nodeCount = sortedArray.size();
    }
    
    // ========== UTILITY ==========
    
    bool isEmpty() const { return root == nullptr; }
    size_t size() const { return nodeCount; }
    
    std::vector<T> inorder() const {
        std::vector<T> result;
        inorderHelper(root, result);
        return result;
    }
    
    void print() const {
        if (isEmpty()) {
            std::cout << "(empty tree)" << std::endl;
            return;
        }
        printHelper(root, "", false);
    }
    
    void printInorder() const {
        auto values = inorder();
        for (const auto& v : values) std::cout << v << " ";
        std::cout << std::endl;
    }
    
    // ========== BONUS OPERATIONS ==========
    
    // TODO: Delete all nodes in range [low, high]
    void deleteRange(const T& low, const T& high) {
        // YOUR CODE HERE
        // Hint: Can use inorder traversal to collect values first
    }
    
    // TODO: Get rank of a value (how many elements are smaller)
    int rank(const T& value) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Select kth smallest element (1-indexed)
    std::optional<T> select(int k) const {
        // YOUR CODE HERE
        return std::nullopt;
    }
    
    BSTNode<T>* getRoot() const { return root; }
};

#endif // BST_OPERATIONS_H
