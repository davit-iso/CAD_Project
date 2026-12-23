
#include "Server.hpp"

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio.hpp>

#include <csignal>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = net::ip::tcp;

namespace {
volatile std::sig_atomic_t stop_requested = 0;

void handle_stop_signal(int) {
    stop_requested = 1;
}
}

WebSocketServer::WebSocketServer(
    unsigned short port,
    ActionDispatcher& dispatcher
)
    : port(port), dispatcher(dispatcher) {}

void WebSocketServer::run() {
    struct sigaction stop_action {};
    stop_action.sa_handler = handle_stop_signal;
    sigemptyset(&stop_action.sa_mask);
    stop_action.sa_flags = 0;
    sigaction(SIGTERM, &stop_action, nullptr);
    sigaction(SIGINT, &stop_action, nullptr);

    net::io_context ioc{1};

    tcp::acceptor acceptor{
        ioc,
        tcp::endpoint{tcp::v4(), port}
    };
    acceptor.non_blocking(true);

    std::cout << "Server started on port "
              << port << std::endl;

    while (true) {
        if (stop_requested) {
            return;
        }

        tcp::socket socket{ioc};

        boost::system::error_code error;
        acceptor.accept(socket, error);
        if (error) {
            if (stop_requested) {
                return;
            }
            if (error == boost::asio::error::would_block ||
                error == boost::asio::error::try_again) {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                continue;
            }
            throw boost::system::system_error(error);
        }
        socket.non_blocking(false);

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
