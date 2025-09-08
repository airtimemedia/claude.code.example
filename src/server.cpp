#include "server.hpp"
#include <iostream>
#include <boost/asio/read_until.hpp>
#include <boost/asio/write.hpp>

HelloWorldServer::HelloWorldServer(net::io_context& ioc, unsigned short port)
    : ioc_(ioc)
    , acceptor_(ioc, tcp::endpoint(tcp::v4(), port))
    , port_(port) {
}

void HelloWorldServer::run() {
    running_ = true;
    net::co_spawn(ioc_, listener(), net::detached);
}

void HelloWorldServer::stop() {
    running_ = false;
    acceptor_.close();
}

net::awaitable<void> HelloWorldServer::listener() {
    std::cout << "Server listening on port " << port_ << std::endl;
    
    while (running_) {
        try {
            tcp::socket socket(ioc_);
            co_await acceptor_.async_accept(socket, net::use_awaitable);
            
            net::co_spawn(ioc_, handle_session(std::move(socket)), net::detached);
        } catch (const std::exception& e) {
            if (running_) {
                std::cerr << "Accept error: " << e.what() << std::endl;
            }
            break;
        }
    }
}

net::awaitable<void> HelloWorldServer::handle_session(tcp::socket socket) {
    try {
        beast::flat_buffer buffer;
        http::request<http::string_body> req;
        
        // Read HTTP request
        co_await http::async_read(socket, buffer, req, net::use_awaitable);
        
        // Create HTTP response
        http::response<http::string_body> res{http::status::ok, req.version()};
        res.set(http::field::server, "Hello World Server with co_await");
        res.set(http::field::content_type, "text/html");
        res.keep_alive(req.keep_alive());
        res.body() = R"(<!DOCTYPE html>
<html>
<head>
    <title>Hello World</title>
</head>
<body>
    <h1>Hello World!</h1>
    <p>This server uses C++20 coroutines with Boost.Beast</p>
    <p>Request path: )" + std::string(req.target()) + R"(</p>
    <p>Request method: )" + std::string(req.method_string()) + R"(</p>
</body>
</html>)";
        res.prepare_payload();
        
        // Send HTTP response
        co_await http::async_write(socket, res, net::use_awaitable);
        
        // Gracefully close the socket
        beast::error_code ec;
        socket.shutdown(tcp::socket::shutdown_send, ec);
        
    } catch (const std::exception& e) {
        std::cerr << "Session error: " << e.what() << std::endl;
    }
}