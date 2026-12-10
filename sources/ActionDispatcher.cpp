#include "ActionDispatcher.hpp"

ActionDispatcher::ActionDispatcher(Manager& manager) : manager(manager){}

bool ActionDispatcher::checkingPlaneAction(const json& request) {
    if(request["operation"] == "get_plane_state") {
        return true;
    }
    if(request["operation"] == "create_plane") {
        Vector3D dir1(request["data"]["dir1"][0], request["data"]["dir1"][1], request["data"]["dir1"][2]);
        Vector3D dir2(request["data"]["dir2"][0], request["data"]["dir2"][1], request["data"]["dir2"][2]);
        Vector3D cross_product(request["data"]["cross_product"][0], request["data"]["cross_product"][1], request["data"]["cross_product"][2]);
        Vector3D dirs_cross = dir1.cross_prod(dir2);
        Vector3D dirs_cr_op = -dirs_cross;
        bool flag = (dirs_cross == cross_product || dirs_cr_op == cross_product);
        if((dir1.scalar_product(dir2) == 0) && dir1.only_1() && dir2.only_1() && cross_product.only_1() && flag){
            return true;
        }
        return false;
    }
    return false;
}

bool ActionDispatcher::checkingLineAction(const json& request) {

}

bool ActionDispatcher::checkingCircleAction(const json& request) {

}

bool ActionDispatcher::checkingPointAction(const json& request) {

}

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

        if (!request.contains("operation") ||
            !request["operation"].is_string()) {
            throw std::invalid_argument("Missing or invalid operation");
        }

        std::string actionName = request["action"];

        if(actionName == "plane" && checkingPlaneAction(request)) {
            response["result"] = PlaneAction(&(this->manager)).execute(request["data"]);
        } else if(actionName == "line" && checkingLineAction(request)) {
            
        } else if(actionName == "circle" && checkingCircleAction(request)) {
            
        } else if(actionName == "point" && checkingPointAction(request)) {
            
        } 
        else {
            throw std::invalid_argument("Unknown action: " + actionName);
        }

        response["success"] = true;
        // response["result"] = handler.executeAction(actionName, request["data"]);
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
