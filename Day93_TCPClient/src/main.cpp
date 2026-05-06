/**
 * Day 93: Socket Programming - TCP Client (Windows)
 * 
 * This program demonstrates TCP client programming using Windows
 * Winsock2 API. TCP provides reliable, ordered, stream-based
 * communication between client and server.
 * 
 * Compile with: link ws2_32.lib
 */

#include <iostream>
#include <string>
#include "TcpClient.hpp"

// ============================================
// Demo: Basic TCP Client
// ============================================
void demoBasicClient() {
    std::cout << "\n=== Basic TCP Client Demo ===\n\n";
    
    // TODO: Initialize Winsock (already done in main via RAII)
    
    // TODO: Create TcpClient instance
    TcpClient client;
    
    // Configuration
    const std::string serverIP = "127.0.0.1";  // localhost
    const int serverPort = 8080;
    
    std::cout << "Attempting to connect to " << serverIP << ":" << serverPort << "...\n";
    
    // TODO: Connect to server
    // if (client.connect(serverIP, serverPort)) {
    //     std::cout << "Connected successfully!\n";
    //     
    //     // Send message
    //     std::string message = "Hello, Server!";
    //     std::cout << "Sending: " << message << "\n";
    //     client.send(message);
    //     
    //     // Receive response
    //     std::string response = client.receive();
    //     std::cout << "Received: " << response << "\n";
    //     
    //     client.disconnect();
    // } else {
    //     std::cout << "Connection failed!\n";
    //     std::cout << "(Make sure a server is running on port " << serverPort << ")\n";
    // }
    
    std::cout << "\nNote: This demo requires a server running on " 
              << serverIP << ":" << serverPort << "\n";
    std::cout << "You can test with Day 94's TCP Server or use netcat.\n";
}

// ============================================
// Demo: Echo Client
// ============================================
void demoEchoClient() {
    std::cout << "\n=== Echo Client Demo ===\n\n";
    
    TcpClient client;
    const std::string serverIP = "127.0.0.1";
    const int serverPort = 7;  // Standard echo port
    
    std::cout << "Echo Client - Connecting to " << serverIP << ":" << serverPort << "\n";
    std::cout << "(Type 'quit' to exit)\n\n";
    
    // TODO: Connect and implement interactive loop
    // if (client.connect(serverIP, serverPort)) {
    //     std::string input;
    //     while (true) {
    //         std::cout << "> ";
    //         std::getline(std::cin, input);
    //         
    //         if (input == "quit") break;
    //         
    //         client.send(input);
    //         std::string echo = client.receive();
    //         std::cout << "Echo: " << echo << "\n";
    //     }
    //     client.disconnect();
    // }
    
    std::cout << "TODO: Implement interactive echo client\n";
}

// ============================================
// Demo: HTTP Client
// ============================================
void demoHttpClient() {
    std::cout << "\n=== HTTP Client Demo ===\n\n";
    
    SimpleHttpClient http;
    
    // Note: For this to work, you need to resolve hostname to IP
    // or use a known IP address
    
    std::cout << "Making HTTP GET request to example.com...\n\n";
    
    // TODO: Implement HTTP request
    // std::string response = http.get("93.184.216.34", "/", 80);  // example.com IP
    // std::cout << response << "\n";
    
    std::cout << "TODO: Implement HTTP GET request\n";
    std::cout << "\nHTTP Request format:\n";
    std::cout << "-------------------\n";
    std::cout << "GET / HTTP/1.1\\r\\n\n";
    std::cout << "Host: example.com\\r\\n\n";
    std::cout << "Connection: close\\r\\n\n";
    std::cout << "\\r\\n\n";
    std::cout << "-------------------\n";
}

// ============================================
// Demo: Manual Socket Operations
// ============================================
void demoManualSocket() {
    std::cout << "\n=== Manual Socket Operations Demo ===\n\n";
    
    // This demonstrates raw Winsock2 calls
    
    std::cout << "Step-by-step socket operations:\n\n";
    
    std::cout << "1. WSAStartup() - Initialize Winsock library\n";
    std::cout << "   WSADATA wsaData;\n";
    std::cout << "   WSAStartup(MAKEWORD(2,2), &wsaData);\n\n";
    
    std::cout << "2. socket() - Create a socket\n";
    std::cout << "   SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);\n\n";
    
    std::cout << "3. connect() - Connect to server\n";
    std::cout << "   sockaddr_in addr;\n";
    std::cout << "   addr.sin_family = AF_INET;\n";
    std::cout << "   addr.sin_port = htons(80);\n";
    std::cout << "   inet_pton(AF_INET, \"127.0.0.1\", &addr.sin_addr);\n";
    std::cout << "   connect(sock, (sockaddr*)&addr, sizeof(addr));\n\n";
    
    std::cout << "4. send() - Send data\n";
    std::cout << "   const char* msg = \"Hello\";\n";
    std::cout << "   send(sock, msg, strlen(msg), 0);\n\n";
    
    std::cout << "5. recv() - Receive data\n";
    std::cout << "   char buffer[1024];\n";
    std::cout << "   int bytesRecv = recv(sock, buffer, sizeof(buffer), 0);\n\n";
    
    std::cout << "6. closesocket() - Close socket\n";
    std::cout << "   closesocket(sock);\n\n";
    
    std::cout << "7. WSACleanup() - Cleanup Winsock\n";
    std::cout << "   WSACleanup();\n";
}

// ============================================
// Demo: Address Resolution
// ============================================
void demoAddressResolution() {
    std::cout << "\n=== Address Resolution Demo ===\n\n";
    
    // TODO: Demonstrate getaddrinfo for hostname resolution
    
    const char* hostname = "localhost";
    
    std::cout << "Resolving hostname: " << hostname << "\n\n";
    
    // struct addrinfo hints{}, *result = nullptr;
    // hints.ai_family = AF_INET;
    // hints.ai_socktype = SOCK_STREAM;
    // 
    // int status = getaddrinfo(hostname, "80", &hints, &result);
    // if (status == 0) {
    //     for (addrinfo* p = result; p != nullptr; p = p->ai_next) {
    //         char ipstr[INET_ADDRSTRLEN];
    //         sockaddr_in* ipv4 = reinterpret_cast<sockaddr_in*>(p->ai_addr);
    //         inet_ntop(AF_INET, &(ipv4->sin_addr), ipstr, sizeof(ipstr));
    //         std::cout << "  IP: " << ipstr << "\n";
    //     }
    //     freeaddrinfo(result);
    // } else {
    //     std::cout << "Resolution failed: " << gai_strerror(status) << "\n";
    // }
    
    std::cout << "TODO: Implement hostname resolution with getaddrinfo\n";
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 93: TCP Client (Windows)\n";
    std::cout << "========================================\n";
    
    try {
        // Initialize Winsock (RAII - cleaned up automatically)
        WinsockInitializer winsock;
        
        demoBasicClient();
        demoManualSocket();
        demoAddressResolution();
        demoEchoClient();
        demoHttpClient();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "   TCP Client Key Points:\n";
    std::cout << "   - Always init/cleanup Winsock\n";
    std::cout << "   - Check all return values\n";
    std::cout << "   - Handle partial sends/receives\n";
    std::cout << "   - Use proper error handling\n";
    std::cout << "========================================\n";
    
    return 0;
}
