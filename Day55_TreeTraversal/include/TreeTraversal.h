#ifndef TREE_TRAVERSAL_H
#define TREE_TRAVERSAL_H

#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <functional>

// ============================================================================
// Tree Node Structure
// ============================================================================
template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    
    explicit TreeNode(const T& value) 
        : data(value), left(nullptr), right(nullptr) {}
};

// ============================================================================
// Binary Tree with All Traversal Methods
// ============================================================================
template <typename T>
class BinaryTree {
private:
    TreeNode<T>* root;
    
    // ========== RECURSIVE TRAVERSAL HELPERS ==========
    
    // TODO: Implement recursive inorder traversal
    // Order: Left → Node → Right
    void inorderHelper(TreeNode<T>* node, std::vector<T>& result) const {
        // YOUR CODE HERE
        // Base case: if node is null, return
        
        // 1. Traverse left subtree
        // 2. Visit current node (add to result)
        // 3. Traverse right subtree
    }
    
    // TODO: Implement recursive preorder traversal
    // Order: Node → Left → Right
    void preorderHelper(TreeNode<T>* node, std::vector<T>& result) const {
        // YOUR CODE HERE
        // Base case: if node is null, return
        
        // 1. Visit current node (add to result)
        // 2. Traverse left subtree
        // 3. Traverse right subtree
    }
    
    // TODO: Implement recursive postorder traversal
    // Order: Left → Right → Node
    void postorderHelper(TreeNode<T>* node, std::vector<T>& result) const {
        // YOUR CODE HERE
        // Base case: if node is null, return
        
        // 1. Traverse left subtree
        // 2. Traverse right subtree
        // 3. Visit current node (add to result)
    }
    
    // Helper for destruction (uses postorder)
    void destroyTree(TreeNode<T>* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
    
    // Helper for copying (uses preorder)
    TreeNode<T>* copyTree(TreeNode<T>* node) const {
        if (node == nullptr) return nullptr;
        TreeNode<T>* newNode = new TreeNode<T>(node->data);
        newNode->left = copyTree(node->left);
        newNode->right = copyTree(node->right);
        return newNode;
    }
    
    // Pretty print helper
    void printHelper(TreeNode<T>* node, std::string prefix, bool isLeft) const {
        if (node == nullptr) return;
        std::cout << prefix << (isLeft ? "├── " : "└── ") << node->data << std::endl;
        printHelper(node->left, prefix + (isLeft ? "│   " : "    "), true);
        printHelper(node->right, prefix + (isLeft ? "│   " : "    "), false);
    }
    
public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroyTree(root); }
    
