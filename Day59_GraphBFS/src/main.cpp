#include <iostream>
#include <vector>
#include "GraphBFS.h"

// Helper to print a vector
template <typename T>
void printVector(const std::vector<T>& vec, const std::string& label) {
    std::cout << label << ": [";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i];
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << "]" << std::endl;
}

// Build a sample graph for testing
//    0 --- 1 --- 4
//    |   / |     |
//    |  /  |     |
//    | /   |     |
//    2 --- 3 --- 5
Graph buildSampleGraph() {
    Graph graph(6);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(2, 3);
    graph.addEdge(3, 5);
    graph.addEdge(4, 5);
    return graph;
}

// Test basic BFS traversal
void testBasicBFS() {
    std::cout << "=== Test Basic BFS Traversal ===" << std::endl;
    
    Graph graph = buildSampleGraph();
    graph.print();
    
    std::cout << "\nBFS starting from vertex 0:" << std::endl;
    auto order = bfs(graph, 0);
    printVector(order, "Visit order");
    
    std::cout << "\nBFS starting from vertex 5:" << std::endl;
    order = bfs(graph, 5);
    printVector(order, "Visit order");
    
    std::cout << std::endl;
}

// Test BFS with distances
void testBFSDistances() {
    std::cout << "=== Test BFS Distances ===" << std::endl;
    
    Graph graph = buildSampleGraph();
    
    std::cout << "Distances from vertex 0:" << std::endl;
    auto distances = bfsDistances(graph, 0);
    for (int i = 0; i < graph.getVertexCount(); ++i) {
        std::cout << "  Vertex " << i << ": distance = " << distances[i] << std::endl;
    }
    
    std::cout << "\nDistances from vertex 5:" << std::endl;
    distances = bfsDistances(graph, 5);
    for (int i = 0; i < graph.getVertexCount(); ++i) {
        std::cout << "  Vertex " << i << ": distance = " << distances[i] << std::endl;
    }
    
    std::cout << std::endl;
}

// Test shortest path finding
void testShortestPath() {
    std::cout << "=== Test Shortest Path ===" << std::endl;
    
    Graph graph = buildSampleGraph();
    
    // Find path from 0 to 5
    std::cout << "Shortest path from 0 to 5:" << std::endl;
    auto path = shortestPath(graph, 0, 5);
    if (path.empty()) {
        std::cout << "  No path found" << std::endl;
    } else {
        std::cout << "  Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " -> ";
        }
        std::cout << " (length: " << path.size() - 1 << ")" << std::endl;
    }
    
    // Find path from 0 to 4
    std::cout << "\nShortest path from 0 to 4:" << std::endl;
    path = shortestPath(graph, 0, 4);
    if (path.empty()) {
        std::cout << "  No path found" << std::endl;
    } else {
        std::cout << "  Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " -> ";
        }
        std::cout << " (length: " << path.size() - 1 << ")" << std::endl;
    }
    
    std::cout << std::endl;
}

// Test BFS by levels
void testBFSLevels() {
    std::cout << "=== Test BFS Levels ===" << std::endl;
    
    Graph graph = buildSampleGraph();
    
    auto levels = bfsLevels(graph, 0);
    
    std::cout << "BFS levels from vertex 0:" << std::endl;
    for (size_t i = 0; i < levels.size(); ++i) {
        std::cout << "  Level " << i << ": ";
        for (int v : levels[i]) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    }
    
    std::cout << std::endl;
}

// Test connected components
void testConnectedComponents() {
    std::cout << "=== Test Connected Components ===" << std::endl;
    
    // Create a disconnected graph
    Graph graph(8);
    // Component 0: vertices 0, 1, 2
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    // Component 1: vertices 3, 4, 5
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    // Component 2: vertices 6, 7
    graph.addEdge(6, 7);
    
    graph.print();
    
    auto [components, numComponents] = findConnectedComponents(graph);
    
    std::cout << "\nNumber of components: " << numComponents << std::endl;
    std::cout << "Component assignment:" << std::endl;
    for (int i = 0; i < graph.getVertexCount(); ++i) {
        std::cout << "  Vertex " << i << ": component " << components[i] << std::endl;
    }
    
    std::cout << std::endl;
}

