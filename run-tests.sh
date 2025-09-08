#!/bin/bash
set -e

echo "============================================"
echo "Starting automated integration test suite"
echo "============================================"
echo ""

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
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
echo "Running integration tests..."
echo "----------------------------"

# Run the integration test binary
/app/integration_tests
TEST_RESULT=$?

echo ""
echo "----------------------------"

if [ $TEST_RESULT -eq 0 ]; then
    echo -e "${GREEN}All integration tests PASSED!${NC}"
else
    echo -e "${RED}Some integration tests FAILED!${NC}"
    exit $TEST_RESULT
fi

# Additional curl-based tests
echo ""
echo "Running additional HTTP tests..."
echo "----------------------------"

# Test 1: Check server response
echo -n "Test: Basic HTTP GET... "
RESPONSE=$(curl -s -o /dev/null -w "%{http_code}" http://localhost:8080/)
if [ "$RESPONSE" = "200" ]; then
    echo -e "${GREEN}PASSED${NC}"
else
    echo -e "${RED}FAILED (HTTP $RESPONSE)${NC}"
    exit 1
fi

# Test 2: Check response content
echo -n "Test: Response content validation... "
if curl -s http://localhost:8080/ | grep -q "Hello World!"; then
    echo -e "${GREEN}PASSED${NC}"
else
    echo -e "${RED}FAILED${NC}"
    exit 1
fi

# Test 3: Check different paths
echo -n "Test: Path handling... "
if curl -s http://localhost:8080/test/path | grep -q "/test/path"; then
    echo -e "${GREEN}PASSED${NC}"
else
    echo -e "${RED}FAILED${NC}"
    exit 1
fi

# Test 4: Check POST method
echo -n "Test: POST method handling... "
RESPONSE=$(curl -s -X POST http://localhost:8080/post-test)
if echo "$RESPONSE" | grep -q "POST"; then
    echo -e "${GREEN}PASSED${NC}"
else
    echo -e "${RED}FAILED${NC}"
    exit 1
fi

echo ""
echo "============================================"
echo -e "${GREEN}All tests completed successfully!${NC}"
echo "============================================"

exit 0