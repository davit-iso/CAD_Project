#include "LineAction.hpp"
#include "PointAction.hpp"
#include "Server.hpp"
#include "CircleAction.hpp"

#include <exception>
#include <iostream>
#include <memory>

int main() {
    try {
        Point p1(0, 0, 0);
        Point p2(5, 0, 0);
        Point point(0, 0, 0);
        Line line(p1, p2);
        Circle circle(p2, 3.14);

        ActionHandler handler;
        handler.registerAction("point", std::make_unique<PointAction>(point));
        handler.registerAction("line", std::make_unique<LineAction>(line));
        handler.registerAction("circle", std::make_unique<CircleAction>(circle));
        handler.registerAction("point2", std::make_unique<PointAction>(p1));

        ActionDispatcher dispatcher(handler);
        WebSocketServer server(8080, dispatcher);
        server.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal server error: " << e.what() << '\n';
        return 1;
    }
    std::cout << "Main function completed successfully." << std::endl;
    return 0;
}
