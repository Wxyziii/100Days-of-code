#ifndef TCP_CLIENT_HPP
#define TCP_CLIENT_HPP

// Windows socket includes
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <stdexcept>
#include <iostream>

// Link with ws2_32.lib
#pragma comment(lib, "ws2_32.lib")

// ============================================
// Winsock Initializer (RAII)
// ============================================

class WinsockInitializer {
private:
    bool initialized = false;
    
public:
    WinsockInitializer() {
        // TODO: Initialize Winsock
        // 1. Create WSADATA structure
        // 2. Call WSAStartup with version 2.2
        // 3. Check return value
        // 4. Set initialized flag
        
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (result != 0) {
            throw std::runtime_error("WSAStartup failed: " + std::to_string(result));
        }
        initialized = true;
        std::cout << "Winsock initialized (version " 
                  << static_cast<int>(LOBYTE(wsaData.wVersion)) << "."
                  << static_cast<int>(HIBYTE(wsaData.wVersion)) << ")\n";
    }
    
    ~WinsockInitializer() {
        // TODO: Cleanup Winsock
        if (initialized) {
            WSACleanup();
            std::cout << "Winsock cleaned up\n";
        }
    }
    
    // Non-copyable
    WinsockInitializer(const WinsockInitializer&) = delete;
    WinsockInitializer& operator=(const WinsockInitializer&) = delete;
};

// ============================================
// TCP Client Class
// ============================================

class TcpClient {
private:
    SOCKET sock = INVALID_SOCKET;
    bool connected = false;
    std::string serverAddress;
    int serverPort;
    
public:
    TcpClient() : sock(INVALID_SOCKET), connected(false), serverPort(0) {}
    
    ~TcpClient() {
        disconnect();
    }
    
    // Non-copyable, movable
    TcpClient(const TcpClient&) = delete;
    TcpClient& operator=(const TcpClient&) = delete;
    
    bool connect(const std::string& address, int port) {
        // TODO: Connect to server
        // 1. Create socket with socket()
        // 2. Set up server address structure
        // 3. Call connect()
        // 4. Handle errors
        
        serverAddress = address;
        serverPort = port;
        
        // Create socket
        sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (sock == INVALID_SOCKET) {
            std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
            return false;
        }
        
        // Set up server address
        // TODO: Use getaddrinfo for proper address resolution
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(static_cast<u_short>(port));
        
        // Convert address string to binary
        if (inet_pton(AF_INET, address.c_str(), &serverAddr.sin_addr) <= 0) {
            std::cerr << "Invalid address: " << address << "\n";
            closesocket(sock);
            sock = INVALID_SOCKET;
            return false;
        }
        
        // TODO: Connect to server
        // int result = ::connect(sock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr));
        // if (result == SOCKET_ERROR) {
        //     std::cerr << "Connect failed: " << WSAGetLastError() << "\n";
        //     closesocket(sock);
        //     sock = INVALID_SOCKET;
        //     return false;
        // }
        
        // connected = true;
        // return true;
        
        return false; // Placeholder
    }
    
    void disconnect() {
        // TODO: Close the socket
        if (sock != INVALID_SOCKET) {
            // Graceful shutdown
            shutdown(sock, SD_BOTH);
            closesocket(sock);
            sock = INVALID_SOCKET;
            connected = false;
        }
    }
    
    int send(const std::string& data) {
        // TODO: Send data to server
        // 1. Check if connected
        // 2. Call send() with data
        // 3. Handle partial sends
        // 4. Return bytes sent or -1 on error
        
        if (!connected || sock == INVALID_SOCKET) {
            return -1;
        }
        
        // int bytesSent = ::send(sock, data.c_str(), static_cast<int>(data.length()), 0);
        // if (bytesSent == SOCKET_ERROR) {
        //     std::cerr << "Send failed: " << WSAGetLastError() << "\n";
        //     return -1;
        // }
        // return bytesSent;
        
        return -1; // Placeholder
    }
    
    int sendAll(const std::string& data) {
        // TODO: Send all data, handling partial sends
        // Loop until all data is sent
        
        if (!connected) return -1;
        
        size_t totalSent = 0;
        while (totalSent < data.length()) {
            // int sent = ::send(sock, data.c_str() + totalSent, 
            //                   static_cast<int>(data.length() - totalSent), 0);
            // if (sent == SOCKET_ERROR) {
            //     return -1;
            // }
            // totalSent += sent;
            break; // Placeholder
        }
        return static_cast<int>(totalSent);
    }
    
    std::string receive(int bufferSize = 4096) {
        // TODO: Receive data from server
        // 1. Check if connected
        // 2. Call recv()
        // 3. Handle errors and connection close
        // 4. Return received string
        
        if (!connected || sock == INVALID_SOCKET) {
            return "";
        }
        
        std::string buffer(bufferSize, '\0');
        
        // int bytesReceived = recv(sock, &buffer[0], bufferSize, 0);
        // if (bytesReceived == SOCKET_ERROR) {
        //     std::cerr << "Receive failed: " << WSAGetLastError() << "\n";
        //     return "";
        // }
        // if (bytesReceived == 0) {
        //     // Connection closed
        //     connected = false;
        //     return "";
        // }
        // buffer.resize(bytesReceived);
        // return buffer;
        
        return ""; // Placeholder
    }
    
    bool isConnected() const { return connected; }
    SOCKET getSocket() const { return sock; }
    
    // Set socket options
    bool setReceiveTimeout(int milliseconds) {
        // TODO: Set receive timeout option
        // DWORD timeout = milliseconds;
        // return setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, 
        //                   reinterpret_cast<char*>(&timeout), sizeof(timeout)) == 0;
        (void)milliseconds;
        return false;
    }
    
    bool setSendTimeout(int milliseconds) {
        // TODO: Set send timeout option
        (void)milliseconds;
        return false;
    }
};

// ============================================
// HTTP Client Helper
// ============================================

class SimpleHttpClient {
private:
    TcpClient client;
    
public:
    std::string get(const std::string& host, const std::string& path = "/", int port = 80) {
        // TODO: Perform HTTP GET request
        // 1. Connect to host
        // 2. Build HTTP request string
        // 3. Send request
        // 4. Receive and return response
        
        if (!client.connect(host, port)) {
            return "Connection failed";
        }
        
        // Build HTTP request
        std::string request = 
            "GET " + path + " HTTP/1.1\r\n"
            "Host: " + host + "\r\n"
            "Connection: close\r\n"
            "\r\n";
        
        // TODO: Send and receive
        // client.sendAll(request);
        // 
        // std::string response;
        // std::string chunk;
        // while (!(chunk = client.receive()).empty()) {
        //     response += chunk;
        // }
        // return response;
        
        return "TODO: Implement HTTP GET";
    }
};

#endif // TCP_CLIENT_HPP
