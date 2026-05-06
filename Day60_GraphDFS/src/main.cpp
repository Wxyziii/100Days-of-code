#include <iostream>
#include <vector>
#include "GraphDFS.h"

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

// Build a sample undirected graph
//    0 --- 1 --- 4
//    |   / |
//    |  /  |
//    | /   |
//    2 --- 3
Graph buildSampleUndirected() {
    Graph graph(5, false);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(2, 3);
    return graph;
}

// Build a sample directed graph (DAG)
//    5 --> 0 <-- 4
//    |           |
//    v           v
//    2 --> 3 --> 1
Graph buildSampleDAG() {
    Graph graph(6, true);
    graph.addEdge(5, 0);
    graph.addEdge(5, 2);
    graph.addEdge(4, 0);
    graph.addEdge(4, 1);
    graph.addEdge(2, 3);
    graph.addEdge(3, 1);
    return graph;
}

// Build a directed graph with cycle
//    0 --> 1 --> 2
//    ^           |
//    +-----------+
Graph buildCyclicDirected() {
    Graph graph(3, true);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);  // Creates cycle
    return graph;
}

// Test basic DFS traversals
void testBasicDFS() {
    std::cout << "=== Test Basic DFS Traversal ===" << std::endl;
    
    Graph graph = buildSampleUndirected();
    graph.print();
    
    std::cout << "\nRecursive DFS from vertex 0:" << std::endl;
    auto orderRec = dfsRecursive(graph, 0);
    printVector(orderRec, "Visit order");
    
    std::cout << "\nIterative DFS from vertex 0:" << std::endl;
    auto orderIter = dfsIterative(graph, 0);
    printVector(orderIter, "Visit order");
    
    // Note: Order may differ between recursive and iterative
    // due to neighbor processing order
    
    std::cout << std::endl;
}

// Test DFS on disconnected graph
void testDisconnectedDFS() {
    std::cout << "=== Test DFS on Disconnected Graph ===" << std::endl;
    
    // Create disconnected graph
    Graph graph(6, false);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    // Vertices 3, 4, 5 form separate component
    graph.addEdge(3, 4);
    graph.addEdge(4, 5);
    
    graph.print();
    
    std::cout << "\nDFS from vertex 0 only:" << std::endl;
    auto order0 = dfsRecursive(graph, 0);
    printVector(order0, "Visited");
    
    std::cout << "\nDFS visiting all components:" << std::endl;
    auto orderAll = dfsAll(graph);
    printVector(orderAll, "Visited");
    
    std::cout << std::endl;
}

