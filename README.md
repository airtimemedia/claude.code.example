# Hello World Web Server with C++20 Coroutines

A simple HTTP server implementation using Boost.Beast with C++20 coroutines (co_await).

## Features

- HTTP server using Boost.Beast
- C++20 coroutines with co_await for asynchronous operations
- Clean shutdown handling (SIGINT/SIGTERM)
- Integration tests
- CMake build system

## Requirements

- C++20 compatible compiler (GCC 10+, Clang 12+)
- CMake 3.20+
- Boost 1.75+ (with Beast, Asio, System, Thread, Coroutine)

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running the Server

```bash
# Default port 8080
./hello_server

# Custom port
./hello_server 3000
```

## Running Tests

First, start the server in one terminal:
```bash
./hello_server
```

Then run the integration tests in another terminal:
```bash
make run_tests
# or
./integration_tests
```

## API

The server responds to all HTTP requests with an HTML page containing:
- "Hello World!" message
- Request path
- Request method

Example:
```bash
curl http://localhost:8080/test
```

## Project Structure

```
.
├── CMakeLists.txt
├── README.md
├── include/
│   └── server.hpp
├── src/
│   ├── main.cpp
│   └── server.cpp
└── tests/
    └── integration_test.cpp
```