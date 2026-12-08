
#include "ActionDispatcher.hpp"

#include <exception>

ActionDispatcher::ActionDispatcher(ActionHandler& handler)
    : handler(handler) {}

json ActionDispatcher::dispatch(const json& request) {
    json response;

    try {
        if (!request.is_object()) {
            throw std::invalid_argument("Request must be a JSON object");
        }

        response["id"] = request.value("id", json(nullptr));

        if (!request.contains("action") ||
            !request["action"].is_string()) {
            throw std::invalid_argument("Missing or invalid action");
        }

        if (!request.contains("data") ||
            !request["data"].is_object()) {
            throw std::invalid_argument("Missing or invalid data");
        }

        std::string actionName = request["action"];

        response["success"] = true;
        response["result"] =
            handler.executeAction(actionName, request["data"]);
    }
    catch (const std::exception& e) {
        response["success"] = false;
        response["error"] = e.what();
    }
    catch (...) {
        response["success"] = false;
        response["error"] = "Unknown server error";
    }

    return response;
}
