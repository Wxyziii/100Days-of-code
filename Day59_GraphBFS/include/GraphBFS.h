#ifndef GRAPH_BFS_H
#define GRAPH_BFS_H

#include <vector>
#include <list>
#include <queue>
#include <iostream>
#include <algorithm>

// ============================================================================
// Graph using Adjacency List (for BFS algorithms)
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
    
    void print() const {
        std::cout << "Graph:" << std::endl;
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
// BFS Algorithms
// ============================================================================

// TODO: Basic BFS traversal
// Returns the order in which vertices are visited
// Starting from 'start' vertex
std::vector<int> bfs(const Graph& graph, int start) {
    std::vector<int> order;
    int n = graph.getVertexCount();
    
    // YOUR CODE HERE
    // 1. Create visited array (all false initially)
    // 2. Create queue and add start vertex
    // 3. Mark start as visited
    // 4. While queue not empty:
    //    a. Dequeue vertex
    //    b. Add to order
    //    c. For each unvisited neighbor:
    //       - Mark as visited
    //       - Add to queue
    
    return order;
}

// TODO: BFS with distance tracking
// Returns distance from start to each vertex (-1 if unreachable)
std::vector<int> bfsDistances(const Graph& graph, int start) {
    int n = graph.getVertexCount();
    std::vector<int> distance(n, -1);  // -1 means unreachable
    
    // YOUR CODE HERE
    // Similar to basic BFS, but:
    // - distance[start] = 0
    // - distance[neighbor] = distance[curr] + 1
    
    return distance;
}

// TODO: Find shortest path from start to end
// Returns the path as a vector of vertices
// Returns empty vector if no path exists
std::vector<int> shortestPath(const Graph& graph, int start, int end) {
    int n = graph.getVertexCount();
    std::vector<int> predecessor(n, -1);  // To reconstruct path
    std::vector<bool> visited(n, false);
    
    // YOUR CODE HERE
    // 1. Do BFS, tracking predecessor for each vertex
    // 2. If end is reached, reconstruct path backwards
    // 3. Reverse path before returning
    
    std::vector<int> path;
    return path;
}

// TODO: BFS traversal returning vertices grouped by level
// level[i] contains all vertices at distance i from start
std::vector<std::vector<int>> bfsLevels(const Graph& graph, int start) {
    std::vector<std::vector<int>> levels;
    int n = graph.getVertexCount();
    
    // YOUR CODE HERE
    // Hint: Process one level at a time
    // Track how many nodes are in current level before processing
    
    return levels;
}

// TODO: Find all connected components
// Returns a vector where result[i] = component ID of vertex i
// Also returns the total number of components
std::pair<std::vector<int>, int> findConnectedComponents(const Graph& graph) {
    int n = graph.getVertexCount();
    std::vector<int> component(n, -1);  // -1 = unassigned
    int numComponents = 0;
    
    // YOUR CODE HERE
    // For each unvisited vertex, start a new BFS
    // Assign all vertices found in that BFS to the same component
    
    return {component, numComponents};
}

// TODO: Check if graph is bipartite (can be 2-colored)
// Returns true if bipartite, false otherwise
// Also fills 'colors' vector with the 2-coloring (0 or 1) if bipartite
bool isBipartite(const Graph& graph, std::vector<int>& colors) {
    int n = graph.getVertexCount();
    colors.assign(n, -1);  // -1 = uncolored
    
    // YOUR CODE HERE
    // 1. Try to 2-color the graph using BFS
    // 2. Start vertex gets color 0
    // 3. All neighbors get opposite color
    // 4. If we find a neighbor with same color, not bipartite
    // 5. Handle disconnected components
    
    return true;
}

// TODO: Find all vertices within distance k from start
std::vector<int> verticesWithinDistance(const Graph& graph, int start, int k) {
    std::vector<int> result;
    
    // YOUR CODE HERE
    // BFS but only add vertices with distance <= k
    
    return result;
}

// ============================================================================
// Bonus: Advanced BFS Algorithms
// ============================================================================

// TODO: Multi-source BFS
// Find shortest distance to nearest source for each vertex
// sources: list of starting vertices
std::vector<int> multiSourceBFS(const Graph& graph, const std::vector<int>& sources) {
    int n = graph.getVertexCount();
    std::vector<int> distance(n, -1);
    
    // YOUR CODE HERE
    // Start by adding ALL sources to queue with distance 0
    
    return distance;
}

// TODO: Check if path exists between any pair from set A to set B
bool pathExistsBetweenSets(const Graph& graph, 
                           const std::vector<int>& setA, 
                           const std::vector<int>& setB) {
    // YOUR CODE HERE
    // Use multi-source BFS from setA
    // Check if any vertex in setB is reachable
    
    return false;
}

// TODO: Find the "center" of the graph
// The vertex that minimizes maximum distance to any other vertex
int findGraphCenter(const Graph& graph) {
    // YOUR CODE HERE
    // Run BFS from each vertex
    // Track eccentricity (max distance) for each
    // Return vertex with minimum eccentricity
    
    return 0;
}

#endif // GRAPH_BFS_H
