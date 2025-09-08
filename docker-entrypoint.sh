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
    tunnel)
        echo "Starting server with Cloudflare Tunnel..."
        exec /app/run-with-tunnel.sh
        ;;
    bash)
        exec /bin/bash
        ;;
    *)
        echo "Usage: $0 {server|test|tunnel|bash}"
        echo "  server - Run the hello world server"
        echo "  test   - Run integration tests"
        echo "  tunnel - Run server with Cloudflare Tunnel (public URL)"
        echo "  bash   - Start bash shell"
        exit 1
        ;;
esac