#include <iostream>
#include "Graph.h"

// Test adjacency matrix basic operations
void testMatrixBasics() {
    std::cout << "=== Test Adjacency Matrix Basics ===" << std::endl;
    
    // Create undirected graph with 5 vertices
    GraphMatrix graph(5);
    
    // Build this graph:
    //    0 --- 1
    //    |   / |
    //    |  /  |
    //    | /   |
    //    2 --- 3 --- 4
    
    std::cout << "Building graph..." << std::endl;
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    
    graph.print();
    
    std::cout << "\nVertices: " << graph.getVertexCount() << std::endl;
    std::cout << "Edges: " << graph.getEdgeCount() << std::endl;
    
    // Test edge queries
    std::cout << "\nEdge queries:" << std::endl;
    std::cout << "Has edge 0-1: " << (graph.hasEdge(0, 1) ? "yes" : "no") << std::endl;
    std::cout << "Has edge 0-3: " << (graph.hasEdge(0, 3) ? "yes" : "no") << std::endl;
    
    // Test neighbors
    std::cout << "\nNeighbors of vertex 1: ";
    for (int n : graph.getNeighbors(1)) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
    
    // Test degree
    std::cout << "\nDegree of vertex 1: " << graph.getDegree(1) << std::endl;
    std::cout << "Degree of vertex 4: " << graph.getDegree(4) << std::endl;
    
    std::cout << std::endl;
}

