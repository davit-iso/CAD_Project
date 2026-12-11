#include "Server.hpp"
#include "Manager.hpp"

#include <exception>
#include <iostream>
#include <memory>

int main() {
    try{
        Manager& manager = Manager::getInstance();

        ActionDispatcher dispatcher(manager);
        WebSocketServer server(8080, dispatcher);
        server.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal server error: " << e.what() << '\n';
        return 1;
    }
    return 0;

}