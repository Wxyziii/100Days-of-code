# Day 56: AVL Tree Concepts

## Learning Objectives
- Understand why balanced trees matter
- Learn AVL tree balance property
- Master the four rotation types (LL, RR, LR, RL)
- Implement self-balancing insertion
- Calculate and track balance factors

## Concepts

### Why Balanced Trees?

A regular BST can become **skewed** when inserting sorted data:

```
Insert 1, 2, 3, 4, 5 into BST:

    1
     \
      2
       \
        3
         \
          4
           \
            5

Height = 4 (worst case: O(n) operations!)
```

**AVL trees** maintain balance, keeping height at O(log n):

```
Same values in balanced AVL:

        3
       / \
      2   4
     /     \
    1       5

Height = 2 (operations are O(log n))
```

### AVL Tree Property

An **AVL tree** is a BST where for every node:
```
|height(left subtree) - height(right subtree)| ≤ 1
```

This difference is called the **balance factor**:
```
Balance Factor = height(left) - height(right)
Valid values: -1, 0, +1
```

### Balance Factor Examples

```
        30 (bf=1)            30 (bf=0)           30 (bf=-2) ← INVALID!
       /                    /  \                    \
      20 (bf=0)           20    40                   40
                                                      \
                                                       50

bf = balance factor
```

### The Four Rotations

When balance factor becomes -2 or +2, we need to rotate:

#### 1. Left-Left (LL) Case → Right Rotation
Imbalance at left child of left subtree

```
        30 (bf=2)                    20 (bf=0)
       /                            /  \
      20 (bf=1)        →          10    30
     /
    10

Right Rotation at 30
```

**Algorithm:**
```cpp
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    // Update heights
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    
    return x;  // New root
}
```

#### 2. Right-Right (RR) Case → Left Rotation
Imbalance at right child of right subtree

```
    10 (bf=-2)                      20 (bf=0)
      \                            /  \
       20 (bf=-1)      →         10    30
         \
          30

Left Rotation at 10
```

**Algorithm:**
```cpp
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    // Update heights
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    
    return y;  // New root
}
```

#### 3. Left-Right (LR) Case → Left-Right Rotation
Imbalance at right child of left subtree

```
      30 (bf=2)                30                     20
     /                        /                      /  \
    10 (bf=-1)     →        20         →           10    30
      \                    /
       20                 10

Step 1: Left rotate at 10    Step 2: Right rotate at 30
```

#### 4. Right-Left (RL) Case → Right-Left Rotation
Imbalance at left child of right subtree

```
    10 (bf=-2)                10                       20
      \                         \                     /  \
       30 (bf=1)     →          20       →          10    30
      /                           \
     20                           30

Step 1: Right rotate at 30    Step 2: Left rotate at 10
```

### Complete Insertion Algorithm

```cpp
Node* insert(Node* node, int key) {
    // 1. Standard BST insertion
    if (node == nullptr) return new Node(key);
    
    if (key < node->data)
        node->left = insert(node->left, key);
    else if (key > node->data)
        node->right = insert(node->right, key);
    else
        return node;  // Duplicate keys not allowed
    
    // 2. Update height
    node->height = 1 + max(height(node->left), height(node->right));
    
    // 3. Get balance factor
    int balance = getBalance(node);
    
    // 4. Handle imbalance (4 cases)
    
    // LL Case
    if (balance > 1 && key < node->left->data)
        return rightRotate(node);
    
    // RR Case
    if (balance < -1 && key > node->right->data)
        return leftRotate(node);
    
    // LR Case
    if (balance > 1 && key > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // RL Case
    if (balance < -1 && key < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;  // No imbalance
}
```

## Tasks

### Task 1: Implement AVL Node with Height
Create AVL node structure that stores:
- Data value
- Left and right child pointers
- Height of the node

### Task 2: Implement Height and Balance Factor
- `getHeight(node)` - Return height (-1 for null)
- `getBalance(node)` - Return balance factor

### Task 3: Implement Rotations
- `rightRotate(y)` - LL case rotation
- `leftRotate(x)` - RR case rotation

### Task 4: Implement AVL Insert
Implement insertion that:
1. Does standard BST insert
2. Updates heights going back up
3. Checks balance and rotates if needed

### Task 5: Verify AVL Property
Write a function to verify the tree maintains AVL property after each insertion.

## Example Usage

```cpp
AVLTree<int> tree;

// These insertions would create a skewed BST,
// but AVL keeps it balanced with rotations

tree.insert(10);  // Root
tree.insert(20);  // Right of 10
tree.insert(30);  // Would be right of 20, but triggers LL rotation!

// Result after rotation:
//     20
//    /  \
//   10   30

tree.insert(40);
tree.insert(50);  // Triggers rotation

// Result:
//       20
//      /  \
//     10   40
//         /  \
//        30   50

std::cout << "Height: " << tree.height() << std::endl;  // 2 (not 4!)
tree.printLevelOrder();  // 20 10 40 30 50
```

## Bonus Challenges

1. **AVL Deletion**: Implement deletion maintaining AVL property
   - Similar to insertion: delete, then balance going up

2. **Visualize Rotations**: Print tree before and after each rotation

3. **Count Rotations**: Track how many rotations occur during insertions

4. **Compare with BST**: Insert same sequence into BST and AVL, compare heights

5. **Red-Black Tree**: Research and compare with AVL (different balance strategy)

## Common Mistakes

1. **Forgetting to update heights**: Must update after rotations AND after recursive calls
   ```cpp
   // WRONG: Height not updated
   Node* rightRotate(Node* y) {
       Node* x = y->left;
       y->left = x->right;
       x->right = y;
       return x;  // Heights are wrong!
   }
   
   // CORRECT
   Node* rightRotate(Node* y) {
       Node* x = y->left;
       y->left = x->right;
       x->right = y;
       
       // Update heights (y first, then x!)
       y->height = 1 + max(height(y->left), height(y->right));
       x->height = 1 + max(height(x->left), height(x->right));
       
       return x;
   }
   ```

2. **Wrong rotation direction**: 
   - LL imbalance → Right rotation
   - RR imbalance → Left rotation
   - The rotation goes OPPOSITE to the imbalance!

3. **Forgetting double rotation cases**:
   - LR needs left rotate THEN right rotate
   - RL needs right rotate THEN left rotate

4. **Not returning new root**: Rotations change the subtree root

5. **Wrong balance factor calculation**: 
   ```cpp
   // Convention: left - right
   int balance = height(node->left) - height(node->right);
   // Positive = left-heavy, Negative = right-heavy
   ```

## Rotation Cheat Sheet

| Balance Factor | Child's BF | Case | Rotation |
|---------------|------------|------|----------|
| +2 | +1 or 0 | LL | Right |
| +2 | -1 | LR | Left, then Right |
| -2 | -1 or 0 | RR | Left |
| -2 | +1 | RL | Right, then Left |

## Files Structure
```
Day56_AVLTree/
├── CMakeLists.txt
├── README.md
├── include/
│   └── AVLTree.h
└── src/
    └── main.cpp
```
