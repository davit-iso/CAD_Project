
#include "Server.hpp"

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio.hpp>

#include <iostream>
#include <string>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;

WebSocketServer::WebSocketServer(
    unsigned short port,
    ActionDispatcher& dispatcher
)
    : port(port), dispatcher(dispatcher) {}

void WebSocketServer::run() {
    net::io_context ioc{1};

    tcp::acceptor acceptor{
        ioc,
        tcp::endpoint{tcp::v4(), port}
    };

    std::cout << "Server started on port "
              << port << std::endl;

    while (true) {
        tcp::socket socket{ioc};

        acceptor.accept(socket);

        try {
            websocket::stream<tcp::socket> ws{
                std::move(socket)
            };

            ws.accept();

            std::cout << "Client connected\n";

            while (true) {
                beast::flat_buffer buffer;

                ws.read(buffer);

                std::string message =
                    beast::buffers_to_string(buffer.data());

                json response;
                try {
                    json request = json::parse(message);
                    response = dispatcher.dispatch(request);
                }
                catch (const json::parse_error& e) {
                    response = {
                        {"id", nullptr},
                        {"success", false},
                        {"error", std::string("Invalid JSON: ") + e.what()}
                    };
                }

                ws.text(true);
                ws.write(net::buffer(response.dump()));
            }
        }
        catch (const beast::system_error& e) {
            if (e.code() != websocket::error::closed) {
                std::cerr << "WebSocket error: "
                          << e.what() << '\n';
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Request error: "
                      << e.what() << '\n';
        }
    }
}
