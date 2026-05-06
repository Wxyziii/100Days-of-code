#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#include <functional>

// ============================================================================
// AVL Node Structure - Includes height for balance tracking
// ============================================================================
template <typename T>
struct AVLNode {
    T data;
    AVLNode* left;
    AVLNode* right;
    int height;  // Height of this node (leaf = 0)
    
    explicit AVLNode(const T& value) 
        : data(value), left(nullptr), right(nullptr), height(0) {}
};

// ============================================================================
// AVL Tree - Self-Balancing Binary Search Tree
// ============================================================================
template <typename T>
class AVLTree {
private:
    AVLNode<T>* root;
    size_t nodeCount;
    int rotationCount;  // Track rotations for analysis
    
    // ========== HEIGHT AND BALANCE HELPERS ==========
    
    // TODO: Get height of a node (return -1 for null)
    int getHeight(AVLNode<T>* node) const {
        // YOUR CODE HERE
        return -1;
    }
    
    // TODO: Calculate balance factor of a node
    // Balance Factor = height(left) - height(right)
    // Positive = left-heavy, Negative = right-heavy
    int getBalance(AVLNode<T>* node) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Update height of a node based on children heights
    void updateHeight(AVLNode<T>* node) {
        // YOUR CODE HERE
        // height = 1 + max(height of left, height of right)
    }
    
    // ========== ROTATION OPERATIONS ==========
    
    // TODO: Right Rotation (for LL case)
    //
    //       y                x
    //      / \             /   \
    //     x   T3   →      T1    y
    //    / \                   / \
    //   T1  T2               T2   T3
    //
    // x becomes new root, y becomes right child of x
    // T2 (x's right child) becomes y's left child
    AVLNode<T>* rightRotate(AVLNode<T>* y) {
        // YOUR CODE HERE
        
        // 1. Store x (y's left child)
        
        // 2. Store T2 (x's right child)
        
        // 3. Perform rotation: x->right = y, y->left = T2
        
        // 4. Update heights (y first, then x - order matters!)
        
        // 5. Increment rotation count
        
        // 6. Return new root (x)
        
        return nullptr;
    }
    
    // TODO: Left Rotation (for RR case)
    //
    //     x                   y
    //    / \                /   \
    //   T1  y      →       x     T3
    //      / \            / \
    //     T2  T3        T1   T2
    //
    // y becomes new root, x becomes left child of y
    // T2 (y's left child) becomes x's right child
    AVLNode<T>* leftRotate(AVLNode<T>* x) {
        // YOUR CODE HERE
        
        // 1. Store y (x's right child)
        
        // 2. Store T2 (y's left child)
        
        // 3. Perform rotation: y->left = x, x->right = T2
        
        // 4. Update heights (x first, then y - order matters!)
        
        // 5. Increment rotation count
        
        // 6. Return new root (y)
        
        return nullptr;
    }
    
    // ========== AVL INSERT ==========
    
    // TODO: Insert with AVL balancing
    AVLNode<T>* insertHelper(AVLNode<T>* node, const T& value) {
        // STEP 1: Standard BST insertion
        if (node == nullptr) {
            return new AVLNode<T>(value);
        }
        
        if (value < node->data) {
            node->left = insertHelper(node->left, value);
        } else if (value > node->data) {
            node->right = insertHelper(node->right, value);
        } else {
            return node;  // Duplicate, don't insert
        }
        
        // STEP 2: Update height of this ancestor node
        // YOUR CODE HERE
        
        // STEP 3: Get balance factor to check if unbalanced
        int balance = getBalance(node);
        
        // STEP 4: Handle the four imbalance cases
        
        // TODO: LL Case (left-left heavy)
        // balance > 1 and new value was inserted in left subtree of left child
        if (balance > 1 && value < node->left->data) {
            // YOUR CODE HERE - single right rotation
        }
        
        // TODO: RR Case (right-right heavy)
        // balance < -1 and new value was inserted in right subtree of right child
        if (balance < -1 && value > node->right->data) {
            // YOUR CODE HERE - single left rotation
        }
        
        // TODO: LR Case (left-right heavy)
        // balance > 1 and new value was inserted in right subtree of left child
        if (balance > 1 && value > node->left->data) {
            // YOUR CODE HERE - left rotate left child, then right rotate node
        }
        
        // TODO: RL Case (right-left heavy)
        // balance < -1 and new value was inserted in left subtree of right child
        if (balance < -1 && value < node->right->data) {
            // YOUR CODE HERE - right rotate right child, then left rotate node
        }
        
        return node;  // Return (potentially new) root of this subtree
    }
    