// Test adjacency list basic operations
void testListBasics() {
    std::cout << "=== Test Adjacency List Basics ===" << std::endl;
    
    // Create same graph using adjacency list
    GraphList graph(5);
    
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    
    graph.print();
    
    std::cout << "\nVertices: " << graph.getVertexCount() << std::endl;
    std::cout << "Edges: " << graph.getEdgeCount() << std::endl;
    
    // Test edge queries
    std::cout << "\nEdge queries:" << std::endl;
    std::cout << "Has edge 0-1: " << (graph.hasEdge(0, 1) ? "yes" : "no") << std::endl;
    std::cout << "Has edge 0-3: " << (graph.hasEdge(0, 3) ? "yes" : "no") << std::endl;
    
    // Test neighbors
    std::cout << "\nNeighbors of vertex 1: ";
    for (int n : graph.getNeighbors(1)) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// Test directed graph
void testDirectedGraph() {
    std::cout << "=== Test Directed Graph ===" << std::endl;
    
    // Directed graph
    //    0 → 1 → 3
    //    ↓ ↗ ↓
    //    2 → 4
    
    GraphList graph(5, true);  // directed = true
    
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(2, 1);
    graph.addEdge(2, 4);
    
    graph.print();
    
    // Test in-degree and out-degree
    std::cout << "\nDegrees:" << std::endl;
    for (int v = 0; v < graph.getVertexCount(); ++v) {
        std::cout << "Vertex " << v << ": in=" << graph.getInDegree(v) 
                  << ", out=" << graph.getOutDegree(v) << std::endl;
    }
    
    // Test edge direction
    std::cout << "\nEdge direction test:" << std::endl;
    std::cout << "Has edge 0→1: " << (graph.hasEdge(0, 1) ? "yes" : "no") << std::endl;
    std::cout << "Has edge 1→0: " << (graph.hasEdge(1, 0) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test weighted graph
void testWeightedGraph() {
    std::cout << "=== Test Weighted Graph ===" << std::endl;
    
    // Weighted graph
    GraphList graph(4, false, true);  // undirected, weighted
    
    //     0 --5-- 1
    //     |       |
    //     2       3
    //     |       |
    //     3 --1-- 2
    
    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 3, 2);
    graph.addEdge(1, 2, 3);
    graph.addEdge(3, 2, 1);
    
    graph.print();
    
    // Test weight retrieval
    std::cout << "\nWeights:" << std::endl;
    std::cout << "Weight 0-1: " << graph.getWeight(0, 1) << std::endl;
    std::cout << "Weight 3-2: " << graph.getWeight(3, 2) << std::endl;
    std::cout << "Weight 0-2: " << graph.getWeight(0, 2) << " (no edge)" << std::endl;
    
    // Get neighbors with weights
    std::cout << "\nNeighbors of 0 with weights:" << std::endl;
    for (auto [neighbor, weight] : graph.getNeighborsWithWeights(0)) {
        std::cout << "  -> " << neighbor << " (weight: " << weight << ")" << std::endl;
    }
    
    std::cout << std::endl;
}

// Test edge removal
void testEdgeRemoval() {
    std::cout << "=== Test Edge Removal ===" << std::endl;
    
    GraphList graph(4);
    
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    
    std::cout << "Before removal:" << std::endl;
    graph.print();
    
    // Remove edge 1-2
    std::cout << "\nRemoving edge 1-2..." << std::endl;
    graph.removeEdge(1, 2);
    
    std::cout << "After removal:" << std::endl;
    graph.print();
    
    std::cout << "Has edge 1-2: " << (graph.hasEdge(1, 2) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test conversion between representations
void testConversion() {
    std::cout << "=== Test Representation Conversion ===" << std::endl;
    
    // Create matrix graph
    GraphMatrix matGraph(4);
    matGraph.addEdge(0, 1);
    matGraph.addEdge(0, 2);
    matGraph.addEdge(1, 3);
    matGraph.addEdge(2, 3);
    
    std::cout << "Original (Matrix):" << std::endl;
    matGraph.print();
    
    // Convert to list
    GraphList listGraph = matrixToList(matGraph);
    std::cout << "\nConverted to List:" << std::endl;
    listGraph.print();
    
    // Convert back to matrix
    GraphMatrix matGraph2 = listToMatrix(listGraph);
    std::cout << "\nConverted back to Matrix:" << std::endl;
    matGraph2.print();
    
    std::cout << std::endl;
}

// Test graph transpose
void testTranspose() {
    std::cout << "=== Test Graph Transpose ===" << std::endl;
    
    // Directed graph
    GraphList graph(4, true);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    
    std::cout << "Original directed graph:" << std::endl;
    graph.print();
    
    GraphList transposed = transpose(graph);
    std::cout << "\nTransposed graph:" << std::endl;
    transposed.print();
    
    std::cout << std::endl;
}

// Compare matrix vs list performance characteristics
void compareRepresentations() {
    std::cout << "=== Compare Representations ===" << std::endl;
    
    const int n = 1000;
    const int edges = 5000;  // Sparse graph
    
    std::cout << "Creating " << n << " vertex graph with " << edges << " edges..." << std::endl;
    
    // This is a demonstration - actual implementation depends on your code
    std::cout << "\nSpace Comparison:" << std::endl;
    std::cout << "  Matrix: " << n << " x " << n << " = " << (n * n) << " cells" << std::endl;
    std::cout << "  List: ~" << (n + 2 * edges) << " entries (V + 2E for undirected)" << std::endl;
    std::cout << "  Space saved by list: " << (100 - (100.0 * (n + 2 * edges) / (n * n))) << "%" << std::endl;
    
    std::cout << "\nTime Complexity:" << std::endl;
    std::cout << "  Edge lookup - Matrix: O(1), List: O(degree)" << std::endl;
    std::cout << "  Get neighbors - Matrix: O(V), List: O(degree)" << std::endl;
    std::cout << "  Add edge - Matrix: O(1), List: O(1)" << std::endl;
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    // Empty graph
    GraphList empty(0);
    std::cout << "Empty graph:" << std::endl;
    empty.print();
    
    // Single vertex
    GraphList single(1);
    std::cout << "\nSingle vertex graph:" << std::endl;
    single.print();
    std::cout << "Degree of vertex 0: " << single.getDegree(0) << std::endl;
    
    // Self-loop (if supported)
    GraphList selfLoop(3);
    selfLoop.addEdge(0, 1);
    // selfLoop.addEdge(1, 1);  // Uncomment if self-loops supported
    selfLoop.addEdge(1, 2);
    std::cout << "\nGraph (self-loops may or may not be supported):" << std::endl;
    selfLoop.print();
    
    // Disconnected graph
    GraphList disconnected(6);
    disconnected.addEdge(0, 1);
    disconnected.addEdge(1, 2);
    disconnected.addEdge(3, 4);  // Separate component
    std::cout << "\nDisconnected graph:" << std::endl;
    disconnected.print();
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 58: Graph - Adjacency List & Matrix" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;
    
    testMatrixBasics();
    testListBasics();
    testDirectedGraph();
    testWeightedGraph();
    testEdgeRemoval();
    testConversion();
    testTranspose();
    compareRepresentations();
    testEdgeCases();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
