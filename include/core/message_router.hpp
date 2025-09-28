#pragma once
#include <string>

namespace bolt {

class MessageRouter {
public:
    static std::string route(const std::string& rawMessage);
};

} // namespace bolt
