#include "core/message_router.hpp"

namespace bolt {

std::string MessageRouter::route(const std::string& rawMessage) {
    // TODO: parse message type, handle commands, etc.
    return "[echo] " + rawMessage;
}

} // namespace bolt
