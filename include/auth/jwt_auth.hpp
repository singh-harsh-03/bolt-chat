#pragma once
#include <string>
#include <optional>
namespace bolt::auth {
struct Claims{
    std::string sub;
    std::string name;
};

class JwtAuth {
public:
    JwtAuth(std::string secret);

    std::string sign(const Claims& claims, int expires_seconds = 86400);
    std::optional<Claims> verify(const std::string& token) const;

private:
    std::string secret_;
};
}