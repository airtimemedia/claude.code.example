#!/bin/bash
set -e

echo "============================================"
echo "Starting Hello World Server with Cloudflare Tunnel"
echo "============================================"
echo ""

# Color codes for output
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Start the server in background
echo "Starting server on port 8080..."
/app/hello_server &
SERVER_PID=$!

# Function to cleanup on exit
cleanup() {
    echo ""
    echo "Cleaning up..."
    if kill -0 $SERVER_PID 2>/dev/null; then
        kill $SERVER_PID
        wait $SERVER_PID 2>/dev/null
    fi
    if kill -0 $TUNNEL_PID 2>/dev/null; then
        kill $TUNNEL_PID
        wait $TUNNEL_PID 2>/dev/null
    fi
}

# Set trap to cleanup on exit
trap cleanup EXIT

# Wait for server to start
echo "Waiting for server to be ready..."
for i in {1..10}; do
    if curl -s -o /dev/null -w "%{http_code}" http://localhost:8080 | grep -q "200"; then
        echo -e "${GREEN}Server is ready!${NC}"
        break
    fi
    if [ $i -eq 10 ]; then
        echo -e "${RED}Server failed to start within 10 seconds${NC}"
        exit 1
    fi
    sleep 1
done

echo ""
echo -e "${YELLOW}Starting Cloudflare Tunnel...${NC}"
echo "This will create a public URL for your local server"
echo ""

# Start cloudflared tunnel
cloudflared tunnel --url http://localhost:8080 &
TUNNEL_PID=$!

# Wait for tunnel to establish and capture URL
echo "Waiting for tunnel to establish..."
sleep 5

echo ""
echo "============================================"
echo -e "${GREEN}Server is running with Cloudflare Tunnel!${NC}"
echo "============================================"
echo ""
echo -e "${BLUE}Your server is accessible at the URL shown above${NC}"
echo -e "${YELLOW}Press Ctrl+C to stop the server and tunnel${NC}"
echo ""

# Keep the script running
wait $SERVER_PID