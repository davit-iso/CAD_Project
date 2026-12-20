#include "Server.hpp"
#include "Manager.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <limits>
#include <string>

int main(int argc, char* argv[]) {
    try{
        unsigned long port = 8080;
        if (argc > 2) {
            throw std::invalid_argument("Usage: server [port]");
        }
        if (argc == 2) {
            std::size_t parsed_characters = 0;
            port = std::stoul(argv[1], &parsed_characters);
            if (parsed_characters != std::string(argv[1]).size() || port == 0 || port > 65535) {
                throw std::invalid_argument("Port must be an integer from 1 to 65535");
            }
        }

        Manager& manager = Manager::getInstance();

        ActionDispatcher dispatcher(manager);
        WebSocketServer server(static_cast<unsigned short>(port), dispatcher);
        server.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal server error: " << e.what() << '\n';
        return 1;
    }
    return 0;

}