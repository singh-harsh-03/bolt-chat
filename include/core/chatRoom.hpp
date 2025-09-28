#pragma once
#include <string>
#include <set>
#include <memory>

namespace bolt {

class ClientSession;

class ChatRoom {
public:
    void join(std::shared_ptr<ClientSession> session);
    void leave(std::shared_ptr<ClientSession> session);
    void deliver(const std::string& message);

private:
    std::set<std::shared_ptr<ClientSession>> participants_;
};

} // namespace bolt
