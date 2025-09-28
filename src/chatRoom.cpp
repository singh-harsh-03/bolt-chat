#include "core/chatRoom.hpp"
#include "network/clientSession.hpp"

namespace bolt {

void ChatRoom::join(std::shared_ptr<ClientSession> session) {
    participants_.insert(session);
}

void ChatRoom::leave(std::shared_ptr<ClientSession> session) {
    participants_.erase(session);
}

void ChatRoom::deliver(const std::string& message) {
    for (auto& participant : participants_) {
        participant->deliver(message);
    }
}

} // namespace bolt