    BinaryTree(const BinaryTree& other) {
        root = copyTree(other.root);
    }
    
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            destroyTree(root);
            root = copyTree(other.root);
        }
        return *this;
    }
    
    // ========== Tree Building ==========
    
    void insertRoot(const T& value) {
        if (root == nullptr) {
            root = new TreeNode<T>(value);
        }
    }
    
    void insertLeft(TreeNode<T>* parent, const T& value) {
        if (parent != nullptr && parent->left == nullptr) {
            parent->left = new TreeNode<T>(value);
        }
    }
    
    void insertRight(TreeNode<T>* parent, const T& value) {
        if (parent != nullptr && parent->right == nullptr) {
            parent->right = new TreeNode<T>(value);
        }
    }
    
    TreeNode<T>* getRoot() const { return root; }
    bool isEmpty() const { return root == nullptr; }
    
    // ========== RECURSIVE TRAVERSALS ==========
    
    std::vector<T> inorder() const {
        std::vector<T> result;
        inorderHelper(root, result);
        return result;
    }
    
    std::vector<T> preorder() const {
        std::vector<T> result;
        preorderHelper(root, result);
        return result;
    }
    
    std::vector<T> postorder() const {
        std::vector<T> result;
        postorderHelper(root, result);
        return result;
    }
    
    // ========== ITERATIVE TRAVERSALS ==========
    
    // TODO: Implement iterative inorder traversal
    // Use a stack to simulate recursion
    // Algorithm:
    // 1. Start at root, go left as far as possible, pushing nodes to stack
    // 2. Pop a node, visit it
    // 3. Go to its right child and repeat
    std::vector<T> inorderIterative() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        // Use std::stack<TreeNode<T>*>
        
        return result;
    }
    
    // TODO: Implement iterative preorder traversal
    // Algorithm:
    // 1. Push root to stack
    // 2. Pop a node, visit it
    // 3. Push right child, then left child (so left is processed first)
    // 4. Repeat until stack is empty
    std::vector<T> preorderIterative() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        
        return result;
    }
    
    // TODO: Implement iterative postorder traversal
    // This is trickier! Two approaches:
    // Approach 1: Two stacks
    // Approach 2: One stack with modified logic
    std::vector<T> postorderIterative() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        // Hint for two-stack approach:
        // 1. Push root to stack1
        // 2. Pop from stack1, push to stack2
        // 3. Push left then right children to stack1
        // 4. When done, pop all from stack2 (this gives postorder)
        
        return result;
    }
    
    // ========== LEVEL-ORDER TRAVERSAL ==========
    
    // TODO: Implement level-order (BFS) traversal
    // Uses a queue instead of stack
    // Algorithm:
    // 1. Enqueue root
    // 2. Dequeue a node, visit it
    // 3. Enqueue left child, then right child
    // 4. Repeat until queue is empty
    std::vector<T> levelOrder() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        // Use std::queue<TreeNode<T>*>
        
        return result;
    }
    
    // TODO: Level-order returning vector of vectors (one vector per level)
    std::vector<std::vector<T>> levelOrderByLevel() const {
        std::vector<std::vector<T>> result;
        
        // YOUR CODE HERE
        // Hint: Process one level at a time
        // Track how many nodes are in current level
        
        return result;
    }
    
    // TODO: Reverse level-order (bottom level first)
    std::vector<T> reverseLevelOrder() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        // Hint: Get level order by level, then reverse
        
        return result;
    }
    
    // TODO: Zigzag level order (alternate direction each level)
    std::vector<T> zigzagLevelOrder() const {
        std::vector<T> result;
        
        // YOUR CODE HERE
        // Hint: Use a flag to track direction, reverse alternate levels
        
        return result;
    }
    
    // ========== TRAVERSAL APPLICATIONS ==========
    
    // TODO: Calculate height using postorder approach
    // Height = max(height of left, height of right) + 1
    int height() const {
        // YOUR CODE HERE
        // Can use recursive postorder pattern
        return -1;
    }
    
    // TODO: Count nodes using any traversal
    int size() const {
        return inorder().size();  // Simple approach using existing traversal
    }
    
    // TODO: Count leaf nodes
    int countLeaves() const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get all leaf nodes (left to right)
    std::vector<T> getLeaves() const {
        std::vector<T> result;
        // YOUR CODE HERE
        return result;
    }
    
    // TODO: Get left boundary (excluding leaves)
    std::vector<T> getLeftBoundary() const {
        std::vector<T> result;
        // YOUR CODE HERE
        return result;
    }
    
    // ========== DISPLAY FUNCTIONS ==========
    
    void print() const {
        if (isEmpty()) {
            std::cout << "(empty tree)" << std::endl;
            return;
        }
        printHelper(root, "", false);
    }
    
    void printTraversal(const std::vector<T>& traversal) const {
        for (const auto& val : traversal) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }
    
    void printLevels() const {
        auto levels = levelOrderByLevel();
        for (size_t i = 0; i < levels.size(); ++i) {
            std::cout << "Level " << i << ": ";
            for (const auto& val : levels[i]) {
                std::cout << val << " ";
            }
            std::cout << std::endl;
        }
    }
};

#endif // TREE_TRAVERSAL_H
