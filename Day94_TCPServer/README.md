# Day 94: Socket Programming - TCP Server (Windows)

## Learning Objectives
- Understand TCP server architecture
- Learn to accept incoming connections
- Handle multiple clients (sequentially and concurrently)
- Implement server-side protocol handling
- Practice proper server shutdown procedures

## Concepts Covered
- Server socket binding and listening
- Accepting client connections
- Multi-client handling strategies
- Graceful shutdown
- Address reuse options
- Connection backlog
- Client session management

## Tasks

### Task 1: Basic TCP Server
Create a simple TCP server:
- Create and bind socket to address/port
- Listen for connections
- Accept and handle single client
- Send/receive messages
- Close client and server sockets

### Task 2: Echo Server
Build a multi-client echo server:
- Accept multiple clients (sequentially)
- Echo back whatever clients send
- Handle client disconnection
- Continue accepting new clients

### Task 3: Chat Server
Implement a simple chat server:
- Manage connected clients
- Broadcast messages to all clients
- Handle join/leave notifications
- Support basic commands (/list, /quit)

### Task 4: Protocol Server
Create a custom protocol server:
- Define message format (e.g., length-prefixed)
- Parse incoming commands
- Send structured responses
- Implement request-response pattern

## Bonus Challenges
1. Add multi-threading for concurrent clients
2. Implement connection limits
3. Add logging with timestamps
4. Create graceful shutdown with signal handling

## Common Mistakes to Avoid
- Forgetting to call bind() before listen()
- Using port numbers below 1024 (require admin rights)
- Not setting SO_REUSEADDR for quick server restart
- Blocking on accept() without timeout
- Not handling client disconnection properly

## Expected Output
```
=== TCP Server ===
Server starting on port 8080...
Listening for connections...
Client connected from 127.0.0.1:54321
Received: Hello, Server!
Sending: Hello, Server! (echoed)
Client disconnected
Waiting for new connections...
```

## Windows-Specific Notes
- Link against ws2_32.lib
- Use closesocket() not close()
- Use WSAGetLastError() for error codes
- SOCKET type instead of int
