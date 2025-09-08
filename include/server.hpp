#pragma once

#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/asio/awaitable.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <string>
#include <memory>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

class HelloWorldServer {
public:
    HelloWorldServer(net::io_context& ioc, unsigned short port);
    
    void run();
    void stop();

private:
    net::awaitable<void> listener();
    net::awaitable<void> handle_session(tcp::socket socket);
    
    net::io_context& ioc_;
    tcp::acceptor acceptor_;
    unsigned short port_;
    bool running_ = false;
};