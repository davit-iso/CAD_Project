#include "ActionDispatcher.hpp"

namespace {
Vector3D parseVector(const json& data) {
    if (!data.is_array() || data.size() != 3 ||
        !data[0].is_number() || !data[1].is_number() ||
        !data[2].is_number()) {
        throw std::invalid_argument("Vectors must be arrays of three numbers");
    }

    return Vector3D(
        data[0].get<double>(),
        data[1].get<double>(),
        data[2].get<double>()
    );
}
}

ActionDispatcher::ActionDispatcher(Manager& manager) : manager(manager){}

bool ActionDispatcher::checkingDeleteAction(const json& request) {
    return false;
}

json ActionDispatcher::dispatch(const json& request) {
    json response;

    try {
        if (!request.is_array()) {
            throw std::invalid_argument("Request must be an array");
        }

        if(request[0] == 0) {
            response["result"] = PlaneAction(&(this->manager)).execute(request);
        } else if(request[0] == 1 && manager.get_active_plane()) {
            response["result"] = PointAction(this->manager.get_active_plane()).execute(request);
        } else if (request[0] == 2 && manager.get_active_plane()) {
            response["result"] = LineAction(this->manager.get_active_plane()).execute(request);
        } else if(request[0] == 3 && manager.get_active_plane()) {
            response["result"] = CircleAction(this->manager.get_active_plane()).execute(request);
        } else if (request[0] == 4 && manager.get_active_plane()) {
            
        } else {
            throw std::invalid_argument("Unknown action: " + request[0].get<int>());
        }

        response["success"] = true;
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
