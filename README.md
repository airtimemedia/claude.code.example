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

### Local Build
```bash
mkdir build
cd build
cmake ..
make
# Or use the convenience script:
./build.sh
```

### Docker Build
```bash
# Build Docker image
docker build -t hello-world-server:latest .
# Or use Make:
make build
```

## Running the Server

### Local Execution
```bash
# Default port 8080
./hello_server

# Custom port
./hello_server 3000
```

### Docker Execution
```bash
# Using Docker directly
docker run -p 8080:8080 hello-world-server:latest server

# Using Docker Compose
docker compose up hello-server

# Using Make
make run
```

## Running Tests

### Local Tests
First, start the server in one terminal:
```bash
./hello_server
```

Then run the integration tests in another terminal:
```bash
cd build && ./integration_tests
```

### Docker Tests
```bash
# Run all tests in Docker (server starts automatically)
docker run --rm hello-world-server:latest test

# Using Make
make test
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
├── Dockerfile              # Multi-stage Docker build
├── docker-compose.yml      # Container orchestration
├── docker-entrypoint.sh    # Container entry script
├── run-tests.sh           # Automated test runner
├── Makefile               # Build and run shortcuts
├── build.sh               # Local build script
├── include/
│   └── server.hpp         # Server class definition
├── src/
│   ├── main.cpp          # Application entry point
│   └── server.cpp        # Server implementation with co_await
└── tests/
    └── integration_test.cpp  # Integration test suite
```

## Docker Features

- **Multi-stage build**: Optimized image size with separate builder and runtime stages
- **Automated testing**: Run complete test suite in isolated container
- **Health checks**: Built-in health monitoring for production deployments
- **Docker Compose**: Easy container management with service definitions
- **Cloudflare Tunnel**: Expose local server with public HTTPS URL
- **Make targets**: Convenient commands for common operations

## Cloudflare Tunnel Support

The Docker image includes Cloudflare Tunnel (cloudflared) for exposing your local server to the internet with a public HTTPS URL.

### Running with Tunnel

```bash
# Using Make
make tunnel-direct

# Using Docker directly
docker run --rm -it hello-world-server:latest tunnel

# Using Docker Compose
make tunnel
```

When running with tunnel mode, the server will:
1. Start the hello world server locally
2. Create a Cloudflare Tunnel with a public URL
3. Display the public HTTPS URL (e.g., https://your-tunnel.trycloudflare.com)
4. Route all traffic from the public URL to your local server

**Note**: The trycloudflare.com URLs are temporary and for testing only. For production use, set up a named tunnel with your Cloudflare account.