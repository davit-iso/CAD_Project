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

bool ActionDispatcher::checkingPlaneAction(const json& data) {
    if (data.is_array() && data.size() == 7 && data[0] == 0 && data[1] == 0) {
        Vector3D dir1 = parseVector(data[3]);
        Vector3D dir2 = parseVector(data[4]);
        Vector3D cross_product = parseVector(data[5]);
        Vector3D dirs_cross = dir1.cross_prod(dir2);
        Vector3D dirs_cr_op = -dirs_cross;
        bool flag = (dirs_cross == cross_product || dirs_cr_op == cross_product);
        if((dir1.scalar_product(dir2) == 0) && dir1.only_1() && dir2.only_1() && cross_product.only_1() && flag){
            return true;
        }
    }
    throw std::invalid_argument("Incorrect input for plane");
}

bool ActionDispatcher::checkingLineAction(const json& request) {

    return false;
}

bool ActionDispatcher::checkingCircleAction(const json& request) {

    return false;
}

bool ActionDispatcher::checkingPointAction(const json& request) {
    return false;
}

bool ActionDispatcher::checkingDeleteAction(const json& request) {
    return false;
}

json ActionDispatcher::dispatch(const json& request) {
    json response;

    try {
        if (!request.is_array()) {
            throw std::invalid_argument("Request must be an array");
        }

        if(request[0] == 0 && checkingPlaneAction(request)) {
            response["result"] = PlaneAction(&(this->manager)).execute(request);
        } else if(request[0] == 1 && checkingPointAction(request) && manager.get_active_plane()) {

        } else if (request[0] == 2 && checkingLineAction(request) && manager.get_active_plane()) {

        } else if(request[0] == 3 && checkingCircleAction(request) && manager.get_active_plane()) {

        } else if (request[0] == 4 && checkingDeleteAction(request) && manager.get_active_plane()) {

        } else {
            throw std::invalid_argument("Unknown action: " + request[0].dump());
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
