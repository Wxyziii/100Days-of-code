# Day 60: Graph - Depth First Search (DFS)

## Learning Objectives
- Understand the DFS algorithm and its properties
- Implement DFS using recursion and iteration (stack)
- Detect cycles in graphs
- Perform topological sorting
- Classify edges during DFS (tree, back, forward, cross)

## Concepts

### What is DFS?

**Depth First Search** explores as deep as possible along each branch before backtracking. It uses a **stack** (explicit or via recursion) to track vertices.

```
Starting from vertex 0:

    0 --- 1 --- 4
    |     |
    2 --- 3

DFS order (one possibility): 0 → 1 → 3 → 2 → 4
Goes deep before exploring siblings
```

### DFS Algorithm

**Recursive Implementation:**
```cpp
void DFS(Graph& graph, int v, vector<bool>& visited) {
    visited[v] = true;
    process(v);  // Visit the vertex
    
    for (int neighbor : graph.getNeighbors(v)) {
        if (!visited[neighbor]) {
            DFS(graph, neighbor, visited);
        }
    }
}
```

**Iterative Implementation (using stack):**
```cpp
void DFSIterative(Graph& graph, int start) {
    vector<bool> visited(n, false);
    stack<int> s;
    
    s.push(start);
    
    while (!s.empty()) {
        int curr = s.top();
        s.pop();
        
        if (visited[curr]) continue;
        
        visited[curr] = true;
        process(curr);
        
        for (int neighbor : graph.getNeighbors(curr)) {
            if (!visited[neighbor]) {
                s.push(neighbor);
            }
        }
    }
}
```

### DFS Applications

1. **Cycle detection** in graphs
2. **Topological sorting** (DAG)
3. **Finding connected/strongly connected components**
4. **Path finding** (any path, not necessarily shortest)
5. **Maze generation and solving**
6. **Detecting bridges and articulation points**
7. **Finding Eulerian paths**

### Cycle Detection

**Undirected Graph:**
If we encounter a visited vertex (not the parent), there's a cycle.

```cpp
bool hasCycleDFS(int v, int parent, vector<bool>& visited) {
    visited[v] = true;
    
    for (int neighbor : getNeighbors(v)) {
        if (!visited[neighbor]) {
            if (hasCycleDFS(neighbor, v, visited))
                return true;
        } else if (neighbor != parent) {
            return true;  // Back edge = cycle!
        }
    }
    return false;
}
```

**Directed Graph:**
Use three states: WHITE (unvisited), GRAY (in progress), BLACK (done)
- If we reach a GRAY vertex, there's a cycle (back edge)

```cpp
enum Color { WHITE, GRAY, BLACK };

bool hasCycleDFS(int v, vector<Color>& color) {
    color[v] = GRAY;
    
    for (int neighbor : getNeighbors(v)) {
        if (color[neighbor] == GRAY) return true;  // Back edge!
        if (color[neighbor] == WHITE) {
            if (hasCycleDFS(neighbor, color))
                return true;
        }
    }
    
    color[v] = BLACK;
    return false;
}
```

### Topological Sort

**Topological ordering** of a directed acyclic graph (DAG) is a linear ordering of vertices such that for every edge u→v, u comes before v.

```
DAG:          Topological Order:
  5 → 0          5, 4, 2, 3, 1, 0
  ↓   ↑          (one of many valid orderings)
  4   2 → 3 → 1
```

**DFS-based Algorithm:**
1. Run DFS on each unvisited vertex
2. After processing all neighbors, add vertex to result
3. Reverse the result

```cpp
void topologicalSortDFS(int v, vector<bool>& visited, stack<int>& result) {
    visited[v] = true;
    
    for (int neighbor : getNeighbors(v)) {
        if (!visited[neighbor]) {
            topologicalSortDFS(neighbor, visited, result);
        }
    }
    
    result.push(v);  // Add after all descendants processed
}
```

### Edge Classification (Directed Graphs)

During DFS, edges can be classified:

| Edge Type | Description | Detection |
|-----------|-------------|-----------|
| **Tree Edge** | Edge in DFS tree | Leads to unvisited vertex |
| **Back Edge** | Goes to ancestor | Leads to GRAY vertex (cycle!) |
| **Forward Edge** | Goes to descendant (not child) | Leads to BLACK vertex, descendant |
| **Cross Edge** | Goes to non-ancestor/descendant | Leads to BLACK vertex, not descendant |

## Tasks

### Task 1: Implement DFS Traversal
Implement both recursive and iterative DFS:
- Return visit order
- Handle disconnected graphs