// Test bipartite checking
void testBipartite() {
    std::cout << "=== Test Bipartite Check ===" << std::endl;
    
    // Bipartite graph (like a tree or even cycle)
    //    0 --- 1
    //    |     |
    //    2 --- 3
    Graph bipartite(4);
    bipartite.addEdge(0, 1);
    bipartite.addEdge(0, 2);
    bipartite.addEdge(1, 3);
    bipartite.addEdge(2, 3);
    
    std::cout << "Graph 1 (square - even cycle):" << std::endl;
    bipartite.print();
    
    std::vector<int> colors1;
    bool isBip1 = isBipartite(bipartite, colors1);
    std::cout << "Is bipartite: " << (isBip1 ? "yes" : "no") << std::endl;
    if (isBip1) {
        std::cout << "2-coloring: ";
        for (int i = 0; i < 4; ++i) {
            std::cout << "v" << i << "=" << colors1[i] << " ";
        }
        std::cout << std::endl;
    }
    
    // Non-bipartite graph (odd cycle)
    //    0 --- 1
    //     \   /
    //       2
    Graph nonBipartite(3);
    nonBipartite.addEdge(0, 1);
    nonBipartite.addEdge(1, 2);
    nonBipartite.addEdge(2, 0);
    
    std::cout << "\nGraph 2 (triangle - odd cycle):" << std::endl;
    nonBipartite.print();
    
    std::vector<int> colors2;
    bool isBip2 = isBipartite(nonBipartite, colors2);
    std::cout << "Is bipartite: " << (isBip2 ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test vertices within distance k
void testVerticesWithinDistance() {
    std::cout << "=== Test Vertices Within Distance ===" << std::endl;
    
    Graph graph = buildSampleGraph();
    
    for (int k = 0; k <= 3; ++k) {
        auto vertices = verticesWithinDistance(graph, 0, k);
        std::cout << "Vertices within distance " << k << " from 0: ";
        for (int v : vertices) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    }
    
    std::cout << std::endl;
}

// Test multi-source BFS
void testMultiSourceBFS() {
    std::cout << "=== Test Multi-Source BFS ===" << std::endl;
    
    // Graph with "fire stations" at vertices 0 and 5
    // Find nearest fire station for each vertex
    Graph graph = buildSampleGraph();
    
    std::vector<int> sources = {0, 5};
    std::cout << "Sources (fire stations): 0 and 5" << std::endl;
    
    auto distances = multiSourceBFS(graph, sources);
    
    std::cout << "Distance to nearest source:" << std::endl;
    for (int i = 0; i < graph.getVertexCount(); ++i) {
        std::cout << "  Vertex " << i << ": " << distances[i] << std::endl;
    }
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    // Single vertex
    Graph single(1);
    std::cout << "Single vertex graph:" << std::endl;
    auto order = bfs(single, 0);
    printVector(order, "BFS from 0");
    
    // Disconnected - vertex unreachable
    Graph disconnected(3);
    disconnected.addEdge(0, 1);
    // Vertex 2 is isolated
    
    std::cout << "\nDisconnected graph (vertex 2 isolated):" << std::endl;
    auto distances = bfsDistances(disconnected, 0);
    printVector(distances, "Distances from 0");
    
    auto path = shortestPath(disconnected, 0, 2);
    std::cout << "Path from 0 to 2: " << (path.empty() ? "none" : "exists") << std::endl;
    
    // Self-loop handling
    Graph selfLoop(2);
    selfLoop.addEdge(0, 1);
    // selfLoop.addEdge(0, 0);  // Self-loop if supported
    
    std::cout << std::endl;
}

// Visualize BFS step by step
void visualizeBFS() {
    std::cout << "=== Visualize BFS Step by Step ===" << std::endl;
    
    // Simple graph for visualization
    //    0 --- 1
    //    |     |
    //    2 --- 3
    Graph graph(4);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    
    graph.print();
    
    std::cout << "\nBFS from vertex 0 (step by step):" << std::endl;
    std::cout << "Step 0: Start at 0" << std::endl;
    std::cout << "        Queue: [0], Visited: {0}" << std::endl;
    std::cout << "Step 1: Process 0, add neighbors 1, 2" << std::endl;
    std::cout << "        Queue: [1, 2], Visited: {0, 1, 2}" << std::endl;
    std::cout << "Step 2: Process 1, add neighbor 3" << std::endl;
    std::cout << "        Queue: [2, 3], Visited: {0, 1, 2, 3}" << std::endl;
    std::cout << "Step 3: Process 2, no new neighbors" << std::endl;
    std::cout << "        Queue: [3], Visited: {0, 1, 2, 3}" << std::endl;
    std::cout << "Step 4: Process 3, no new neighbors" << std::endl;
    std::cout << "        Queue: [], Visited: {0, 1, 2, 3}" << std::endl;
    std::cout << "Done! Visit order: 0, 1, 2, 3" << std::endl;
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 59: Graph - Breadth First Search (BFS)" << std::endl;
    std::cout << "===========================================" << std::endl << std::endl;
    
    testBasicBFS();
    testBFSDistances();
    testShortestPath();
    testBFSLevels();
    testConnectedComponents();
    testBipartite();
    testVerticesWithinDistance();
    testMultiSourceBFS();
    testEdgeCases();
    visualizeBFS();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
