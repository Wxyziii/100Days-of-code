# Day 52: Binary Tree Basics

## Learning Objectives
- Understand the concept and terminology of binary trees
- Implement a binary tree node structure
- Create and manipulate binary trees
- Calculate tree properties (height, size, leaf count)
- Understand the difference between binary trees and other tree types

## Concepts

### What is a Binary Tree?
A **binary tree** is a hierarchical data structure where each node has at most two children, referred to as the **left child** and **right child**.

```
        10          <- Root node
       /  \
      5    15       <- Internal nodes
     / \     \
    3   7    20     <- Leaf nodes (no children)
```

### Binary Tree Terminology

| Term | Definition |
|------|------------|
| **Root** | The topmost node (no parent) |
| **Parent** | Node with children |
| **Child** | Node connected below a parent |
| **Leaf** | Node with no children |
| **Internal Node** | Node with at least one child |
| **Siblings** | Nodes with the same parent |
| **Ancestor** | Any node on the path from root to a node |
| **Descendant** | Any node in the subtree of a node |
| **Height** | Longest path from root to a leaf |
| **Depth** | Distance from root to a node |
| **Level** | Set of all nodes at a given depth |
| **Subtree** | A node and all its descendants |

### Tree Properties

**Height of a node**: Longest path from that node to a leaf
```
Height(leaf) = 0
Height(node) = 1 + max(Height(left), Height(right))
Height(empty tree) = -1 (by convention)
```

**Depth of a node**: Distance from root
```
Depth(root) = 0
Depth(node) = 1 + Depth(parent)
```

**Size**: Total number of nodes in the tree

### Types of Binary Trees

1. **Full Binary Tree**: Every node has 0 or 2 children
2. **Complete Binary Tree**: All levels filled except possibly last, filled left to right
3. **Perfect Binary Tree**: All internal nodes have 2 children, all leaves at same level
4. **Balanced Binary Tree**: Height difference between left and right subtrees ≤ 1

```
Full:           Complete:       Perfect:
    1               1               1
   / \             / \             / \
  2   3           2   3           2   3
 / \             / \   \         / \ / \
4   5           4   5   6       4  5 6  7
```

### Node Structure
```cpp
struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    
    TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};
```

## Tasks

### Task 1: Implement TreeNode Class
Create a template-based tree node with:
- Data storage
- Left and right child pointers
- Constructor

### Task 2: Implement BinaryTree Class
Create a binary tree class with:
- `insert(value)` - Insert value (simple: fill level by level)
- `getHeight()` - Calculate tree height
- `getSize()` - Count total nodes
- `countLeaves()` - Count leaf nodes

### Task 3: Tree Property Functions
Implement functions to:
- Check if tree is empty
- Find maximum/minimum value
- Calculate the sum of all nodes
- Find depth of a specific node

### Task 4: Tree Comparison
Implement functions to:
- Check if two trees are identical
- Check if a tree is symmetric (mirror of itself)
- Create a mirror/inverted copy of a tree

## Example Usage

```cpp
BinaryTree<int> tree;

// Build this tree:
//        10
//       /  \
//      5    15
//     / \     \
//    3   7    20

tree.insertRoot(10);
tree.insertLeft(tree.getRoot(), 5);
tree.insertRight(tree.getRoot(), 15);
tree.insertLeft(tree.getRoot()->left, 3);
tree.insertRight(tree.getRoot()->left, 7);
tree.insertRight(tree.getRoot()->right, 20);

std::cout << "Height: " << tree.getHeight() << std::endl;     // 2
std::cout << "Size: " << tree.getSize() << std::endl;         // 6
std::cout << "Leaves: " << tree.countLeaves() << std::endl;   // 3
std::cout << "Sum: " << tree.getSum() << std::endl;           // 60
```

## Bonus Challenges

1. **Level Width**: Find the width of each level and the maximum width

2. **Path Sum**: Check if there's a root-to-leaf path with a given sum

3. **Lowest Common Ancestor**: Find the LCA of two nodes

4. **Diameter**: Find the longest path between any two nodes

5. **Serialize/Deserialize**: Convert tree to string and back

## Common Mistakes

1. **Forgetting base case**: Always check for `nullptr` in recursive functions
   ```cpp
   // WRONG
   int height(TreeNode* node) {
       return 1 + max(height(node->left), height(node->right));
   }
   
   // CORRECT
   int height(TreeNode* node) {
       if (node == nullptr) return -1;  // Base case!
       return 1 + max(height(node->left), height(node->right));
   }
   ```

2. **Memory leaks**: Always delete nodes when destroying tree
   ```cpp
   // Use post-order traversal to delete
   void destroy(TreeNode* node) {
       if (node == nullptr) return;
       destroy(node->left);
       destroy(node->right);
       delete node;  // Delete after children
   }
   ```

3. **Confusing height vs depth**: Height goes down, depth goes up

4. **Off-by-one errors**: Be consistent with empty tree height (-1 or 0)

5. **Not handling single-node tree**: Root with no children is still valid

## Recursive Thinking for Trees

Most tree algorithms follow this pattern:
```cpp
ReturnType function(TreeNode* node) {
    // Base case: empty tree
    if (node == nullptr) return baseValue;
    
    // Recursive case: process current node and subtrees
    auto leftResult = function(node->left);
    auto rightResult = function(node->right);
    
    // Combine results
    return combine(node->data, leftResult, rightResult);
}
```

## Files Structure
```
Day52_BinaryTree/
├── CMakeLists.txt
├── README.md
├── include/
│   └── BinaryTree.h
└── src/
    └── main.cpp
```
