/**
 * Day 67: std::stack & std::queue - Container Adapters
 * 
 * Container adapters provide restricted interfaces to underlying containers.
 * - std::stack: LIFO (Last In, First Out)
 * - std::queue: FIFO (First In, First Out)
 * - std::priority_queue: Highest priority element first
 */

#include <iostream>
#include <stack>
#include <queue>
#include <string>
#include <vector>
#include <list>
#include <functional>  // for std::greater

// ============== Task 1: Stack Operations ==============

// Check if parentheses are balanced
bool isBalanced(const std::string& expr) {
    // TODO: Implement using stack
    // std::stack<char> s;
    // 
    // for (char c : expr) {
    //     if (c == '(' || c == '[' || c == '{') {
    //         s.push(c);
    //     } else if (c == ')' || c == ']' || c == '}') {
    //         if (s.empty()) return false;
    //         
    //         char top = s.top();
    //         if ((c == ')' && top != '(') ||
    //             (c == ']' && top != '[') ||
    //             (c == '}' && top != '{')) {
    //             return false;
    //         }
    //         s.pop();
    //     }
    // }
    // 
    // return s.empty();  // All opening brackets should be matched
    
    return false;  // Placeholder
}

// Reverse a string using stack
std::string reverseString(const std::string& str) {
    // TODO: Implement using stack
    // std::stack<char> s;
    // 
    // // Push all characters
    // for (char c : str) {
    //     s.push(c);
    // }
    // 
    // // Pop to build reversed string
    // std::string result;
    // while (!s.empty()) {
    //     result += s.top();
    //     s.pop();
    // }
    // 
    // return result;
    
    return "";  // Placeholder
}

// Evaluate simple postfix expression (e.g., "3 4 + 2 *")
int evaluatePostfix(const std::string& expr) {
    // TODO: Implement postfix calculator
    // std::stack<int> s;
    // 
    // for (size_t i = 0; i < expr.length(); ++i) {
    //     char c = expr[i];
    //     
    //     if (c == ' ') continue;
    //     
    //     if (std::isdigit(c)) {
    //         s.push(c - '0');  // Convert char to int
    //     } else {
    //         // Operator - pop two operands
    //         int b = s.top(); s.pop();
    //         int a = s.top(); s.pop();
    //         
    //         switch (c) {
    //             case '+': s.push(a + b); break;
    //             case '-': s.push(a - b); break;
    //             case '*': s.push(a * b); break;
    //             case '/': s.push(a / b); break;
    //         }
    //     }
    // }
    // 
    // return s.top();
    
    return 0;  // Placeholder
}

