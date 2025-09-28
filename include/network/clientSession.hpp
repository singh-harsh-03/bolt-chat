#pragma once
#include <boost/asio.hpp>
#include <deque>
#include <memory>
#include <string>

namespace bolt {

class ChatRoom; // forward declaration

class ClientSession : public std::enable_shared_from_this<ClientSession> {
public:
    explicit ClientSession(boost::asio::ip::tcp::socket socket);
    void start();
    void deliver(const std::string& msg);

private:
    void do_read();
    void do_write();

    boost::asio::ip::tcp::socket socket_;
    enum { max_length = 1024 };
    char data_[max_length];
    std::deque<std::string> write_msgs_;
};

} // namespace bolt
