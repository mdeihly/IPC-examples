# IPC-examples

A collection of practical **Inter-Process Communication (IPC)** examples implemented in C/C++ on Linux.

This repository demonstrates different IPC mechanisms, their basic usage, and how independent processes can exchange data and coordinate their execution.

## Repository Contents

| Example | Description |
|---|---|
| [Socket](https://github.com/mdeihly/IPC-examples/tree/main/Socket) | Demonstrates communication between independent processes using sockets. |
| [Message Queue](https://github.com/mdeihly/IPC-examples/tree/main/message_queue) | Demonstrates asynchronous message exchange between processes using POSIX message queues. |
| [Pipe](https://github.com/mdeihly/IPC-examples/tree/main/pipe) | Demonstrates unidirectional communication between processes using pipes. |

## IPC Mechanisms

### 1. Sockets
Sockets provide a communication interface that allows processes to exchange data. They support communication between processes on the same machine or across different machines over a network.

### 2. Message Queues
Message queues allow processes to exchange messages through a kernel-managed queue. Messages are stored until they are received, enabling asynchronous communication between processes.

### 3. Pipes
Pipes provide a simple mechanism for transferring data between processes. They are commonly used for communication between related processes, such as a parent and its child.

## Requirements

- Linux
- GCC or G++ compiler
- POSIX-compatible environment

## Building and Running

Each example is organized in its own directory.

Navigate to the corresponding directory and follow the instructions provided in its README.