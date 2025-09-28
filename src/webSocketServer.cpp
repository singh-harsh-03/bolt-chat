#include "network/webSocketServer.hpp"
#include "core/message_router.hpp"

namespace bolt {

WebSocketServer::WebSocketServer(int port)
    : acceptor_(io_context_, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) {}

void WebSocketServer::run() {
    do_accept();
    io_context_.run();
}

void WebSocketServer::do_accept() {
    acceptor_.async_accept([this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
        if (!ec) {
            auto session = std::make_shared<ClientSession>(std::move(socket));
            sessions_.insert(session);
            session->start();
        }
        do_accept();
    });
}

} // namespace bolt
