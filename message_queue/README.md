
# MessageQueueDemo

A Linux C++17 example demonstrating inter-process communication (IPC) using POSIX message queues.

The project contains two independent executables:

- **Sender:** Sends messages through a POSIX message queue.
- **Receiver:** Receives and processes messages from the queue.

## Project Structure

```text
MessageQueueDemo/
├── CMakeLists.txt
├── build.sh
├── include/
│   └── ...
├── receiver/
│   ├── CMakeLists.txt
│   └── msgQ_receiver.cpp
└── sender/
    ├── CMakeLists.txt
    └── msgQ_sender.cpp
```

## Requirements

- Linux
- GCC / G++ with C++17 support
- CMake >= 3.16
- POSIX message queues
- POSIX threads

## Dependencies

Install the required packages:

```bash
sudo apt update
sudo apt install -y build-essential cmake
```

## Build

Make the build script executable:

```bash
chmod +x build.sh
```

Build the project:

```bash
./build.sh
```

Alternatively, build manually:

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

## Run

Open two separate terminals.

**Terminal 1 – Receiver:**

```bash
./build/receiver/receiver
```

**Terminal 2 – Sender:**

```bash
./build/sender/sender
```

Start the receiver before sending messages.

## POSIX Message Queues

POSIX message queues provide communication between independent processes.

Key functions used:

- `mq_open()` – Create or open a message queue.
- `mq_send()` – Send a message.
- `mq_receive()` – Receive a message.
- `mq_close()` – Close a message queue descriptor.

## Useful Linux Commands

Inspect POSIX message queues:

```bash
ls -l /dev/mqueue/
```

Check queue information:

```bash
cat /dev/mqueue/SysCalibCmdMQ
```

Remove a queue:

```bash
rm /dev/mqueue/SysCalibCmdMQ
```

## Clean Build

```bash
rm -rf build
```

![](img/mq.png)