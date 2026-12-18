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
            if (request[1] == 0) {
                if(manager.get_active_plane()) {
                    throw std::invalid_argument("There is an active Plane!!!");
                }
                if(request.size() != 7) {
                   throw std::invalid_argument("Plane's Create action must contain 7 elements!");
                } 
                if (!request[2].is_array() || !request[3].is_array() || !request[4].is_array() || !request[5].is_array() || !request[6].is_number() && request[6] > 0) {
                    throw std::invalid_argument("Incorrect input for Plane creation!");
                }
            }
            else if (request[1] == 1 && (!manager.get_active_plane() || request.size() != 2)) { 
                throw std::invalid_argument("Wrong input for Saving Plane, read readme again, please!");
            }
            else if(request[1] == 2 && (request.size() != 3 || manager.get_active_plane())) { 
                throw std::invalid_argument("Wrong input for Selecting Plane, read readme again, please!");
            } 
            response["result"] = PlaneAction(&(this->manager)).execute(request);
        }
        else if(request[0] == 1) {
            response["result"] = PointAction(this->manager.get_active_plane()).execute(request);
        }
        else if (request[0] == 2 && manager.get_active_plane()) {
            response["result"] = LineAction(this->manager.get_active_plane()).execute(request);
        }
        else if(request[0] == 3 && manager.get_active_plane()) {
            response["result"] = CircleAction(this->manager.get_active_plane()).execute(request);
        }
        else if (request[0] == 4 && manager.get_active_plane()) {
        } 
        else {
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
