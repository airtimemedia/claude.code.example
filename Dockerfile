# Multi-stage build for C++20 coroutine web server
FROM ubuntu:22.04 AS builder

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++-11 \
    libboost-all-dev \
    curl \
    && rm -rf /var/lib/apt/lists/*

# Set GCC 11 as default
RUN update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-11 100 \
    && update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-11 100

# Set working directory
WORKDIR /app

# Copy source files
COPY CMakeLists.txt ./
COPY include/ ./include/
COPY src/ ./src/
COPY tests/ ./tests/

# Build the project
RUN mkdir build && cd build \
    && cmake .. \
    && make -j$(nproc)

# Runtime stage
FROM ubuntu:22.04 AS runtime

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libboost-system1.74.0 \
    libboost-thread1.74.0 \
    curl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy built binaries from builder stage
COPY --from=builder /app/build/hello_server /app/
COPY --from=builder /app/build/integration_tests /app/

# Copy test scripts
COPY docker-entrypoint.sh /app/
COPY run-tests.sh /app/

# Make scripts executable
RUN chmod +x /app/docker-entrypoint.sh /app/run-tests.sh

# Expose server port
EXPOSE 8080

# Default command runs the server
ENTRYPOINT ["/app/docker-entrypoint.sh"]
CMD ["server"]