#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <list>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>

// ============================================================================
// Graph using Adjacency Matrix Representation
// ============================================================================
class GraphMatrix {
private:
    std::vector<std::vector<int>> matrix;
    int numVertices;
    bool isDirected;
    bool isWeighted;
    
    static constexpr int NO_EDGE = 0;
    
public:
    // Constructor: create graph with n vertices
    GraphMatrix(int n, bool directed = false, bool weighted = false)
        : numVertices(n), isDirected(directed), isWeighted(weighted) {
        // Initialize matrix with zeros (no edges)
        matrix.resize(n, std::vector<int>(n, NO_EDGE));
    }
    
    // TODO: Add an edge between vertices u and v
    // For undirected graphs, add edge in both directions
    // For weighted graphs, use weight parameter
    void addEdge(int u, int v, int weight = 1) {
        // YOUR CODE HERE
        // 1. Validate u and v are within bounds
        // 2. Set matrix[u][v] = weight (or 1 for unweighted)
        // 3. If undirected, also set matrix[v][u]
    }
    
    // TODO: Remove edge between u and v
    void removeEdge(int u, int v) {
        // YOUR CODE HERE
    }
    
    // TODO: Check if edge exists between u and v
    bool hasEdge(int u, int v) const {
        // YOUR CODE HERE
        return false;
    }
    
    // TODO: Get weight of edge (returns 0 if no edge)
    int getWeight(int u, int v) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get all neighbors of vertex v
    std::vector<int> getNeighbors(int v) const {
        std::vector<int> neighbors;
        // YOUR CODE HERE
        // Iterate through row v, add indices where matrix[v][i] != 0
        return neighbors;
    }
    
    // TODO: Get degree of vertex v
    // For directed graphs, this returns out-degree
    int getDegree(int v) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get in-degree of vertex (for directed graphs)
    int getInDegree(int v) const {
        // YOUR CODE HERE
        // Count non-zero entries in column v
        return 0;
    }
    
    // TODO: Get out-degree of vertex (for directed graphs)
    int getOutDegree(int v) const {
        // YOUR CODE HERE
        // Count non-zero entries in row v
        return 0;
    }
    
    // Get number of vertices
    int getVertexCount() const { return numVertices; }
    
    // TODO: Get number of edges
    int getEdgeCount() const {
        // YOUR CODE HERE
        // Count non-zero entries
        // For undirected, divide by 2
        return 0;
    }
    
    // Check if graph is directed
    bool directed() const { return isDirected; }
    
    // Print the adjacency matrix
    void print() const {
        std::cout << "Adjacency Matrix:" << std::endl;
        std::cout << "    ";
        for (int i = 0; i < numVertices; ++i) {
            std::cout << std::setw(3) << i;
        }
        std::cout << std::endl;
        
        for (int i = 0; i < numVertices; ++i) {
            std::cout << std::setw(3) << i << "[";
            for (int j = 0; j < numVertices; ++j) {
                std::cout << std::setw(3) << matrix[i][j];
            }
            std::cout << " ]" << std::endl;
        }
    }
    
    // Get underlying matrix (for algorithms)
    const std::vector<std::vector<int>>& getMatrix() const { return matrix; }
};


// ============================================================================
// Graph using Adjacency List Representation
// ============================================================================
class GraphList {
private:
    // Each vertex has a list of pairs: (neighbor, weight)
    std::vector<std::list<std::pair<int, int>>> adjList;
    int numVertices;
    bool isDirected;
    bool isWeighted;
    
public:
    // Constructor: create graph with n vertices
    GraphList(int n, bool directed = false, bool weighted = false)
        : numVertices(n), isDirected(directed), isWeighted(weighted) {
        adjList.resize(n);
    }
    
    // TODO: Add an edge between vertices u and v
    void addEdge(int u, int v, int weight = 1) {
        // YOUR CODE HERE
        // 1. Validate u and v
        // 2. Add v to u's adjacency list
        // 3. If undirected, add u to v's adjacency list
        // Use pair(neighbor, weight)
    }
    
    // TODO: Remove edge between u and v
    void removeEdge(int u, int v) {
        // YOUR CODE HERE
        // Remove v from u's list
        // If undirected, remove u from v's list
    }
    
    // TODO: Check if edge exists between u and v
    bool hasEdge(int u, int v) const {
        // YOUR CODE HERE
        // Search for v in u's adjacency list
        return false;
    }
    
    // TODO: Get weight of edge (returns 0 if no edge)
    int getWeight(int u, int v) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get all neighbors of vertex v (just vertex indices)
    std::vector<int> getNeighbors(int v) const {
        std::vector<int> neighbors;
        // YOUR CODE HERE
        return neighbors;
    }
    
    // TODO: Get neighbors with weights
    std::vector<std::pair<int, int>> getNeighborsWithWeights(int v) const {
        std::vector<std::pair<int, int>> result;
        // YOUR CODE HERE
        return result;
    }
    
    // TODO: Get degree of vertex v
    int getDegree(int v) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // TODO: Get in-degree (for directed graphs)
    int getInDegree(int v) const {
        // YOUR CODE HERE
        // Must iterate through all vertices' lists
        return 0;
    }
    
    // TODO: Get out-degree (for directed graphs)
    int getOutDegree(int v) const {
        // YOUR CODE HERE
        return 0;
    }
    
    // Get number of vertices
    int getVertexCount() const { return numVertices; }
    
    // TODO: Get number of edges
    int getEdgeCount() const {
        // YOUR CODE HERE
        return 0;
    }
    
    // Check if directed
    bool directed() const { return isDirected; }
    
    // Print the adjacency list
    void print() const {
        std::cout << "Adjacency List:" << std::endl;
        for (int i = 0; i < numVertices; ++i) {
            std::cout << i << ": ";
            bool first = true;
            for (const auto& [neighbor, weight] : adjList[i]) {
                if (!first) std::cout << " -> ";
                if (isWeighted) {
                    std::cout << neighbor << "(" << weight << ")";
                } else {
                    std::cout << neighbor;
                }
                first = false;
            }
            std::cout << std::endl;
        }
    }
    
    // Get underlying list (for algorithms)
    const std::vector<std::list<std::pair<int, int>>>& getAdjList() const {
        return adjList;
    }
};


// ============================================================================
// Utility Functions
// ============================================================================

// TODO: Convert adjacency matrix to adjacency list
GraphList matrixToList(const GraphMatrix& matrixGraph) {
    int n = matrixGraph.getVertexCount();
    GraphList listGraph(n, matrixGraph.directed());
    
    // YOUR CODE HERE
    
    return listGraph;
}

// TODO: Convert adjacency list to adjacency matrix
GraphMatrix listToMatrix(const GraphList& listGraph) {
    int n = listGraph.getVertexCount();
    GraphMatrix matrixGraph(n, listGraph.directed());
    
    // YOUR CODE HERE
    
    return matrixGraph;
}

// TODO: Create transpose of a directed graph (reverse all edges)
GraphList transpose(const GraphList& graph) {
    int n = graph.getVertexCount();
    GraphList transposed(n, true);
    
    // YOUR CODE HERE
    // For each edge u -> v, add edge v -> u in transposed graph
    
    return transposed;
}

#endif // GRAPH_H
