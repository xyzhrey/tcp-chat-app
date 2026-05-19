# Multi-Client TCP Chat Application

A multi-client TCP chat application built in C++ using socket programming and multithreading.

## Features
- TCP/IP socket communication
- Multi-client support
- Real-time messaging
- Thread-per-client architecture
- Concurrent message handling

## Technologies
- C++
- POSIX Sockets
- Multithreading
- Linux/Termux

## Compilation

```bash
clang++ server.cpp -o server -pthread
clang++ client.cpp -o client -pthread
