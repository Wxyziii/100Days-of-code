#ifndef GRAPH_DFS_H
#define GRAPH_DFS_H

#include <vector>
#include <list>
#include <stack>
#include <iostream>
#include <algorithm>

// ============================================================================
// Graph using Adjacency List (for DFS algorithms)
// ============================================================================
class Graph {
private:
    std::vector<std::list<int>> adjList;
    int numVertices;
    bool isDirected;
    
public:
    Graph(int n, bool directed = false) 
        : numVertices(n), isDirected(directed) {
        adjList.resize(n);
    }
    
    void addEdge(int u, int v) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) return;
        adjList[u].push_back(v);
        if (!isDirected) {
            adjList[v].push_back(u);
        }
    }
    
    std::vector<int> getNeighbors(int v) const {
        if (v < 0 || v >= numVertices) return {};
        return std::vector<int>(adjList[v].begin(), adjList[v].end());
    }
    
    int getVertexCount() const { return numVertices; }
    bool directed() const { return isDirected; }
    
    void print() const {
        std::cout << "Graph (" << (isDirected ? "directed" : "undirected") << "):" << std::endl;
        for (int i = 0; i < numVertices; ++i) {
            std::cout << i << ": ";
            for (int neighbor : adjList[i]) {
                std::cout << neighbor << " ";
            }
            std::cout << std::endl;
        }
    }
};

// ============================================================================
// DFS Algorithms
// ============================================================================

// Helper for recursive DFS
void dfsRecursiveHelper(const Graph& graph, int v, 
                        std::vector<bool>& visited, 
                        std::vector<int>& order) {
    // YOUR CODE HERE
    // 1. Mark v as visited
    // 2. Add v to order
    // 3. For each unvisited neighbor, recursively call DFS
}

// TODO: Recursive DFS traversal
// Returns the order in which vertices are visited
std::vector<int> dfsRecursive(const Graph& graph, int start) {
    std::vector<int> order;
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    
    // YOUR CODE HERE
    // Call helper function
    
    return order;
}

// TODO: Iterative DFS using explicit stack
std::vector<int> dfsIterative(const Graph& graph, int start) {
    std::vector<int> order;
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    std::stack<int> s;
    
    // YOUR CODE HERE
    // 1. Push start to stack
    // 2. While stack not empty:
    //    a. Pop vertex
    //    b. If already visited, skip
    //    c. Mark as visited, add to order
    //    d. Push all unvisited neighbors
    
    return order;
}

// TODO: DFS that visits all components (for disconnected graphs)
std::vector<int> dfsAll(const Graph& graph) {
    std::vector<int> order;
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    
    // YOUR CODE HERE
    // For each vertex, if not visited, start new DFS
    
    return order;
}

// ============================================================================
// Cycle Detection
// ============================================================================

// Helper for undirected cycle detection
bool hasCycleUndirectedHelper(const Graph& graph, int v, int parent,
                              std::vector<bool>& visited) {
    // YOUR CODE HERE
    // 1. Mark v as visited
    // 2. For each neighbor:
    //    a. If not visited, recurse
    //    b. If visited and not parent, cycle found!
    return false;
}

// TODO: Detect cycle in undirected graph
bool hasCycleUndirected(const Graph& graph) {
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    
    // YOUR CODE HERE
    // Check all components
    
    return false;
}

// Color states for directed graph cycle detection
enum class Color { WHITE, GRAY, BLACK };

// Helper for directed cycle detection
bool hasCycleDirectedHelper(const Graph& graph, int v, std::vector<Color>& color) {
    // YOUR CODE HERE
    // 1. Mark v as GRAY (being processed)
    // 2. For each neighbor:
    //    a. If GRAY, cycle found (back edge!)
    //    b. If WHITE, recurse
    // 3. Mark v as BLACK (done)
    return false;
}

// TODO: Detect cycle in directed graph
bool hasCycleDirected(const Graph& graph) {
    int n = graph.getVertexCount();
    std::vector<Color> color(n, Color::WHITE);
    
    // YOUR CODE HERE
    
    return false;
}

// ============================================================================
// Topological Sort
// ============================================================================

// Helper for topological sort
void topoSortHelper(const Graph& graph, int v, 
                    std::vector<bool>& visited,
                    std::stack<int>& result) {
    // YOUR CODE HERE
    // 1. Mark visited
    // 2. Recurse on all unvisited neighbors
    // 3. After processing all neighbors, push v to stack
}

// TODO: Topological sort using DFS
// Returns empty vector if graph has a cycle
std::vector<int> topologicalSort(const Graph& graph) {
    std::vector<int> result;
    
    // Check for cycle first (topo sort only valid for DAG)
    if (hasCycleDirected(graph)) {
        return {};  // Graph has cycle, cannot topologically sort
    }
    
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    std::stack<int> s;
    
    // YOUR CODE HERE
    // 1. DFS from each unvisited vertex
    // 2. Pop all from stack to get result
    
    return result;
}

// ============================================================================
// Path Finding
// ============================================================================

// TODO: Check if path exists between start and end
bool pathExists(const Graph& graph, int start, int end) {
    // YOUR CODE HERE
    // Simple DFS to check reachability
    return false;
}

// TODO: Find any path from start to end
// Returns empty vector if no path exists
std::vector<int> findPath(const Graph& graph, int start, int end) {
    std::vector<int> path;
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    
    // YOUR CODE HERE
    // Use DFS with path tracking
    // When we find end, construct path from predecessors
    
    return path;
}

// Helper for finding all paths
void findAllPathsHelper(const Graph& graph, int curr, int end,
                        std::vector<bool>& visited,
                        std::vector<int>& currentPath,
                        std::vector<std::vector<int>>& allPaths) {
    // YOUR CODE HERE
    // 1. Add curr to current path
    // 2. If curr == end, save current path
    // 3. Otherwise, recurse on unvisited neighbors
    // 4. Backtrack: remove curr from path and unmark visited
}

// TODO: Find all paths from start to end
std::vector<std::vector<int>> findAllPaths(const Graph& graph, int start, int end) {
    std::vector<std::vector<int>> allPaths;
    int n = graph.getVertexCount();
    std::vector<bool> visited(n, false);
    std::vector<int> currentPath;
    
    // YOUR CODE HERE
    
    return allPaths;
}

// ============================================================================
// Connected Components (DFS version)
// ============================================================================

// TODO: Find connected components using DFS
// Returns pair of (component assignment, number of components)
std::pair<std::vector<int>, int> findConnectedComponentsDFS(const Graph& graph) {
    int n = graph.getVertexCount();
    std::vector<int> component(n, -1);
    int numComponents = 0;
    
    // YOUR CODE HERE
    // For each unvisited vertex, start new DFS
    // Assign all vertices found to same component
    
    return {component, numComponents};
}

// ============================================================================
// Bonus: Advanced DFS Applications
// ============================================================================

// TODO: Find all vertices reachable from start
std::vector<int> reachableVertices(const Graph& graph, int start) {
    std::vector<int> reachable;
    // YOUR CODE HERE
    return reachable;
}

// TODO: Count number of paths from start to end (not finding actual paths)
int countPaths(const Graph& graph, int start, int end) {
    // YOUR CODE HERE
    // Use memoization for efficiency on DAGs
    return 0;
}

// TODO: Check if graph is a tree
// A tree is a connected, acyclic undirected graph
bool isTree(const Graph& graph) {
    // YOUR CODE HERE
    // Must be:
    // 1. Connected (one component)
    // 2. Acyclic
    // 3. |E| = |V| - 1
    return false;
}

#endif // GRAPH_DFS_H
