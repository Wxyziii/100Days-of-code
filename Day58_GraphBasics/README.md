# Day 58: Graph - Adjacency List & Matrix Representation

## Learning Objectives
- Understand graph terminology and concepts
- Implement adjacency matrix representation
- Implement adjacency list representation
- Compare space and time complexity of both representations
- Handle directed and undirected graphs
- Implement weighted and unweighted graphs

## Concepts

### What is a Graph?

A **graph** G = (V, E) consists of:
- **V**: A set of vertices (nodes)
- **E**: A set of edges connecting vertices

```
Graph Example:
    0 --- 1
    |   / |
    |  /  |
    | /   |
    2 --- 3

V = {0, 1, 2, 3}
E = {(0,1), (0,2), (1,2), (1,3), (2,3)}
```

### Graph Terminology

| Term | Definition |
|------|------------|
| **Vertex (Node)** | A point in the graph |
| **Edge** | Connection between two vertices |
| **Adjacent** | Two vertices connected by an edge |
| **Degree** | Number of edges connected to a vertex |
| **Path** | Sequence of vertices connected by edges |
| **Cycle** | Path that starts and ends at same vertex |
| **Connected** | Path exists between any two vertices |
| **Component** | Maximal connected subgraph |

### Types of Graphs

**By Direction:**
- **Undirected**: Edges have no direction (A—B means both can reach each other)
- **Directed (Digraph)**: Edges have direction (A→B doesn't mean B→A)

**By Weight:**
- **Unweighted**: All edges have same "cost"
- **Weighted**: Edges have associated weights/costs

```
Undirected:        Directed:         Weighted:
  A --- B           A → B            A --5-- B
  |     |           ↑   ↓            |       |
  C --- D           C ← D            2       3
                                     |       |
                                     C --1-- D
```

### Representation 1: Adjacency Matrix

A 2D array where `matrix[i][j] = 1` if edge exists between i and j.

```
Graph:               Adjacency Matrix:
    0 --- 1              0  1  2  3
    |   / |          0 [ 0  1  1  0 ]
    |  /  |          1 [ 1  0  1  1 ]
    | /   |          2 [ 1  1  0  1 ]
    2 --- 3          3 [ 0  1  1  0 ]
```

**For weighted graphs**: Store weight instead of 1, use ∞ or special value for no edge.

**Pros:**
- O(1) edge lookup
- Simple implementation
- Good for dense graphs

**Cons:**
- O(V²) space always
- Adding vertex requires resizing
- Iterating neighbors is O(V)

### Representation 2: Adjacency List

Each vertex stores a list of its neighbors.

```
Graph:               Adjacency List:
    0 --- 1          0: [1, 2]
    |   / |          1: [0, 2, 3]
    |  /  |          2: [0, 1, 3]
    | /   |          3: [1, 2]
    2 --- 3
```

**For weighted graphs**: Store pairs of (neighbor, weight).

**Pros:**
- O(V + E) space (efficient for sparse graphs)
- Easy to iterate neighbors
- Adding vertex is easy

**Cons:**
- O(degree) edge lookup
- More complex implementation

### Space Complexity Comparison

| Representation | Space |
|---------------|-------|
| Adjacency Matrix | O(V²) |
| Adjacency List | O(V + E) |

For sparse graphs (E << V²), adjacency list is much better.
For dense graphs (E ≈ V²), both are similar.

### Degree Calculation

**Undirected graph:**
- Degree of v = number of edges connected to v

**Directed graph:**
- **In-degree**: Number of edges coming INTO vertex
- **Out-degree**: Number of edges going OUT of vertex

## Tasks

### Task 1: Implement Adjacency Matrix Graph
Create a graph class using adjacency matrix:
- `addVertex()` - Add a new vertex
- `addEdge(u, v)` - Add edge between u and v
- `removeEdge(u, v)` - Remove edge
- `hasEdge(u, v)` - Check if edge exists
- `getNeighbors(v)` - Get all adjacent vertices

### Task 2: Implement Adjacency List Graph
Create a graph class using adjacency list:
- Same operations as above
- Use `vector<list<int>>` or `unordered_map<int, list<int>>`

### Task 3: Support Weighted Edges
Extend both implementations to support weighted edges:
- `addEdge(u, v, weight)`
- `getWeight(u, v)`
- `updateWeight(u, v, newWeight)`

### Task 4: Support Directed Graphs
Modify implementations to handle directed graphs:
- `addDirectedEdge(u, v)` - Only u→v, not v→u
- Calculate in-degree and out-degree

### Task 5: Graph Analysis
Implement utility functions:
- `vertexCount()` - Number of vertices
- `edgeCount()` - Number of edges
- `getDegree(v)` - Degree of vertex
- `isConnected(u, v)` - Are u and v neighbors?

## Example Usage

```cpp
// Adjacency Matrix Graph
GraphMatrix graph(5);  // 5 vertices: 0-4

graph.addEdge(0, 1);
graph.addEdge(0, 2);
graph.addEdge(1, 2);
graph.addEdge(1, 3);
graph.addEdge(2, 3);
graph.addEdge(3, 4);

graph.printMatrix();
// Output:
//   0 1 2 3 4
// 0[0 1 1 0 0]
// 1[1 0 1 1 0]
// 2[1 1 0 1 0]
// 3[0 1 1 0 1]
// 4[0 0 0 1 0]

std::cout << "Neighbors of 1: ";
for (int n : graph.getNeighbors(1)) {
    std::cout << n << " ";  // 0 2 3
}

// Adjacency List Graph
GraphList graph2(5);
graph2.addEdge(0, 1);
graph2.addEdge(0, 2);
// ...

graph2.printList();
// Output:
// 0: 1 -> 2
// 1: 0 -> 2 -> 3
// 2: 0 -> 1 -> 3
// 3: 1 -> 2 -> 4
// 4: 3
```

## Bonus Challenges

1. **Dynamic Vertices**: Support adding/removing vertices after construction

2. **Graph Serialization**: Save graph to file and load it back

3. **Transpose Graph**: For directed graph, create transpose (reverse all edges)

4. **Bipartite Check**: Check if graph is bipartite (can be 2-colored)

5. **Convert Between Representations**: Matrix ↔ List conversion

## Common Mistakes

1. **Off-by-one in matrix indexing**:
   ```cpp
   // If vertices are 1-indexed but array is 0-indexed
   matrix[u][v] // Make sure u and v are valid indices
   ```

2. **Double-counting edges in undirected graphs**:
   ```cpp
   // Undirected: add edge in both directions
   void addEdge(int u, int v) {
       matrix[u][v] = 1;
       matrix[v][u] = 1;  // Don't forget this!
   }
   ```

3. **Not handling self-loops**:
   ```cpp
   // Edge from vertex to itself
   if (u == v) { /* Handle or reject */ }
   ```

4. **Memory issues with large graphs**:
   ```cpp
   // Matrix for 10000 vertices = 10000² = 100 million entries!
   // Use adjacency list for sparse graphs
   ```

5. **Forgetting to check bounds**:
   ```cpp
   void addEdge(int u, int v) {
       if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
           throw std::out_of_range("Invalid vertex");
       }
       // ...
   }
   ```

## When to Use Which Representation

| Use Case | Best Representation |
|----------|---------------------|
| Dense graph (many edges) | Matrix |
| Sparse graph (few edges) | List |
| Frequent edge existence checks | Matrix |
| Frequent neighbor iteration | List |
| Small graph (< 1000 vertices) | Either |
| Large graph | List |
| Graph algorithms (BFS, DFS) | List |

## Files Structure
```
Day58_GraphBasics/
├── CMakeLists.txt
├── README.md
├── include/
│   └── Graph.h
└── src/
    └── main.cpp
```
