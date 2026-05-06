/**
 * Day 94: Socket Programming - TCP Server (Windows)
 * 
 * This program demonstrates TCP server programming using Windows
 * Winsock2 API. The server listens for connections, accepts clients,
 * and handles communication.
 * 
 * Server flow: socket -> bind -> listen -> accept -> send/recv -> close
 */

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include "TcpServer.hpp"

// ============================================
// Demo: Basic TCP Server
// ============================================
void demoBasicServer() {
    std::cout << "\n=== Basic TCP Server Demo ===\n\n";
    
    const int PORT = 8080;
    
    std::cout << "Creating server on port " << PORT << "...\n";
    
    // TODO: Create and start server
    TcpServer server(PORT);
    
    // if (server.start()) {
    //     std::cout << "Server started successfully!\n";
    //     std::cout << "Waiting for client connection...\n";
    //     std::cout << "(Use telnet or Day93 client to connect)\n\n";
    //     
    //     // Accept one client
    //     ClientConnection client = server.acceptClient();
    //     if (client.isValid()) {
    //         std::cout << "Client connected from " << client.address 
    //                   << ":" << client.port << "\n";
    //         
    //         // Send welcome message
    //         TcpServer::sendTo(client, "Welcome to the server!\n");
    //         
    //         // Receive and respond
    //         std::string msg = TcpServer::receiveFrom(client);
    //         if (!msg.empty()) {
    //             std::cout << "Received: " << msg << "\n";
    //             TcpServer::sendTo(client, "Server received: " + msg);
    //         }
    //         
    //         client.close();
    //     }
    //     
    //     server.stop();
    // }
    
    std::cout << "\nServer steps:\n";
    std::cout << "1. socket()    - Create socket\n";
    std::cout << "2. bind()      - Assign address to socket\n";
    std::cout << "3. listen()    - Mark as passive socket\n";
    std::cout << "4. accept()    - Accept incoming connection\n";
    std::cout << "5. send/recv() - Exchange data\n";
    std::cout << "6. close()     - Close connection\n";
}

// ============================================
// Demo: Echo Server
// ============================================
void demoEchoServer() {
    std::cout << "\n=== Echo Server Demo ===\n\n";
    
    const int PORT = 7777;
    
    std::cout << "Creating echo server on port " << PORT << "...\n";
    std::cout << "(Will echo back everything received)\n\n";
    
    EchoServer echo(PORT);
    
    // Note: This would block, so we just show the concept
    // echo.run();
    
    std::cout << "TODO: Implement and run echo server\n";
    std::cout << "Test with: telnet 127.0.0.1 " << PORT << "\n";
}

// ============================================
// Demo: Manual Server Operations
// ============================================
void demoManualServer() {
    std::cout << "\n=== Manual Server Operations Demo ===\n\n";
    
    std::cout << "Step-by-step server socket operations:\n\n";
    
    std::cout << "1. Create socket:\n";
    std::cout << "   SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);\n\n";
    
    std::cout << "2. Set socket options (optional but recommended):\n";
    std::cout << "   int opt = 1;\n";
    std::cout << "   setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));\n\n";
    
    std::cout << "3. Bind to address:\n";
    std::cout << "   sockaddr_in addr{};\n";
    std::cout << "   addr.sin_family = AF_INET;\n";
    std::cout << "   addr.sin_addr.s_addr = INADDR_ANY;\n";
    std::cout << "   addr.sin_port = htons(8080);\n";
    std::cout << "   bind(listenSock, (sockaddr*)&addr, sizeof(addr));\n\n";
    
    std::cout << "4. Start listening:\n";
    std::cout << "   listen(listenSock, SOMAXCONN);\n\n";
    
    std::cout << "5. Accept connection:\n";
    std::cout << "   sockaddr_in clientAddr{};\n";
    std::cout << "   int len = sizeof(clientAddr);\n";
    std::cout << "   SOCKET clientSock = accept(listenSock, (sockaddr*)&clientAddr, &len);\n\n";
    
    std::cout << "6. Communicate:\n";
    std::cout << "   recv(clientSock, buffer, bufferSize, 0);\n";
    std::cout << "   send(clientSock, response, responseLen, 0);\n\n";
    
    std::cout << "7. Close sockets:\n";
    std::cout << "   closesocket(clientSock);\n";
    std::cout << "   closesocket(listenSock);\n";
}

