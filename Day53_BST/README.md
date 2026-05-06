# Day 53: Binary Search Tree (BST)

## Learning Objectives
- Understand the Binary Search Tree property
- Implement BST node insertion following BST rules
- Implement BST search operation
- Understand why BST provides efficient searching
- Analyze BST time complexity

## Concepts

### Binary Search Tree Property
A **Binary Search Tree** is a binary tree where for every node:
- All values in the **left subtree** are **less than** the node's value
- All values in the **right subtree** are **greater than** the node's value

```
        50          <- Root
       /  \
      30   70       <- 30 < 50 < 70 ✓
     /  \    \
    20  40   80     <- 20 < 30 < 40, and 70 < 80 ✓
   /
  10                <- 10 < 20 ✓
```

### Why BST is Useful

The BST property enables **binary search** on a tree structure:
- To find a value, compare with current node
- If smaller, go left; if larger, go right
- Eliminates half the remaining nodes at each step

**Average case**: O(log n) for search, insert, delete
**Worst case**: O(n) for a skewed tree (becomes a linked list)

### BST vs Regular Binary Tree

| Operation | Binary Tree | BST (balanced) | BST (skewed) |
|-----------|-------------|----------------|--------------|
| Search    | O(n)        | O(log n)       | O(n)         |
| Insert    | O(1)*       | O(log n)       | O(n)         |
| Delete    | O(n)        | O(log n)       | O(n)         |
| Min/Max   | O(n)        | O(log n)       | O(n)         |

*O(1) if inserting at known position

### Balanced vs Skewed BST

**Balanced BST** (good):
```
        50
       /  \
      25   75
     / \   / \
    10 30 60  90
```
Height ≈ log₂(n)

**Skewed BST** (bad - inserting sorted data):
```
    10
      \
       20
         \
          30
            \
             40
```
Height = n - 1 (essentially a linked list!)

### Finding Min and Max in BST

Due to BST property:
- **Minimum**: Leftmost node (keep going left)
- **Maximum**: Rightmost node (keep going right)

```cpp
TreeNode* findMin(TreeNode* node) {
    while (node->left != nullptr)
        node = node->left;
    return node;
}
```

### Inorder Traversal of BST

An **inorder traversal** of a BST visits nodes in **sorted order**!

```
Inorder: Left -> Node -> Right

        50
       /  \
      30   70
     /  \
    20  40

Inorder traversal: 20, 30, 40, 50, 70 (sorted!)
```

## Tasks

### Task 1: Implement BST Node and Basic Structure
Create a BST class with:
- Node structure with data, left, right pointers
- Root pointer
- Constructor and destructor

### Task 2: Implement Insert Operation
Insert values maintaining BST property:
- If tree is empty, new node becomes root
- Otherwise, compare with current node
- Go left if smaller, right if larger
- Insert at the appropriate null position

### Task 3: Implement Search Operation
Search for a value:
- Return pointer to node if found
- Return nullptr if not found
- Use BST property to guide search direction

### Task 4: Implement Min/Max Finding
Find minimum and maximum values:
- Use BST property (leftmost = min, rightmost = max)
- Handle empty tree case

### Task 5: Validate BST
Write a function to verify a tree satisfies BST property:
- Every node must be greater than all nodes in left subtree
- Every node must be less than all nodes in right subtree

## Example Usage

```cpp
BST<int> tree;

// Insert values
tree.insert(50);
tree.insert(30);
tree.insert(70);
tree.insert(20);
tree.insert(40);
tree.insert(60);
tree.insert(80);

// Tree structure:
//        50
//       /  \
//      30   70
//     / \   / \
//    20 40 60  80

// Search
TreeNode<int>* found = tree.search(40);  // Returns pointer to node
TreeNode<int>* notFound = tree.search(45); // Returns nullptr

// Min/Max
std::cout << "Min: " << tree.findMin() << std::endl;  // 20
std::cout << "Max: " << tree.findMax() << std::endl;  // 80

// Inorder traversal (sorted output)
tree.inorderPrint();  // 20 30 40 50 60 70 80
```

## Bonus Challenges

1. **Iterative Insert/Search**: Implement without recursion using a loop

2. **Count Nodes in Range**: Count nodes with values between low and high

3. **Kth Smallest Element**: Find the kth smallest element in BST

4. **Floor and Ceiling**: 
   - Floor: largest value ≤ given key
   - Ceiling: smallest value ≥ given key

5. **Predecessor/Successor**: Find the next smaller/larger value

## Common Mistakes

1. **Inserting duplicates**: Decide on a policy (reject, go left, or go right)
   ```cpp
   // Common approach: no duplicates allowed
   if (value == node->data) return; // or throw exception
   ```

2. **Not handling empty tree**: Always check if root is null first

3. **Losing nodes during insertion**: Don't overwrite existing nodes
   ```cpp
   // WRONG: Overwrites existing node!
   if (value < node->data)
       node->left = new TreeNode(value);
   
   // CORRECT: Only insert at null position
   if (value < node->data) {
       if (node->left == nullptr)
           node->left = new TreeNode(value);
       else
           insert(node->left, value);
   }
   ```

4. **Confusing BST property**: It's ALL nodes in subtree, not just immediate children
   ```
        50
       /  \
      30   70
     / \
    10  60    <- INVALID! 60 > 50 but in left subtree
   ```

5. **Not returning the node in recursive insert**:
   ```cpp
   TreeNode* insert(TreeNode* node, int value) {
       if (node == nullptr) return new TreeNode(value);
       if (value < node->data)
           node->left = insert(node->left, value);  // Update left
       else
           node->right = insert(node->right, value); // Update right
       return node;  // Don't forget this!
   }
   ```

## BST Property Validation

To validate BST, track valid range for each node:
```cpp
bool isValidBST(TreeNode* node, int minVal, int maxVal) {
    if (node == nullptr) return true;
    if (node->data <= minVal || node->data >= maxVal) return false;
    return isValidBST(node->left, minVal, node->data) &&
           isValidBST(node->right, node->data, maxVal);
}
```

## Files Structure
```
Day53_BST/
├── CMakeLists.txt
├── README.md
├── include/
│   └── BST.h
└── src/
    └── main.cpp
```
