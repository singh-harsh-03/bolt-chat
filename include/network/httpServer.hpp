#pragma once
#include <string>


namespace bolt::network {

struct HttpConfig{
    std::string host;
    int port;
};

class httpServer{
public:
    httpServer(const HttpConfig& config);
    ~httpServer();

    void start_async();
    void stop();

private:
    struct Impl; // PIMPL
    Impl* impl_{};
};
}