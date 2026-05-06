# Day 59: Graph - Breadth First Search (BFS)

## Learning Objectives
- Understand the BFS algorithm and its properties
- Implement BFS using a queue
- Find shortest path in unweighted graphs
- Use BFS to solve graph problems
- Understand level-order traversal connection

## Concepts

### What is BFS?

**Breadth First Search** explores a graph level by level, visiting all neighbors before moving deeper. It uses a **queue** (FIFO) to track which vertex to visit next.

```
Starting from vertex 0:

    0 --- 1 --- 4
    |     |
    2 --- 3

BFS order: 0 → 1, 2 → 3, 4
Level 0: {0}
Level 1: {1, 2}
Level 2: {3, 4}
```

### BFS Algorithm

```cpp
void BFS(Graph& graph, int start) {
    vector<bool> visited(n, false);
    queue<int> q;
    
    visited[start] = true;
    q.push(start);
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        process(curr);  // Visit the vertex
        
        for (int neighbor : graph.getNeighbors(curr)) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}
```

### Why BFS Finds Shortest Path

In an **unweighted graph**, BFS guarantees the shortest path because:
1. It explores vertices in order of distance from source
2. First time a vertex is visited, it's via the shortest path
3. All edges have equal weight (1)

```
Find shortest path from 0 to 4:

    0 --- 1 --- 4
    |   / |
    2 --- 3

BFS from 0:
- Level 0: Visit 0
- Level 1: Visit 1, 2 (distance 1 from 0)
- Level 2: Visit 3, 4 (distance 2 from 0)

Shortest path 0→4: 0 → 1 → 4 (length 2)
```

### Tracking Distance and Path

To find actual shortest path, track predecessors:

```cpp
void BFSWithPath(Graph& graph, int start) {
    vector<int> distance(n, -1);    // -1 = not visited
    vector<int> predecessor(n, -1); // To reconstruct path
    queue<int> q;
    
    distance[start] = 0;
    q.push(start);
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        for (int neighbor : graph.getNeighbors(curr)) {
            if (distance[neighbor] == -1) {  // Not visited
                distance[neighbor] = distance[curr] + 1;
                predecessor[neighbor] = curr;
                q.push(neighbor);
            }
        }
    }
}
```

### BFS Applications

1. **Shortest path in unweighted graph**
2. **Level-order traversal of trees**
3. **Finding connected components**
4. **Cycle detection** (in undirected graphs)
5. **Bipartite graph checking** (2-coloring)
6. **Finding all nodes within distance k**
7. **Web crawlers** (explore pages by link distance)
8. **Social network friend suggestions** (friends of friends)

### BFS vs DFS Comparison

| Property | BFS | DFS |
|----------|-----|-----|
| Data structure | Queue | Stack/Recursion |
| Space | O(V) worst case | O(h) where h=height |
| Shortest path | Yes (unweighted) | No |
| Complete | Yes | Yes |
| Memory | More (wide graphs) | Less (deep graphs) |

## Tasks

### Task 1: Implement Basic BFS
Implement BFS traversal that:
- Visits all reachable vertices from a starting vertex
- Returns the order in which vertices were visited
- Marks visited vertices to avoid cycles

### Task 2: Find Shortest Path
Implement BFS that finds shortest path between two vertices:
- Return the path as a sequence of vertices
- Return the distance (path length)
- Handle case where no path exists

### Task 3: BFS with Levels
Implement BFS that tracks level information:
- Return vertices grouped by their distance from source
- Useful for "all vertices within k steps" queries

### Task 4: Connected Components
Use BFS to find all connected components:
- Return number of components
- Return which component each vertex belongs to

### Task 5: Bipartite Check
Use BFS to check if graph is bipartite (2-colorable):
- Try to color vertices with 2 colors
- Adjacent vertices must have different colors
- If impossible, graph is not bipartite

## Example Usage

```cpp
GraphList graph(6);
graph.addEdge(0, 1);
graph.addEdge(0, 2);
graph.addEdge(1, 3);
graph.addEdge(2, 3);
graph.addEdge(3, 4);
graph.addEdge(4, 5);

// Basic BFS traversal
auto order = bfs(graph, 0);
// order: [0, 1, 2, 3, 4, 5]

// Shortest path
auto path = shortestPath(graph, 0, 5);
// path: [0, 1, 3, 4, 5] or [0, 2, 3, 4, 5] (both length 4)

int distance = shortestDistance(graph, 0, 5);
// distance: 4

// BFS by levels
auto levels = bfsLevels(graph, 0);
// levels: [[0], [1, 2], [3], [4], [5]]

// Check bipartite
bool isBipartite = checkBipartite(graph);
```

## Bonus Challenges

1. **Multi-source BFS**: Start BFS from multiple sources simultaneously
   - Useful for "nearest X" problems

2. **0-1 BFS**: Handle graphs with edge weights 0 or 1
   - Use deque instead of queue

3. **Bidirectional BFS**: Search from both start and end
   - Meet in the middle for faster results

4. **Word Ladder**: Transform one word to another changing one letter at a time
   - Classic BFS problem

5. **Maze Solving**: Find shortest path through a grid maze

## Common Mistakes

1. **Marking visited too late**:
   ```cpp
   // WRONG: May add same vertex multiple times
   while (!q.empty()) {
       int curr = q.front();
       q.pop();
       visited[curr] = true;  // Too late!
       for (int neighbor : getNeighbors(curr)) {
           if (!visited[neighbor]) {
               q.push(neighbor);  // Might be added multiple times
           }
       }
   }
   
   // CORRECT: Mark when adding to queue
   while (!q.empty()) {
       int curr = q.front();
       q.pop();
       for (int neighbor : getNeighbors(curr)) {
           if (!visited[neighbor]) {
               visited[neighbor] = true;  // Mark immediately
               q.push(neighbor);
           }
       }
   }
   ```

2. **Forgetting to handle disconnected graphs**:
   ```cpp
   // Run BFS from each unvisited vertex to cover all components
   for (int v = 0; v < n; ++v) {
       if (!visited[v]) {
           BFS(graph, v);  // Start new component
       }
   }
   ```

3. **Wrong path reconstruction**:
   ```cpp
   // Build path backwards from destination to source
   vector<int> getPath(vector<int>& pred, int start, int end) {
       vector<int> path;
       for (int curr = end; curr != -1; curr = pred[curr]) {
           path.push_back(curr);
       }
       reverse(path.begin(), path.end());
       return path;
   }
   ```

4. **Not handling unreachable vertices**:
   ```cpp
   if (distance[destination] == -1) {
       return {}; // No path exists
   }
   ```

## Time and Space Complexity

| Aspect | Complexity |
|--------|------------|
| Time | O(V + E) |
| Space (visited array) | O(V) |
| Space (queue) | O(V) worst case |

Where V = vertices, E = edges

## Visualization

```
BFS from vertex A:

Initial:           Step 1:            Step 2:            Step 3:
Queue: [A]         Queue: [B, C]      Queue: [C, D, E]   Queue: [D, E, F]
Visited: {A}       Visited: {A,B,C}   Visited: +{D,E}    Visited: +{F}

    A                 A                 A                 A
   / \               / \               / \               / \
  B   C             B   C             B   C             B   C
 /|   |\           /|   |\           /|   |\           /|   |\
D E   F G         D E   F G         D E   F G         D E   F G
```

## Files Structure
```
Day59_GraphBFS/
├── CMakeLists.txt
├── README.md
├── include/
│   └── GraphBFS.h
└── src/
    └── main.cpp
```
