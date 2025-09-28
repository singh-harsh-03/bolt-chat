#include "network/webSocketServer.hpp"
#include <iostream>

int main() {
    try {
        bolt::WebSocketServer server(8080);
        std::cout << "Server running on port 8080..." << std::endl;
        server.run();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return 1;
    }
}
