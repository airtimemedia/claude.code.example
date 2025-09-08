# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a C++20 HTTP server implementation using Boost.Beast with coroutines (co_await). The server demonstrates modern asynchronous C++ programming with Docker containerization and Cloudflare Tunnel integration for public URL exposure.

## Build Commands

### Local Development
```bash
# Quick build
./build.sh

# Manual CMake build
mkdir -p build && cd build
cmake ..
make -j$(nproc)

# Run server locally (default port 8080)
./build/hello_server [port]

# Run integration tests (requires server running)
cd build && ./integration_tests
```

### Docker Development
```bash
# Build Docker image
make build

# Run server in container
make run

# Run integration tests in Docker
make test

# Expose server with public HTTPS URL via Cloudflare Tunnel
make tunnel-direct

# View logs
make logs

# Clean up
make clean
```

## Architecture

### Coroutine-based Async Server
The server uses C++20 coroutines with Boost.Asio's `co_await` for asynchronous operations:
- `HelloWorldServer` class in `include/server.hpp` defines the interface
- `server.cpp` implements coroutine-based request handling using `net::awaitable<void>`
- `listener()` coroutine accepts connections
- `handle_session()` coroutine processes HTTP requests/responses
- All async operations use `net::use_awaitable` completion token

### Key Dependencies
- **Boost 1.74+**: Required for Beast (HTTP), Asio (async I/O), System, Thread
- **C++20**: Required for coroutines (`-fcoroutines` flag)
- **CMake 3.20+**: Build system configuration

### Docker Architecture
- **Multi-stage build**: Separate builder and runtime stages for optimized image size
- **Three execution modes**:
  - `server`: Standard HTTP server
  - `test`: Automated integration testing with server lifecycle management
  - `tunnel`: Server with Cloudflare Tunnel for public HTTPS URL
- **cloudflared integration**: Installed in runtime image for tunnel support

## Testing Strategy

Integration tests (`tests/integration_test.cpp`) verify:
1. Basic HTTP response and content validation
2. Multiple sequential requests with different paths
3. Concurrent connections handling
4. Server graceful shutdown

Docker test mode (`run-tests.sh`) provides:
- Automated server startup/shutdown
- Colored test output
- Additional curl-based HTTP tests
- Complete isolation in container

## Important Implementation Details

- Server uses `boost::asio::co_spawn` to launch coroutines with `net::detached` completion
- HTTP parsing/generation handled by Boost.Beast with proper keep-alive support
- Graceful shutdown via signal handlers (SIGINT/SIGTERM) in `main.cpp`
- Docker entrypoint script (`docker-entrypoint.sh`) manages different execution modes
- Cloudflare Tunnel script (`run-with-tunnel.sh`) handles tunnel lifecycle alongside server

## Common Issues and Solutions

- **Boost version**: System requires Boost 1.74+ (adjusted from 1.75 for compatibility)
- **Coroutine support**: Ensure compiler supports C++20 coroutines (GCC 11+, Clang 12+)
- **Docker Compose syntax**: Uses `docker compose` (v2) instead of `docker-compose`
- **Tunnel URLs**: trycloudflare.com URLs are temporary; for production use named tunnels