### Task 2: Cycle Detection
Implement cycle detection for:
- Undirected graphs (track parent)
- Directed graphs (use three colors)

### Task 3: Topological Sort
Implement topological sorting:
- Return sorted order for DAG
- Detect if graph has cycles (invalid for topo sort)

### Task 4: Path Finding
Use DFS to:
- Check if path exists between two vertices
- Find any path (not necessarily shortest)
- Find all paths between two vertices

### Task 5: Connected Components (DFS version)
Find connected components using DFS instead of BFS.

## Example Usage

```cpp
Graph graph(6, true);  // Directed graph
graph.addEdge(5, 0);
graph.addEdge(5, 2);
graph.addEdge(4, 0);
graph.addEdge(4, 1);
graph.addEdge(2, 3);
graph.addEdge(3, 1);

// DFS traversal
auto order = dfs(graph, 5);
// order: [5, 0, 2, 3, 1] (one possibility)

// Cycle detection
bool hasCycle = detectCycle(graph);
// false (this is a DAG)

// Topological sort
auto topoOrder = topologicalSort(graph);
// topoOrder: [5, 4, 2, 3, 1, 0] or another valid ordering

// Path finding
auto path = findPath(graph, 5, 1);
// path: [5, 2, 3, 1]

auto allPaths = findAllPaths(graph, 5, 1);
// allPaths: [[5, 0], [5, 2, 3, 1]] (if 0->1 existed)
```

## Bonus Challenges

1. **Strongly Connected Components (Kosaraju's or Tarjan's algorithm)**
   - Find groups where every vertex can reach every other

2. **Articulation Points and Bridges**
   - Vertices/edges whose removal disconnects graph

3. **Eulerian Path**
   - Path that visits every edge exactly once

4. **Maze Generation**
   - Use randomized DFS to create perfect mazes

5. **Expression Evaluation**
   - DFS on expression tree to evaluate

## Common Mistakes

1. **Infinite loop in iterative DFS**:
   ```cpp
   // WRONG: Check visited after pushing
   s.push(start);
   while (!s.empty()) {
       int curr = s.top(); s.pop();
       // Problem: curr might be visited already!
       visited[curr] = true;
       for (int n : neighbors) {
           s.push(n);  // May push visited nodes
       }
   }
   
   // CORRECT: Check before processing
   s.push(start);
   while (!s.empty()) {
       int curr = s.top(); s.pop();
       if (visited[curr]) continue;  // Skip if visited
       visited[curr] = true;
       // ...
   }
   ```

2. **Wrong parent tracking in undirected cycle detection**:
   ```cpp
   // Must pass parent to avoid detecting immediate back edge
   bool hasCycle(int v, int parent) {
       visited[v] = true;
       for (int n : neighbors) {
           if (!visited[n]) {
               if (hasCycle(n, v)) return true;
           } else if (n != parent) {  // Not the edge we came from
               return true;
           }
       }
       return false;
   }
   ```

3. **Forgetting to handle disconnected graphs**:
   ```cpp
   // Must start DFS from each component
   for (int v = 0; v < n; ++v) {
       if (!visited[v]) {
           DFS(v);  // New component
       }
   }
   ```

4. **Confusing DFS tree with original graph**:
   - Tree edges are only edges used by DFS
   - Original graph may have more edges

5. **Stack overflow on deep graphs**:
   - Use iterative version for very deep graphs
   - Increase stack size if needed

## DFS vs BFS Summary

| Aspect | DFS | BFS |
|--------|-----|-----|
| Data Structure | Stack | Queue |
| Memory | O(h) height | O(w) width |
| Shortest Path | No | Yes (unweighted) |
| Cycle Detection | Yes | Yes |
| Topological Sort | Yes | Yes (Kahn's) |
| Connected Components | Yes | Yes |

## Time and Space Complexity

| Aspect | Complexity |
|--------|------------|
| Time | O(V + E) |
| Space (recursive) | O(V) for visited + O(h) call stack |
| Space (iterative) | O(V) for visited + O(V) stack |

## Visualization

```
DFS from vertex A (recursive):

    A                 A                 A
   /|\               /|\               /|\
  B C D   Step1     B C D   Step2     B C D
 /|     \          /|     \          /|     \
E F     G         E F     G         E F     G

Visit: A           Visit: A,B         Visit: A,B,E
Stack: [A]         Stack: [A,B]       Stack: [A,B,E]

Backtrack when no unvisited neighbors...
Final order: A, B, E, F, C, D, G
```

## Files Structure
```
Day60_GraphDFS/
├── CMakeLists.txt
├── README.md
├── include/
│   └── GraphDFS.h
└── src/
    └── main.cpp
```