    // ========== UTILITY HELPERS ==========
    
    void destroyTree(AVLNode<T>* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
    
    AVLNode<T>* findMinNode(AVLNode<T>* node) const {
        while (node && node->left) node = node->left;
        return node;
    }
    
    void inorderHelper(AVLNode<T>* node, std::vector<T>& result) const {
        if (node == nullptr) return;
        inorderHelper(node->left, result);
        result.push_back(node->data);
        inorderHelper(node->right, result);
    }
    
    // TODO: Verify AVL property recursively
    // Returns -1 if invalid, otherwise returns height
    int verifyAVLHelper(AVLNode<T>* node) const {
        // YOUR CODE HERE
        // Base case: empty tree is valid with height -1
        
        // Recursively check left and right subtrees
        
        // If either subtree is invalid, return -1
        
        // Check balance factor: if |left_height - right_height| > 1, return -1
        
        // Return height if valid
        
        return 0;
    }
    
    // Pretty print helper
    void printHelper(AVLNode<T>* node, std::string prefix, bool isLeft) const {
        if (node == nullptr) return;
        
        std::cout << prefix;
        std::cout << (isLeft ? "├── " : "└── ");
        std::cout << node->data << " (h=" << node->height 
                  << ", bf=" << getBalance(node) << ")" << std::endl;
        
        printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
        printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }
    
public:
    AVLTree() : root(nullptr), nodeCount(0), rotationCount(0) {}
    ~AVLTree() { destroyTree(root); }
    
    // ========== PUBLIC INTERFACE ==========
    
    void insert(const T& value) {
        root = insertHelper(root, value);
        ++nodeCount;
    }
    
    bool contains(const T& value) const {
        AVLNode<T>* curr = root;
        while (curr) {
            if (value == curr->data) return true;
            curr = value < curr->data ? curr->left : curr->right;
        }
        return false;
    }
    
    // ========== TREE PROPERTIES ==========
    
    bool isEmpty() const { return root == nullptr; }
    size_t size() const { return nodeCount; }
    int height() const { return getHeight(root); }
    int getRotationCount() const { return rotationCount; }
    
    void resetRotationCount() { rotationCount = 0; }
    
    // Verify tree maintains AVL property
    bool isValidAVL() const {
        return verifyAVLHelper(root) != -1;
    }
    
    // ========== TRAVERSALS ==========
    
    std::vector<T> inorder() const {
        std::vector<T> result;
        inorderHelper(root, result);
        return result;
    }
    
    std::vector<T> levelOrder() const {
        std::vector<T> result;
        if (root == nullptr) return result;
        
        std::queue<AVLNode<T>*> q;
        q.push(root);
        
        while (!q.empty()) {
            AVLNode<T>* curr = q.front();
            q.pop();
            result.push_back(curr->data);
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        return result;
    }
    
    // ========== DISPLAY ==========
    
    void print() const {
        if (isEmpty()) {
            std::cout << "(empty tree)" << std::endl;
            return;
        }
        printHelper(root, "", false);
    }
    
    void printInorder() const {
        auto vals = inorder();
        for (const auto& v : vals) std::cout << v << " ";
        std::cout << std::endl;
    }
    
    void printLevelOrder() const {
        auto vals = levelOrder();
        for (const auto& v : vals) std::cout << v << " ";
        std::cout << std::endl;
    }
    
    // ========== BONUS: AVL DELETE ==========
    
    // TODO: Implement AVL deletion (bonus challenge)
    // Similar to BST delete, but must rebalance afterwards
    bool remove(const T& value) {
        // YOUR CODE HERE
        return false;
    }
};

#endif // AVL_TREE_H
