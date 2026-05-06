# Day 55: Tree Traversals

## Learning Objectives
- Understand and implement all four tree traversal methods
- Know when to use each traversal type
- Implement both recursive and iterative traversals
- Apply traversals to solve tree problems

## Concepts

### The Four Tree Traversals

#### 1. Inorder Traversal (Left → Node → Right)
Visit left subtree, then current node, then right subtree.

```
        50
       /  \
      30   70
     / \
    20  40

Inorder: 20, 30, 40, 50, 70
```

**Use cases:**
- **BST: produces sorted output!**
- Expression trees: infix notation
- Visiting nodes in sorted order

#### 2. Preorder Traversal (Node → Left → Right)
Visit current node first, then left subtree, then right subtree.

```
        50
       /  \
      30   70
     / \
    20  40

Preorder: 50, 30, 20, 40, 70
```

**Use cases:**
- Creating a copy of the tree
- Serializing tree structure
- Expression trees: prefix notation (Polish notation)
- Get prefix expression of an expression tree

#### 3. Postorder Traversal (Left → Right → Node)
Visit left subtree, then right subtree, then current node last.

```
        50
       /  \
      30   70
     / \
    20  40

Postorder: 20, 40, 30, 70, 50
```

**Use cases:**
- Deleting a tree (delete children before parent)
- Evaluating expression trees
- Expression trees: postfix notation (Reverse Polish)
- Computing size/height (need children info first)

#### 4. Level-Order Traversal (BFS)
Visit nodes level by level, left to right.

```
        50          Level 0
       /  \
      30   70       Level 1
     / \
    20  40          Level 2

Level-order: 50, 30, 70, 20, 40
```

**Use cases:**
- Finding shortest path in unweighted tree
- Level-by-level processing
- Connecting nodes at same level
- Checking if tree is complete

### Traversal Algorithms

#### Recursive Implementations (DFS)
```cpp
void inorder(Node* node) {
    if (node == nullptr) return;
    inorder(node->left);     // L
    visit(node);              // N
    inorder(node->right);    // R
}

void preorder(Node* node) {
    if (node == nullptr) return;
    visit(node);              // N
    preorder(node->left);    // L
    preorder(node->right);   // R
}

void postorder(Node* node) {
    if (node == nullptr) return;
    postorder(node->left);   // L
    postorder(node->right);  // R
    visit(node);              // N
}
```

#### Iterative Inorder (using stack)
```cpp
void inorderIterative(Node* root) {
    stack<Node*> s;
    Node* curr = root;
    
    while (curr != nullptr || !s.empty()) {
        // Go to leftmost node
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left;
        }
        
        // Process current node
        curr = s.top(); s.pop();
        visit(curr);
        
        // Move to right subtree
        curr = curr->right;
    }
}
```

#### Level-Order (using queue)
```cpp
void levelOrder(Node* root) {
    if (root == nullptr) return;
    
    queue<Node*> q;
    q.push(root);
    
    while (!q.empty()) {
        Node* curr = q.front(); q.pop();
        visit(curr);
        
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
}
```

## Tasks

### Task 1: Implement All Four Traversals
Implement recursive versions of:
- `inorder()` - Left, Node, Right
- `preorder()` - Node, Left, Right
- `postorder()` - Left, Right, Node
- `levelOrder()` - BFS using queue

### Task 2: Iterative Traversals
Implement iterative (stack-based) versions of:
- `inorderIterative()`
- `preorderIterative()`
- `postorderIterative()` (hardest - use two stacks or modified approach)

### Task 3: Level-Order Variations
- Print each level on a separate line
- Print levels in reverse order (bottom to top)
- Return vector of vectors (each inner vector = one level)

### Task 4: Traversal Applications
Use traversals to solve:
- Calculate tree height using postorder
- Create a deep copy using preorder
- Serialize and deserialize using level-order

## Example Usage

```cpp
Tree<int> tree;
// Build tree:
//        1
//       / \
//      2   3
//     / \
//    4   5

tree.insertRoot(1);
tree.insertLeft(tree.root(), 2);
tree.insertRight(tree.root(), 3);
tree.insertLeft(tree.root()->left, 4);
tree.insertRight(tree.root()->left, 5);

std::cout << "Inorder:    "; tree.inorder();    // 4 2 5 1 3
std::cout << "Preorder:   "; tree.preorder();   // 1 2 4 5 3
std::cout << "Postorder:  "; tree.postorder();  // 4 5 2 3 1
std::cout << "Level-order: "; tree.levelOrder(); // 1 2 3 4 5

// Level-by-level output:
// Level 0: 1
// Level 1: 2 3
// Level 2: 4 5
```

## Bonus Challenges

1. **Morris Traversal**: O(1) space inorder traversal (no stack, no recursion)
   - Uses threaded binary tree concept

2. **Vertical Order Traversal**: Print nodes column by column

3. **Diagonal Traversal**: Print nodes diagonal by diagonal

4. **Boundary Traversal**: Print only boundary nodes (left boundary, leaves, right boundary)

5. **Zigzag Level Order**: Alternate direction each level

## Common Mistakes

1. **Forgetting base case**: Always check for nullptr
   ```cpp
   // WRONG - crashes on empty tree
   void inorder(Node* node) {
       inorder(node->left);  // Null pointer dereference!
       visit(node);
       inorder(node->right);
   }
   
   // CORRECT
   void inorder(Node* node) {
       if (node == nullptr) return;  // Base case!
       inorder(node->left);
       visit(node);
       inorder(node->right);
   }
   ```

2. **Wrong order in traversal**: Remember the mnemonics:
   - **In**order: Left, **In** (node), Right
   - **Pre**order: node **Pre**cedes children
   - **Post**order: node **Post** (after) children

3. **Infinite loop in iterative traversal**: Make sure to update pointers correctly

4. **Using wrong data structure**: 
   - DFS (inorder/pre/post) → Stack
   - BFS (level-order) → Queue

5. **Not handling single-node tree**: Works with all traversals but verify

## Visualization of Stack/Queue State

**Inorder Iterative for tree [1, 2, 3]:**
```
        1
       / \
      2   3

Step 1: Push 1, go left → stack: [1]
Step 2: Push 2, go left → stack: [1, 2]
Step 3: Left is null, pop 2, visit 2 → Output: 2
Step 4: Right of 2 is null, pop 1, visit 1 → Output: 2, 1
Step 5: Go right to 3, push 3 → stack: [3]
Step 6: Left is null, pop 3, visit 3 → Output: 2, 1, 3
Step 7: Right is null, stack empty, done
```

**Level-Order for same tree:**
```
Step 1: Enqueue 1 → queue: [1]
Step 2: Dequeue 1, visit, enqueue 2, 3 → Output: 1, queue: [2, 3]
Step 3: Dequeue 2, visit → Output: 1, 2, queue: [3]
Step 4: Dequeue 3, visit → Output: 1, 2, 3, queue: []
```

## Time and Space Complexity

| Traversal | Time | Space (recursive) | Space (iterative) |
|-----------|------|-------------------|-------------------|
| Inorder | O(n) | O(h) stack | O(h) explicit stack |
| Preorder | O(n) | O(h) stack | O(h) explicit stack |
| Postorder | O(n) | O(h) stack | O(h) explicit stack |
| Level-order | O(n) | N/A | O(w) where w = max width |

Where h = height, n = nodes, w = maximum width of tree

## Files Structure
```
Day55_TreeTraversal/
├── CMakeLists.txt
├── README.md
├── include/
│   └── TreeTraversal.h
└── src/
    └── main.cpp
```
