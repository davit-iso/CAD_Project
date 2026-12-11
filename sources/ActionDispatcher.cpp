#include "ActionDispatcher.hpp"

ActionDispatcher::ActionDispatcher(Manager& manager) : manager(manager){}

bool ActionDispatcher::checkingPlaneAction(const json& data) {
    if(data[1] == 0) {
        Vector3D dir1 = data[2]get<Vector3D>();
        Vector3D dir2 = data[3]get<Vector3D>();
        Vector3D cross_product = data[4]get<Vector3D>();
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

}

bool ActionDispatcher::checkingCircleAction(const json& request) {

}

bool ActionDispatcher::checkingPointAction(const json& request) {

}

json ActionDispatcher::dispatch(const json& request) {
    json response;

    try {
        // if (!request.is_object()) {
        //     throw std::invalid_argument("Request must be a JSON object");
        // }

        // if (!request.contains("action") ||
        //     !request["action"].is_string()) {
        //     throw std::invalid_argument("Missing or invalid action");
        // }

        // if (!request.contains("data") ||
        //     !request["data"].is_object()) {
        //     throw std::invalid_argument("Missing or invalid data");
        // }

        std::string actionName = request["action"];

        if(actionName == "plane" && checkingPlaneAction(request["data"])) {
            response["result"] = PlaneAction(&(this->manager)).execute(request["data"]);
        } else if(actionName == "line" && checkingLineAction(request) && manager.get_plane() != nullptr) {
            
        } else if(actionName == "circle" && checkingCircleAction(request) && manager.get_plane() != nullptr) {
            
        } else if(actionName == "point" && checkingPointAction(request) && manager.get_plane() != nullptr) {
            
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
