# HTTP Server in C++

A lightweight **HTTP server built in C++** that listens for incoming TCP connections, parses HTTP requests, and returns appropriate HTTP responses.  
This project demonstrates how web servers work at a low level by implementing HTTP communication directly using sockets.

---

## Overview

This project implements a basic HTTP server from scratch using **C++ and socket programming**. The server listens on a specified port, accepts client connections, processes HTTP requests, and sends HTTP responses back to the client.

It helps understand the fundamental components of web servers such as:

- TCP socket communication
- HTTP request parsing
- HTTP response generation
- Server request handling loop

---

## Features

- TCP socket based HTTP server
- Handles incoming client connections
- Parses HTTP requests
- Sends HTTP responses
- Supports basic HTTP methods (e.g., `GET`)
- Lightweight and minimal implementation
- Runs locally and can be accessed via a browser

---

## Architecture

The server follows a simple request-response architecture.

```
Client (Browser / curl)
        │
        ▼
   HTTP Request
        │
        ▼
   TCP Socket Server
        │
        ▼
Request Parsing
        │
        ▼
Response Generation
        │
        ▼
   HTTP Response
        │
        ▼
      Client
```

---

## Project Structure

```
.
├── main.cpp
└── README.md
```

---

## Requirements

- C++17 or later
- Linux / macOS (or Windows with socket support)
- g++ compiler

---

## Compilation

Compile the server using g++:

```bash
g++ main.cpp -o server
```

---

## Running the Server

Start the server:

```bash
./server
```

The server will start listening on a specified port (for example `8080`).

---

## Testing the Server

### Using a Browser

Open your browser and go to:

```
http://localhost:8080
```

---

### Using curl

You can test the server with:

```bash
curl http://localhost:8080
```

---

## Example HTTP Request

```
GET / HTTP/1.1
Host: localhost:8080
```

---

## Example HTTP Response

```
HTTP/1.1 200 OK
Content-Type: text/plain

Hello from C++ HTTP Server
```

---

## Learning Objectives

This project demonstrates important networking and systems concepts:

- Socket programming
- TCP communication
- HTTP protocol basics
- Request-response architecture
- Server loop design

Understanding these concepts helps build deeper knowledge of how frameworks like:

- Node.js
- Nginx
- Apache
- Express

work internally.

---

## Possible Improvements

Future improvements for this server could include:

- Support for multiple HTTP methods (`POST`, `PUT`, `DELETE`)
- Multi-threaded request handling
- Static file serving
- Logging
- HTTP header parsing
- REST API support
- Non-blocking I/O with `epoll` or `select`

---

## License

MIT License
