#include "server.hpp"
#include <iostream>
#include <thread>
#include <csignal>

std::unique_ptr<HelloWorldServer> g_server;
net::io_context* g_ioc = nullptr;

void signal_handler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        std::cout << "\nShutting down server..." << std::endl;
        if (g_server) {
            g_server->stop();
        }
        if (g_ioc) {
            g_ioc->stop();
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        unsigned short port = 8080;
        
        if (argc > 1) {
            port = static_cast<unsigned short>(std::atoi(argv[1]));
        }
        
        // Setup signal handlers
        std::signal(SIGINT, signal_handler);
        std::signal(SIGTERM, signal_handler);
        
        // Create io_context with concurrency hint
        net::io_context ioc(1);
        g_ioc = &ioc;
        
        // Create and run server
        g_server = std::make_unique<HelloWorldServer>(ioc, port);
        g_server->run();
        
        std::cout << "Starting Hello World Server on port " << port << std::endl;
        std::cout << "Press Ctrl+C to stop" << std::endl;
        
        // Run the io_context
        ioc.run();
        
        std::cout << "Server stopped" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}