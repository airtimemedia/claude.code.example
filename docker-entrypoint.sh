#!/bin/bash
set -e

case "$1" in
    server)
        echo "Starting Hello World Server..."
        exec /app/hello_server
        ;;
    test)
        echo "Running integration tests..."
        exec /app/run-tests.sh
        ;;
    bash)
        exec /bin/bash
        ;;
    *)
        echo "Usage: $0 {server|test|bash}"
        echo "  server - Run the hello world server"
        echo "  test   - Run integration tests"
        echo "  bash   - Start bash shell"
        exit 1
        ;;
esac