#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <cassert>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

bool test_server_response() {
    try {
        net::io_context ioc;
        
        // Connect to server
        tcp::resolver resolver(ioc);
        tcp::socket socket(ioc);
        
        auto const results = resolver.resolve("127.0.0.1", "8080");
        net::connect(socket, results.begin(), results.end());
        
        // Send HTTP request
        http::request<http::string_body> req{http::verb::get, "/test", 11};
        req.set(http::field::host, "localhost");
        req.set(http::field::user_agent, "Integration Test");
        
        http::write(socket, req);
        
        // Receive HTTP response
        beast::flat_buffer buffer;
        http::response<http::string_body> res;
        http::read(socket, buffer, res);
        
        // Verify response
        if (res.result() != http::status::ok) {
            std::cerr << "Unexpected status: " << res.result_int() << std::endl;
            return false;
        }
        
        if (res.body().find("Hello World!") == std::string::npos) {
            std::cerr << "Response body doesn't contain 'Hello World!'" << std::endl;
            return false;
        }
        
        // Close socket
        beast::error_code ec;
        socket.shutdown(tcp::socket::shutdown_both, ec);
        
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Test error: " << e.what() << std::endl;
        return false;
    }
}

bool test_multiple_requests() {
    try {
        const int num_requests = 5;
        int successful_requests = 0;
        
        for (int i = 0; i < num_requests; ++i) {
            net::io_context ioc;
            tcp::resolver resolver(ioc);
            tcp::socket socket(ioc);
            
            auto const results = resolver.resolve("127.0.0.1", "8080");
            net::connect(socket, results.begin(), results.end());
            
            // Send request with different paths
            std::string path = "/request_" + std::to_string(i);
            http::request<http::string_body> req{http::verb::get, path, 11};
            req.set(http::field::host, "localhost");
            req.set(http::field::user_agent, "Integration Test");
            
            http::write(socket, req);
            
            // Receive response
            beast::flat_buffer buffer;
            http::response<http::string_body> res;
            http::read(socket, buffer, res);
            
            if (res.result() == http::status::ok && 
                res.body().find(path) != std::string::npos) {
                successful_requests++;
            }
            
            beast::error_code ec;
            socket.shutdown(tcp::socket::shutdown_both, ec);
        }
        
        return successful_requests == num_requests;
        
    } catch (const std::exception& e) {
        std::cerr << "Multiple requests test error: " << e.what() << std::endl;
        return false;
    }
}

bool test_concurrent_connections() {
    try {
        const int num_threads = 3;
        const int requests_per_thread = 2;
        std::vector<std::thread> threads;
        std::atomic<int> successful_requests(0);
        
        auto worker = [&successful_requests, requests_per_thread]() {
            for (int i = 0; i < requests_per_thread; ++i) {
                try {
                    net::io_context ioc;
                    tcp::resolver resolver(ioc);
                    tcp::socket socket(ioc);
                    
                    auto const results = resolver.resolve("127.0.0.1", "8080");
                    net::connect(socket, results.begin(), results.end());
                    
                    http::request<http::string_body> req{http::verb::get, "/concurrent", 11};
                    req.set(http::field::host, "localhost");
                    req.set(http::field::user_agent, "Concurrent Test");
                    
                    http::write(socket, req);
                    
                    beast::flat_buffer buffer;
                    http::response<http::string_body> res;
                    http::read(socket, buffer, res);
                    
                    if (res.result() == http::status::ok) {
                        successful_requests++;
                    }
                    
                    beast::error_code ec;
                    socket.shutdown(tcp::socket::shutdown_both, ec);
                    
                } catch (...) {
                    // Ignore individual connection errors in stress test
                }
            }
        };
        
        // Launch threads
        for (int i = 0; i < num_threads; ++i) {
            threads.emplace_back(worker);
        }
        
        // Wait for all threads
        for (auto& t : threads) {
            t.join();
        }
        
        return successful_requests >= (num_threads * requests_per_thread * 0.8); // Allow 80% success rate
        
    } catch (const std::exception& e) {
        std::cerr << "Concurrent connections test error: " << e.what() << std::endl;
        return false;
    }
}

int main() {
    std::cout << "Running integration tests..." << std::endl;
    std::cout << "Note: Make sure the server is running on port 8080" << std::endl;
    
    // Wait a bit for server to be ready
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    int passed = 0;
    int total = 0;
    
    // Test 1: Basic response
    std::cout << "Test 1: Basic server response... ";
    total++;
    if (test_server_response()) {
        std::cout << "PASSED" << std::endl;
        passed++;
    } else {
        std::cout << "FAILED" << std::endl;
    }
    
    // Test 2: Multiple sequential requests
    std::cout << "Test 2: Multiple sequential requests... ";
    total++;
    if (test_multiple_requests()) {
        std::cout << "PASSED" << std::endl;
        passed++;
    } else {
        std::cout << "FAILED" << std::endl;
    }
    
    // Test 3: Concurrent connections
    std::cout << "Test 3: Concurrent connections... ";
    total++;
    if (test_concurrent_connections()) {
        std::cout << "PASSED" << std::endl;
        passed++;
    } else {
        std::cout << "FAILED" << std::endl;
    }
    
    std::cout << "\nTest Results: " << passed << "/" << total << " passed" << std::endl;
    
    return (passed == total) ? 0 : 1;
}