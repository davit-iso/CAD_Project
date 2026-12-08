
#pragma once

#include "ActionDispatcher.hpp"

class WebSocketServer {
private:
    unsigned short port;
    ActionDispatcher& dispatcher;

public:
    WebSocketServer(
        unsigned short port,
        ActionDispatcher& dispatcher
    );

    void run();
};
