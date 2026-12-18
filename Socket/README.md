# Linux Unix Domain Socket (IPC)

A client-server application demonstrating **Inter-Process Communication (IPC)** on Linux using Unix Domain Sockets (`AF_UNIX`).

The project implements a non-blocking Unix-domain socket server capable of handling multiple concurrent client connections using the `poll()` system call.

## Features

- **Unix Domain Sockets (`AF_UNIX`)** – Local inter-process communication using `SOCK_STREAM`.
- **Client-Server Architecture** – Separate client and server executables.
- **Multiple Client Support** – The server handles multiple simultaneous connections.
- **I/O Multiplexing (`poll()`)** – Monitors multiple file descriptors without blocking on individual clients.
- **Non-blocking I/O** – Uses `fcntl()` and `O_NONBLOCK` for socket operations.
- **Request-Response Communication** – Clients send messages and receive responses from the server.
- **Signal Handling** – Handles `SIGINT` for graceful server shutdown.
- **Connection Management** – Accepts new clients and detects client disconnections.

## Project Structure

```text
Socket/
├── CMakeLists.txt
├── unix_client.c
├── unix_server.c
├── README.md
└── .gitignore
```

## Architecture

The application follows a client-server model using a Unix-domain stream socket.

```text
                 Unix Domain Socket
                  /tmp/unix_socket
                         |
             +-----------+-----------+
             |                       |
       Client Process          Server Process
             |                       |
        connect()                socket()
             |                     bind()
             |                    listen()
             |                     poll()
             |                       |
          send()                  accept()
             |                       |
          recv() <--------------> send()/recv()
             |                       |
          close()                  close()
```

### Server

The server performs the following operations:

1. Creates a Unix-domain socket using `socket(AF_UNIX, SOCK_STREAM, 0)`.
2. Configures the socket address using `sockaddr_un`.
3. Binds the socket to `/tmp/unix_socket`.
4. Starts listening for incoming connections.
5. Uses `poll()` to monitor the listening socket and connected clients.
6. Accepts new client connections.
7. Receives client messages and sends responses.
8. Detects disconnected clients and releases their file descriptors.

### Client

The client:

1. Creates a Unix-domain socket.
2. Connects to the server using `connect()`.
3. Reads user input from the terminal.
4. Sends requests using `send()`.
5. Receives server responses using `recv()`.
6. Closes the connection when finished.

## Technologies

- Language: C
- Build System: CMake
- Operating System: Linux
- IPC: Unix Domain Sockets
- Socket Type: `SOCK_STREAM`
- I/O Multiplexing: `poll()`
- System Calls: `socket()`, `bind()`, `listen()`, `accept()`, `connect()`, `send()`, `recv()`, `close()`
- File Descriptor Management: `fcntl()`, `O_NONBLOCK`
- Signal Handling: `sigaction()`, `SIGINT`

## Requirements

- Linux
- GCC or Clang
- CMake 3.20 or newer
- Make or Ninja

## Build Instructions

Clone the repository:

```bash
git clone <repository-url>
cd Socket
```

Configure the project:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

Build:

```bash
cmake --build build -j$(nproc)
```

The generated executables will be located in the `build/` directory.

## Running the Application

Open two terminal windows.

**Terminal 1 – Start the server:**

```bash
./build/unix_server
```

Expected output:

```text
Server listening on /tmp/unix_socket
```

**Terminal 2 – Start the client:**

```bash
./build/unix_client
```

Enter a message:

```text
Enter request: Hello server!
Server response: Echo: Hello server!
```

The server displays:

```text
Client 4 is connected
Client 4 sent: Hello server!
```

You can launch multiple client instances to test concurrent connections.

To stop the server, press `Ctrl+C`.

## Inspecting Unix Domain Sockets

While the server is running, inspect the socket using:

```bash
ss -xl
```

Filter the output:

```bash
ss -xl | grep unix_socket
```

Inspect the socket filesystem entry:

```bash
ls -l /tmp/unix_socket
```

Inspect active Unix-domain sockets:

```bash
cat /proc/net/unix
```