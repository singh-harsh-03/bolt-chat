#include "network/clientSession.hpp"
#include "core/message_router.hpp"
#include <iostream>

namespace bolt {

ClientSession::ClientSession(boost::asio::ip::tcp::socket socket)
    : socket_(std::move(socket)) {}

void ClientSession::start() {
    do_read();
}

void ClientSession::deliver(const std::string& msg) {
    bool write_in_progress = !write_msgs_.empty();
    write_msgs_.push_back(msg);
    if (!write_in_progress) {
        do_write();
    }
}

void ClientSession::do_read() {
    auto self(shared_from_this());
    socket_.async_read_some(boost::asio::buffer(data_, max_length),
        [this, self](boost::system::error_code ec, std::size_t length) {
            if (!ec) {
                std::string received(data_, length);
                std::string response = MessageRouter::route(received);
                deliver(response);
                do_read();
            } else {
                socket_.close();
            }
        });
}

void ClientSession::do_write() {
    auto self(shared_from_this());
    boost::asio::async_write(socket_, boost::asio::buffer(write_msgs_.front()),
        [this, self](boost::system::error_code ec, std::size_t /*length*/) {
            if (!ec) {
                write_msgs_.pop_front();
                if (!write_msgs_.empty()) {
                    do_write();
                }
            } else {
                socket_.close();
            }
        });
}

} // namespace bolt
