# Day 93: Socket Programming - TCP Client (Windows)

## Learning Objectives
- Understand TCP/IP networking fundamentals
- Learn Windows Socket (Winsock2) API
- Implement a TCP client that connects to servers
- Handle network errors gracefully
- Practice client-server communication patterns

## Concepts Covered
- TCP/IP protocol basics
- Winsock2 initialization and cleanup
- Socket creation and configuration
- Connecting to remote servers
- Sending and receiving data
- Error handling in network programming
- Blocking vs non-blocking sockets

## Tasks

### Task 1: Basic TCP Client
Create a simple TCP client:
- Initialize Winsock2 (WSAStartup)
- Create a TCP socket
- Connect to a server (IP and port)
- Send a message
- Receive response
- Clean up (closesocket, WSACleanup)

### Task 2: HTTP Client
Build a simple HTTP client:
- Connect to a web server on port 80
- Send HTTP GET request
- Parse and display response headers
- Display response body

### Task 3: Echo Client
Implement an echo client:
- Connect to an echo server
- Interactive loop: read user input, send, receive echo
- Handle disconnection gracefully

### Task 4: Connection Manager
Create a reusable TcpClient class:
- Encapsulate connection logic
- Support timeout configuration
- Provide send/receive methods
- Handle reconnection

## Bonus Challenges
1. Add SSL/TLS support (using Schannel or a library)
2. Implement connection timeout
3. Add retry logic for failed connections
4. Create a DNS resolver helper

## Common Mistakes to Avoid
- Forgetting to call WSAStartup before any Winsock functions
- Not checking return values of socket functions
- Forgetting to call closesocket and WSACleanup
- Not handling partial sends/receives
- Assuming messages arrive in single recv() calls

## Expected Output
```
=== TCP Client Demo ===
Winsock initialized successfully
Connecting to 127.0.0.1:8080...
Connected!
Sending: Hello, Server!
Received: Hello, Server! (echoed)
Connection closed.

=== HTTP Client Demo ===
GET / HTTP/1.1
Host: example.com

HTTP/1.1 200 OK
Content-Type: text/html
...
```

## Windows-Specific Notes
- Link against ws2_32.lib
- Include winsock2.h and ws2tcpip.h
- Always call WSAStartup/WSACleanup
- Use closesocket() not close()