// Test cycle detection in undirected graph
void testCycleUndirected() {
    std::cout << "=== Test Cycle Detection (Undirected) ===" << std::endl;
    
    // Graph with cycle
    Graph withCycle(4, false);
    withCycle.addEdge(0, 1);
    withCycle.addEdge(1, 2);
    withCycle.addEdge(2, 3);
    withCycle.addEdge(3, 0);  // Creates cycle
    
    std::cout << "Graph with cycle:" << std::endl;
    withCycle.print();
    std::cout << "Has cycle: " << (hasCycleUndirected(withCycle) ? "yes" : "no") << std::endl;
    
    // Tree (no cycle)
    Graph tree(4, false);
    tree.addEdge(0, 1);
    tree.addEdge(0, 2);
    tree.addEdge(1, 3);
    
    std::cout << "\nTree (no cycle):" << std::endl;
    tree.print();
    std::cout << "Has cycle: " << (hasCycleUndirected(tree) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test cycle detection in directed graph
void testCycleDirected() {
    std::cout << "=== Test Cycle Detection (Directed) ===" << std::endl;
    
    // DAG (no cycle)
    Graph dag = buildSampleDAG();
    std::cout << "DAG:" << std::endl;
    dag.print();
    std::cout << "Has cycle: " << (hasCycleDirected(dag) ? "yes" : "no") << std::endl;
    
    // Graph with cycle
    Graph cyclic = buildCyclicDirected();
    std::cout << "\nGraph with cycle:" << std::endl;
    cyclic.print();
    std::cout << "Has cycle: " << (hasCycleDirected(cyclic) ? "yes" : "no") << std::endl;
    
    std::cout << std::endl;
}

// Test topological sort
void testTopologicalSort() {
    std::cout << "=== Test Topological Sort ===" << std::endl;
    
    Graph dag = buildSampleDAG();
    std::cout << "DAG:" << std::endl;
    dag.print();
    
    auto topoOrder = topologicalSort(dag);
    if (topoOrder.empty()) {
        std::cout << "Cannot topologically sort (has cycle)" << std::endl;
    } else {
        printVector(topoOrder, "Topological order");
    }
    
    // Try on cyclic graph
    Graph cyclic = buildCyclicDirected();
    std::cout << "\nCyclic graph:" << std::endl;
    cyclic.print();
    
    auto topoOrderCyclic = topologicalSort(cyclic);
    if (topoOrderCyclic.empty()) {
        std::cout << "Cannot topologically sort (has cycle)" << std::endl;
    }
    
    std::cout << std::endl;
}

// Test path finding
void testPathFinding() {
    std::cout << "=== Test Path Finding ===" << std::endl;
    
    Graph graph = buildSampleUndirected();
    graph.print();
    
    // Test path existence
    std::cout << "\nPath existence:" << std::endl;
    std::cout << "Path 0 to 4: " << (pathExists(graph, 0, 4) ? "yes" : "no") << std::endl;
    std::cout << "Path 0 to 3: " << (pathExists(graph, 0, 3) ? "yes" : "no") << std::endl;
    
    // Find a path
    std::cout << "\nFind path from 0 to 4:" << std::endl;
    auto path = findPath(graph, 0, 4);
    if (path.empty()) {
        std::cout << "No path found" << std::endl;
    } else {
        std::cout << "Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i < path.size() - 1) std::cout << " -> ";
        }
        std::cout << std::endl;
    }
    
    // Find all paths
    std::cout << "\nAll paths from 0 to 3:" << std::endl;
    auto allPaths = findAllPaths(graph, 0, 3);
    for (size_t i = 0; i < allPaths.size(); ++i) {
        std::cout << "Path " << i + 1 << ": ";
        for (size_t j = 0; j < allPaths[i].size(); ++j) {
            std::cout << allPaths[i][j];
            if (j < allPaths[i].size() - 1) std::cout << " -> ";
        }
        std::cout << std::endl;
    }
    
    std::cout << std::endl;
}

// Test connected components
void testConnectedComponents() {
    std::cout << "=== Test Connected Components (DFS) ===" << std::endl;
    
    // Disconnected graph
    Graph graph(7, false);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(3, 4);
    graph.addEdge(5, 6);
    
    graph.print();
    
    auto [components, numComponents] = findConnectedComponentsDFS(graph);
    
    std::cout << "\nNumber of components: " << numComponents << std::endl;
    for (int i = 0; i < graph.getVertexCount(); ++i) {
        std::cout << "Vertex " << i << ": component " << components[i] << std::endl;
    }
    
    std::cout << std::endl;
}

// Compare DFS and BFS
void compareDFSvsBFS() {
    std::cout << "=== Compare DFS vs BFS ===" << std::endl;
    
    // Simple tree for comparison
    //        0
    //       /|\
    //      1 2 3
    //     /|   |
    //    4 5   6
    
    Graph tree(7, false);
    tree.addEdge(0, 1);
    tree.addEdge(0, 2);
    tree.addEdge(0, 3);
    tree.addEdge(1, 4);
    tree.addEdge(1, 5);
    tree.addEdge(3, 6);
    
    tree.print();
    
    std::cout << "\nDFS order (goes deep first):" << std::endl;
    auto dfsOrder = dfsRecursive(tree, 0);
    printVector(dfsOrder, "DFS");
    
    std::cout << "\nBFS would be: [0, 1, 2, 3, 4, 5, 6] (level by level)" << std::endl;
    
    std::cout << std::endl;
}

// Test edge cases
void testEdgeCases() {
    std::cout << "=== Test Edge Cases ===" << std::endl;
    
    // Single vertex
    Graph single(1, false);
    std::cout << "Single vertex:" << std::endl;
    auto order = dfsRecursive(single, 0);
    printVector(order, "DFS");
    
    // Empty graph (no edges)
    Graph empty(3, false);
    std::cout << "\nDisconnected vertices (no edges):" << std::endl;
    order = dfsAll(empty);
    printVector(order, "DFS all");
    
    // Self-loop detection (if supported)
    std::cout << "\nSelf-loop (if present) would be detected as cycle" << std::endl;
    
    std::cout << std::endl;
}

// Visualize DFS step by step
void visualizeDFS() {
    std::cout << "=== Visualize DFS Step by Step ===" << std::endl;
    
    // Simple graph
    //    0 --- 1
    //    |     |
    //    2 --- 3
    Graph graph(4, false);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    
    graph.print();
    
    std::cout << "\nDFS from vertex 0 (step by step):" << std::endl;
    std::cout << "Step 1: Visit 0, recurse to neighbors [1, 2]" << std::endl;
    std::cout << "        Choose 1 first" << std::endl;
    std::cout << "Step 2: Visit 1, recurse to neighbors [0, 3]" << std::endl;
    std::cout << "        0 visited, choose 3" << std::endl;
    std::cout << "Step 3: Visit 3, neighbors [1, 2]" << std::endl;
    std::cout << "        1 visited, choose 2" << std::endl;
    std::cout << "Step 4: Visit 2, neighbors [0, 3] all visited" << std::endl;
    std::cout << "        Backtrack..." << std::endl;
    std::cout << "Done! Visit order: 0 -> 1 -> 3 -> 2" << std::endl;
    
    std::cout << std::endl;
}

// Test reachability
void testReachability() {
    std::cout << "=== Test Reachability ===" << std::endl;
    
    Graph dag = buildSampleDAG();
    dag.print();
    
    std::cout << "\nVertices reachable from 5:" << std::endl;
    auto reachable = reachableVertices(dag, 5);
    printVector(reachable, "Reachable");
    
    std::cout << "\nVertices reachable from 4:" << std::endl;
    reachable = reachableVertices(dag, 4);
    printVector(reachable, "Reachable");
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 60: Graph - Depth First Search (DFS)" << std::endl;
    std::cout << "=========================================" << std::endl << std::endl;
    
    testBasicDFS();
    testDisconnectedDFS();
    testCycleUndirected();
    testCycleDirected();
    testTopologicalSort();
    testPathFinding();
    testConnectedComponents();
    compareDFSvsBFS();
    testEdgeCases();
    visualizeDFS();
    testReachability();
    
    std::cout << "All tests completed!" << std::endl;
    
    return 0;
}
