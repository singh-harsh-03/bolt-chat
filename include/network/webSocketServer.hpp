#pragma once
#include <boost/asio.hpp>
#include <set>
#include <memory>
#include "clientSession.hpp"

namespace bolt {

class WebSocketServer {
public:
    explicit WebSocketServer(int port);
    void run();

private:
    void do_accept();

    boost::asio::io_context io_context_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::set<std::shared_ptr<ClientSession>> sessions_;
};

} // namespace bolt