// ============================================
// Demo: Simple Protocol Server
// ============================================
void demoProtocolServer() {
    std::cout << "\n=== Protocol Server Demo ===\n\n";
    
    std::cout << "Example: Simple command-response protocol\n\n";
    
    std::cout << "Commands:\n";
    std::cout << "  TIME     -> Returns current time\n";
    std::cout << "  ECHO <x> -> Returns <x>\n";
    std::cout << "  QUIT     -> Disconnects client\n";
    std::cout << "  HELP     -> Lists commands\n\n";
    
    std::cout << "Protocol implementation:\n";
    std::cout << "------------------------\n";
    std::cout << R"(
void handleCommand(ClientConnection& client, const std::string& cmd) {
    if (cmd == "TIME") {
        // Get current time
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::string response = std::ctime(&time);
        TcpServer::sendTo(client, response);
    }
    else if (cmd.substr(0, 4) == "ECHO") {
        std::string echo = cmd.substr(5);
        TcpServer::sendTo(client, echo + "\n");
    }
    else if (cmd == "QUIT") {
        TcpServer::sendTo(client, "Goodbye!\n");
        client.close();
    }
    else if (cmd == "HELP") {
        TcpServer::sendTo(client, "Commands: TIME, ECHO <msg>, QUIT, HELP\n");
    }
    else {
        TcpServer::sendTo(client, "Unknown command. Type HELP.\n");
    }
}
)";
    std::cout << "\n------------------------\n";
}

// ============================================
// Demo: Multi-client Concepts
// ============================================
void demoMultiClient() {
    std::cout << "\n=== Multi-Client Server Concepts ===\n\n";
    
    std::cout << "Strategies for handling multiple clients:\n\n";
    
    std::cout << "1. Sequential (single-threaded):\n";
    std::cout << "   - Handle one client at a time\n";
    std::cout << "   - Simple but clients wait in queue\n";
    std::cout << "   - Good for simple services\n\n";
    
    std::cout << "2. Thread per client:\n";
    std::cout << "   - Create new thread for each connection\n";
    std::cout << "   - std::thread clientThread(handleClient, clientSocket);\n";
    std::cout << "   - Scalability limited by thread count\n\n";
    
    std::cout << "3. Thread pool:\n";
    std::cout << "   - Fixed number of worker threads\n";
    std::cout << "   - Queue incoming connections\n";
    std::cout << "   - Better resource management\n\n";
    
    std::cout << "4. Asynchronous I/O (select/poll/IOCP):\n";
    std::cout << "   - Single thread handles many connections\n";
    std::cout << "   - Non-blocking sockets\n";
    std::cout << "   - Most scalable approach\n\n";
    
    std::cout << "Example thread-per-client:\n";
    std::cout << "------------------------\n";
    std::cout << R"(
void handleClient(SOCKET clientSocket) {
    char buffer[1024];
    while (true) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        send(clientSocket, buffer, bytes, 0);  // Echo
    }
    closesocket(clientSocket);
}

// In accept loop:
while (running) {
    SOCKET client = accept(listenSocket, ...);
    std::thread(handleClient, client).detach();
}
)";
    std::cout << "\n------------------------\n";
}

// ============================================
// Main
// ============================================
int main() {
    std::cout << "========================================\n";
    std::cout << "   Day 94: TCP Server (Windows)\n";
    std::cout << "========================================\n";
    
    try {
        // Initialize Winsock
        WinsockInitializer winsock;
        std::cout << "Winsock initialized\n";
        
        demoManualServer();
        demoBasicServer();
        demoProtocolServer();
        demoMultiClient();
        demoEchoServer();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "   TCP Server Key Points:\n";
    std::cout << "   - Bind before listen\n";
    std::cout << "   - Use SO_REUSEADDR option\n";
    std::cout << "   - Handle client disconnection\n";
    std::cout << "   - Consider multi-client strategies\n";
    std::cout << "========================================\n";
    
    return 0;
}