void demonstrateStack() {
    std::cout << "=== Task 1: Stack Operations ===\n";
    
    // --- Basic stack operations ---
    std::cout << "--- Basic Stack Operations ---\n";
    // TODO: Create a stack and demonstrate push, pop, top
    // std::stack<int> s;
    // 
    // // Push elements
    // s.push(10);
    // s.push(20);
    // s.push(30);
    // 
    // std::cout << "Top element: " << s.top() << std::endl;  // 30
    // std::cout << "Size: " << s.size() << std::endl;        // 3
    // 
    // // Pop and print all
    // std::cout << "Popping: ";
    // while (!s.empty()) {
    //     std::cout << s.top() << " ";
    //     s.pop();
    // }
    // std::cout << std::endl;
    
    // --- Balanced parentheses ---
    std::cout << "\n--- Balanced Parentheses Check ---\n";
    // TODO: Test isBalanced function
    // std::vector<std::string> tests = {
    //     "()",
    //     "([{}])",
    //     "([])",
    //     "([)]",
    //     "(((",
    //     "{[()]}"
    // };
    // 
    // for (const auto& expr : tests) {
    //     std::cout << expr << " -> " 
    //               << (isBalanced(expr) ? "Balanced" : "Unbalanced") 
    //               << std::endl;
    // }
    
    // --- String reversal ---
    std::cout << "\n--- String Reversal ---\n";
    // TODO: Test reverseString function
    // std::string str = "Hello World";
    // std::cout << "Original: " << str << std::endl;
    // std::cout << "Reversed: " << reverseString(str) << std::endl;
    
    // --- Postfix evaluation ---
    std::cout << "\n--- Postfix Expression Evaluation ---\n";
    // TODO: Test evaluatePostfix function
    // std::string postfix = "3 4 + 2 *";  // (3+4)*2 = 14
    // std::cout << postfix << " = " << evaluatePostfix(postfix) << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 2: Queue Operations ==============

void demonstrateQueue() {
    std::cout << "=== Task 2: Queue Operations ===\n";
    
    // --- Basic queue operations ---
    std::cout << "--- Basic Queue Operations ---\n";
    // TODO: Create a queue and demonstrate operations
    // std::queue<std::string> q;
    // 
    // // Enqueue (push)
    // q.push("First");
    // q.push("Second");
    // q.push("Third");
    // 
    // std::cout << "Front: " << q.front() << std::endl;  // First
    // std::cout << "Back: " << q.back() << std::endl;    // Third
    // std::cout << "Size: " << q.size() << std::endl;    // 3
    // 
    // // Dequeue (pop) and print all
    // std::cout << "Dequeuing: ";
    // while (!q.empty()) {
    //     std::cout << q.front() << " ";
    //     q.pop();
    // }
    // std::cout << std::endl;
    
    // --- Task scheduling simulation ---
    std::cout << "\n--- Task Scheduling Simulation ---\n";
    // TODO: Simulate processing tasks in order
    // struct Task {
    //     int id;
    //     std::string name;
    // };
    // 
    // std::queue<Task> taskQueue;
    // taskQueue.push({1, "Initialize"});
    // taskQueue.push({2, "Load data"});
    // taskQueue.push({3, "Process"});
    // taskQueue.push({4, "Save results"});
    // taskQueue.push({5, "Cleanup"});
    // 
    // std::cout << "Processing tasks:\n";
    // while (!taskQueue.empty()) {
    //     Task t = taskQueue.front();
    //     taskQueue.pop();
    //     std::cout << "  Task " << t.id << ": " << t.name << " [DONE]" << std::endl;
    // }
    
    // --- BFS concept with queue ---
    std::cout << "\n--- BFS Level-Order Concept ---\n";
    // TODO: Demonstrate BFS pattern with queue
    // Process nodes level by level
    // std::queue<int> bfs;
    // bfs.push(1);  // Root
    // 
    // std::cout << "Processing levels: ";
    // while (!bfs.empty()) {
    //     int node = bfs.front();
    //     bfs.pop();
    //     std::cout << node << " ";
    //     
    //     // Add children (simulated)
    //     if (node < 4) {
    //         bfs.push(node * 2);      // Left child
    //         bfs.push(node * 2 + 1);  // Right child
    //     }
    // }
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 3: Priority Queue ==============

void demonstratePriorityQueue() {
    std::cout << "=== Task 3: Priority Queue ===\n";
    
    // --- Max heap (default) ---
    std::cout << "--- Max Heap (default) ---\n";
    // TODO: Create priority queue (max heap by default)
    // std::priority_queue<int> maxHeap;
    // 
    // maxHeap.push(30);
    // maxHeap.push(10);
    // maxHeap.push(50);
    // maxHeap.push(20);
    // maxHeap.push(40);
    // 
    // std::cout << "Extracting max elements: ";
    // while (!maxHeap.empty()) {
    //     std::cout << maxHeap.top() << " ";  // 50, 40, 30, 20, 10
    //     maxHeap.pop();
    // }
    // std::cout << std::endl;
    
    // --- Min heap ---
    std::cout << "\n--- Min Heap ---\n";
    // TODO: Create min heap using std::greater
    // std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    // 
    // minHeap.push(30);
    // minHeap.push(10);
    // minHeap.push(50);
    // minHeap.push(20);
    // minHeap.push(40);
    // 
    // std::cout << "Extracting min elements: ";
    // while (!minHeap.empty()) {
    //     std::cout << minHeap.top() << " ";  // 10, 20, 30, 40, 50
    //     minHeap.pop();
    // }
    // std::cout << std::endl;
    
    // --- Custom struct with priority ---
    std::cout << "\n--- Process Scheduling by Priority ---\n";
    // TODO: Create priority queue with custom comparison
    // struct Process {
    //     int id;
    //     int priority;  // Higher number = higher priority
    //     std::string name;
    // };
    // 
    // auto cmp = [](const Process& a, const Process& b) {
    //     return a.priority < b.priority;  // Max heap by priority
    // };
    // 
    // std::priority_queue<Process, std::vector<Process>, decltype(cmp)> pq(cmp);
    // 
    // pq.push({1, 3, "Background task"});
    // pq.push({2, 10, "System critical"});
    // pq.push({3, 5, "User application"});
    // pq.push({4, 8, "UI update"});
    // 
    // std::cout << "Processing by priority:\n";
    // while (!pq.empty()) {
    //     const auto& p = pq.top();
    //     std::cout << "  [Priority " << p.priority << "] " 
    //               << p.name << std::endl;
    //     pq.pop();
    // }
    
    // --- Top K elements ---
    std::cout << "\n--- Top K Elements ---\n";
    // TODO: Find K largest elements using min heap
    // std::vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    // int k = 3;
    // 
    // // Use min heap of size k
    // std::priority_queue<int, std::vector<int>, std::greater<int>> topK;
    // 
    // for (int n : nums) {
    //     topK.push(n);
    //     if (topK.size() > static_cast<size_t>(k)) {
    //         topK.pop();  // Remove smallest
    //     }
    // }
    // 
    // std::cout << "Top " << k << " elements: ";
    // while (!topK.empty()) {
    //     std::cout << topK.top() << " ";
    //     topK.pop();
    // }
    // std::cout << std::endl;
    
    std::cout << std::endl;
}

// ============== Task 4: Custom Underlying Containers ==============

void demonstrateUnderlyingContainers() {
    std::cout << "=== Task 4: Custom Underlying Containers ===\n";
    
    // Stack with vector (default is deque)
    std::cout << "--- Stack with vector ---\n";
    // TODO: Create stack using vector as underlying container
    // std::stack<int, std::vector<int>> stackWithVector;
    // stackWithVector.push(1);
    // stackWithVector.push(2);
    // stackWithVector.push(3);
    // std::cout << "Stack top: " << stackWithVector.top() << std::endl;
    
    // Stack with list
    std::cout << "\n--- Stack with list ---\n";
    // TODO: Create stack using list as underlying container
    // std::stack<int, std::list<int>> stackWithList;
    // stackWithList.push(1);
    // stackWithList.push(2);
    // stackWithList.push(3);
    // std::cout << "Stack top: " << stackWithList.top() << std::endl;
    
    // Queue with list (default is deque)
    std::cout << "\n--- Queue with list ---\n";
    // TODO: Create queue using list as underlying container
    // std::queue<int, std::list<int>> queueWithList;
    // queueWithList.push(1);
    // queueWithList.push(2);
    // queueWithList.push(3);
    // std::cout << "Queue front: " << queueWithList.front() << std::endl;
    
    std::cout << "\nWhen to use different underlying containers:\n";
    std::cout << "  deque (default): Good general-purpose choice\n";
    std::cout << "  vector: When you need contiguous memory\n";
    std::cout << "  list: When you need stable iterators/references\n";
    
    std::cout << std::endl;
}

// ============== Bonus: Min Stack ==============

// Stack that supports getMin() in O(1)
class MinStack {
private:
    std::stack<int> data;
    std::stack<int> mins;  // Track minimum at each level
    
public:
    // TODO: Implement push - also update mins stack
    // void push(int val) {
    //     data.push(val);
    //     if (mins.empty() || val <= mins.top()) {
    //         mins.push(val);
    //     }
    // }
    
    // TODO: Implement pop - also update mins stack if needed
    // void pop() {
    //     if (data.top() == mins.top()) {
    //         mins.pop();
    //     }
    //     data.pop();
    // }
    
    // TODO: Implement top
    // int top() {
    //     return data.top();
    // }
    
    // TODO: Implement getMin in O(1)
    // int getMin() {
    //     return mins.top();
    // }
};

void demonstrateMinStack() {
    std::cout << "=== Bonus: Min Stack ===\n";
    
    // TODO: Test MinStack
    // MinStack ms;
    // ms.push(5);
    // ms.push(3);
    // ms.push(7);
    // ms.push(2);
    // ms.push(8);
    // 
    // std::cout << "Current min: " << ms.getMin() << std::endl;  // 2
    // ms.pop();  // Remove 8
    // std::cout << "After pop, min: " << ms.getMin() << std::endl;  // 2
    // ms.pop();  // Remove 2
    // std::cout << "After pop, min: " << ms.getMin() << std::endl;  // 3
    
    std::cout << std::endl;
}

int main() {
    std::cout << "Day 67: std::stack & std::queue - Container Adapters\n";
    std::cout << "=====================================================\n\n";
    
    demonstrateStack();
    demonstrateQueue();
    demonstratePriorityQueue();
    demonstrateUnderlyingContainers();
    demonstrateMinStack();
    
    return 0;
}
