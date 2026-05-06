# Day 54: BST Operations (Insert, Delete, Search)

## Learning Objectives
- Master BST insertion with all edge cases
- Understand BST deletion algorithm (3 cases)
- Implement efficient search operations
- Understand in-order predecessor and successor concepts
- Handle duplicate values

## Concepts

### BST Deletion - The Three Cases

Deleting from a BST is more complex than insertion because we must maintain the BST property.

#### Case 1: Deleting a Leaf Node (No Children)
Simply remove the node.

```
Delete 20:
        50                    50
       /  \                  /  \
      30   70     -->       30   70
     /                        
    20   
```

#### Case 2: Deleting a Node with One Child
Replace the node with its child.

```
Delete 30 (has one child):
        50                    50
       /  \                  /  \
      30   70     -->       20   70
     /                        
    20   
```

#### Case 3: Deleting a Node with Two Children
This is the tricky case! Two approaches:

**Option A: Replace with In-Order Successor**
- Find the smallest value in the right subtree
- Copy that value to the node being deleted
- Delete the successor node (which has 0 or 1 child)

**Option B: Replace with In-Order Predecessor**
- Find the largest value in the left subtree
- Copy that value to the node being deleted
- Delete the predecessor node (which has 0 or 1 child)

```
Delete 50 (using in-order successor):
        50                    60
       /  \                  /  \
      30   70     -->       30   70
          /                       
         60                       

The successor of 50 is 60 (smallest in right subtree)
```

### In-Order Predecessor and Successor

**In-Order Successor**: Next larger value
- If right subtree exists: leftmost node in right subtree
- Otherwise: nearest ancestor for which node is in left subtree

**In-Order Predecessor**: Next smaller value
- If left subtree exists: rightmost node in left subtree
- Otherwise: nearest ancestor for which node is in right subtree

### Complete Deletion Algorithm

```cpp
Node* deleteNode(Node* root, int key) {
    // Base case
    if (root == nullptr) return nullptr;
    
    // Navigate to the node
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        // Found the node to delete
        
        // Case 1 & 2: Node with 0 or 1 child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        
        // Case 3: Node with two children
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}
```

## Tasks

### Task 1: Implement Complete Delete Operation
Implement deletion handling all three cases:
- Leaf node deletion
- Single child deletion
- Two children deletion (use successor)

### Task 2: Implement Predecessor/Successor Finding
- Find in-order predecessor of a given value
- Find in-order successor of a given value
- Handle cases where predecessor/successor doesn't exist

### Task 3: Implement Iterative Operations
Implement iterative (non-recursive) versions of:
- Insert
- Search
- Find Min/Max

### Task 4: BST from Sorted Array
Create a balanced BST from a sorted array:
- Use divide-and-conquer approach
- Middle element becomes root
- Recursively build left and right subtrees

### Task 5: Range Operations
- Delete all nodes in a given range
- Extract subtree within a range

## Example Usage

```cpp
BST<int> tree;

// Build tree
tree.insert(50);
tree.insert(30);
tree.insert(70);
tree.insert(20);
tree.insert(40);
tree.insert(60);
tree.insert(80);

//        50
//       /  \
//      30   70
//     / \   / \
//    20 40 60  80

// Delete leaf (Case 1)
tree.remove(20);
//        50
//       /  \
//      30   70
//       \   / \
//       40 60  80

// Delete node with one child (Case 2)
tree.remove(30);
//        50
//       /  \
//      40   70
//          / \
//         60  80

// Delete node with two children (Case 3)
tree.remove(70);
//        50
//       /  \
//      40   80
//          /
//         60

// Predecessor and Successor
std::cout << "Successor of 50: " << tree.successor(50) << std::endl;  // 60
std::cout << "Predecessor of 50: " << tree.predecessor(50) << std::endl;  // 40
```

## Bonus Challenges

1. **Delete with Predecessor**: Implement deletion using predecessor instead of successor

2. **Lazy Deletion**: Mark nodes as deleted instead of actually removing them

3. **Rank Operations**: 
   - `rank(k)`: How many elements are smaller than k?
   - `select(r)`: What is the rth smallest element?

4. **Range Delete**: Delete all nodes with values in range [low, high]

5. **Split and Join**: Split BST at a value, join two BSTs

## Common Mistakes

1. **Memory leak in deletion**: Always delete the node after replacing
   ```cpp
   // WRONG: Memory leak!
   if (root->left == nullptr)
       return root->right;  // Original node not freed!
   
   // CORRECT
   if (root->left == nullptr) {
       Node* temp = root->right;
       delete root;  // Free memory
       return temp;
   }
   ```

2. **Not handling nullptr in successor finding**:
   ```cpp
   // Make sure right subtree exists before finding min
   if (root->right != nullptr) {
       successor = findMin(root->right);
   }
   ```

3. **Forgetting to update parent's pointer**:
   The recursive approach handles this automatically by returning the new subtree root

4. **Infinite loop with duplicates**: Ensure your delete function handles duplicates properly

5. **Not considering when successor is the deleted node's child**:
   ```
        50
       /  \
      30   70     Delete 50
          /
         60
   
   Successor is 60, and it's directly connected to 70
   After copying 60 to root, must properly delete 60 from right subtree
   ```

## Iterative vs Recursive

**Recursive**: Cleaner code, uses call stack
```cpp
Node* insert(Node* node, int val) {
    if (!node) return new Node(val);
    if (val < node->data) 
        node->left = insert(node->left, val);
    else 
        node->right = insert(node->right, val);
    return node;
}
```

**Iterative**: No stack overflow risk, often faster
```cpp
void insert(int val) {
    if (!root) { root = new Node(val); return; }
    Node* curr = root;
    while (true) {
        if (val < curr->data) {
            if (!curr->left) { curr->left = new Node(val); return; }
            curr = curr->left;
        } else {
            if (!curr->right) { curr->right = new Node(val); return; }
            curr = curr->right;
        }
    }
}
```

## Files Structure
```
Day54_BSTOps/
├── CMakeLists.txt
├── README.md
├── include/
│   └── BSTOperations.h
└── src/
    └── main.cpp
```
