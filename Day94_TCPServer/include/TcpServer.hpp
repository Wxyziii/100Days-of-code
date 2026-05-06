#ifndef TCP_SERVER_HPP
#define TCP_SERVER_HPP

// Windows socket includes
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>
#include <functional>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

// ============================================
// Winsock Initializer (RAII)
// ============================================

class WinsockInitializer {
private:
    bool initialized = false;
    
public:
    WinsockInitializer() {
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (result != 0) {
            throw std::runtime_error("WSAStartup failed: " + std::to_string(result));
        }
        initialized = true;
    }
    
    ~WinsockInitializer() {
        if (initialized) {
            WSACleanup();
        }
    }
    
    WinsockInitializer(const WinsockInitializer&) = delete;
    WinsockInitializer& operator=(const WinsockInitializer&) = delete;
};

// ============================================
// Client Connection
// ============================================

struct ClientConnection {
    SOCKET socket = INVALID_SOCKET;
    std::string address;
    int port = 0;
    
    ClientConnection() = default;
    ClientConnection(SOCKET s, const std::string& addr, int p) 
        : socket(s), address(addr), port(p) {}
    
    bool isValid() const { return socket != INVALID_SOCKET; }
    
    void close() {
        if (socket != INVALID_SOCKET) {
            closesocket(socket);
            socket = INVALID_SOCKET;
        }
    }
};

// ============================================
// TCP Server Class
// ============================================

class TcpServer {
private:
    SOCKET listenSocket = INVALID_SOCKET;
    int port;
    bool running = false;
    std::vector<ClientConnection> clients;
    
public:
    explicit TcpServer(int port) : port(port) {}
    
    ~TcpServer() {
        stop();
    }
    
    TcpServer(const TcpServer&) = delete;
    TcpServer& operator=(const TcpServer&) = delete;
    
    bool start() {
        // TODO: Start the server
        // 1. Create socket
        // 2. Set socket options (SO_REUSEADDR)
        // 3. Bind to address/port
        // 4. Listen for connections
        
        // Create listening socket
        listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listenSocket == INVALID_SOCKET) {
            std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
            return false;
        }
        
        // TODO: Set SO_REUSEADDR option
        // int opt = 1;
        // setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, 
        //            reinterpret_cast<char*>(&opt), sizeof(opt));
        
        // Bind to address
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;  // Accept from any interface
        serverAddr.sin_port = htons(static_cast<u_short>(port));
        
        // TODO: Bind socket
        // if (bind(listenSocket, reinterpret_cast<sockaddr*>(&serverAddr), 
        //          sizeof(serverAddr)) == SOCKET_ERROR) {
        //     std::cerr << "Bind failed: " << WSAGetLastError() << "\n";
        //     closesocket(listenSocket);
        //     return false;
        // }
        
        // TODO: Start listening
        // if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        //     std::cerr << "Listen failed: " << WSAGetLastError() << "\n";
        //     closesocket(listenSocket);
        //     return false;
        // }
        
        // running = true;
        // std::cout << "Server listening on port " << port << "\n";
        // return true;
        
        std::cout << "TODO: Implement server start\n";
        return false; // Placeholder
    }
    
    void stop() {
        // TODO: Stop the server
        // 1. Set running flag to false
        // 2. Close all client connections
        // 3. Close listening socket
        
        running = false;
        
        // Close all clients
        for (auto& client : clients) {
            client.close();
        }
        clients.clear();
        
        // Close listening socket
        if (listenSocket != INVALID_SOCKET) {
            closesocket(listenSocket);
            listenSocket = INVALID_SOCKET;
        }
    }
    
    ClientConnection acceptClient() {
        // TODO: Accept a new client connection
        // 1. Call accept()
        // 2. Get client address info
        // 3. Return ClientConnection
        
        if (listenSocket == INVALID_SOCKET) {
            return ClientConnection();
        }
        
        sockaddr_in clientAddr{};
        int addrLen = sizeof(clientAddr);
        
        // SOCKET clientSocket = accept(listenSocket, 
        //                              reinterpret_cast<sockaddr*>(&clientAddr), 
        //                              &addrLen);
        // if (clientSocket == INVALID_SOCKET) {
        //     return ClientConnection();
        // }
        // 
        // // Get client address string
        // char addrStr[INET_ADDRSTRLEN];
        // inet_ntop(AF_INET, &clientAddr.sin_addr, addrStr, sizeof(addrStr));
        // int clientPort = ntohs(clientAddr.sin_port);
        // 
        // ClientConnection conn(clientSocket, addrStr, clientPort);
        // clients.push_back(conn);
        // return conn;
        
        (void)addrLen;
        return ClientConnection(); // Placeholder
    }
    
    static int sendTo(ClientConnection& client, const std::string& data) {
        // TODO: Send data to specific client
        if (!client.isValid()) return -1;
        
        // int sent = send(client.socket, data.c_str(), 
        //                 static_cast<int>(data.length()), 0);
        // return sent;
        
        (void)data;
        return -1; // Placeholder
    }
    
    static std::string receiveFrom(ClientConnection& client, int bufferSize = 4096) {
        // TODO: Receive data from specific client
        if (!client.isValid()) return "";
        
        std::string buffer(bufferSize, '\0');
        
        // int bytesRecv = recv(client.socket, &buffer[0], bufferSize, 0);
        // if (bytesRecv <= 0) {
        //     return "";  // Error or disconnected
        // }
        // buffer.resize(bytesRecv);
        // return buffer;
        
        return ""; // Placeholder
    }
    
    void broadcastToAll(const std::string& message, SOCKET excludeSocket = INVALID_SOCKET) {
        // TODO: Send message to all connected clients
        for (auto& client : clients) {
            if (client.socket != excludeSocket) {
                sendTo(client, message);
            }
        }
    }
    
    bool isRunning() const { return running; }
    int getPort() const { return port; }
    size_t getClientCount() const { return clients.size(); }
};

// ============================================
// Echo Server (Simple Protocol)
// ============================================

class EchoServer {
private:
    TcpServer server;
    
public:
    explicit EchoServer(int port) : server(port) {}
    
    void run() {
        // TODO: Implement echo server logic
        // 1. Start server
        // 2. Loop: accept client, receive, echo back
        // 3. Handle disconnection
        
        // if (!server.start()) return;
        // 
        // std::cout << "Echo server running. Press Ctrl+C to stop.\n";
        // 
        // while (server.isRunning()) {
        //     ClientConnection client = server.acceptClient();
        //     if (!client.isValid()) continue;
        //     
        //     std::cout << "Client connected: " << client.address 
        //               << ":" << client.port << "\n";
        //     
        //     // Handle client
        //     while (client.isValid()) {
        //         std::string data = TcpServer::receiveFrom(client);
        //         if (data.empty()) {
        //             std::cout << "Client disconnected\n";
        //             break;
        //         }
        //         
        //         std::cout << "Received: " << data << "\n";
        //         TcpServer::sendTo(client, data);  // Echo back
        //     }
        //     
        //     client.close();
        // }
        
        std::cout << "TODO: Implement echo server\n";
    }
};

#endif // TCP_SERVER_HPP
