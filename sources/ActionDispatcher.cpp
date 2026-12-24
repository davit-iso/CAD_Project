#include "ActionDispatcher.hpp"

// namespace {
// Vector3D parseVector(const json& data) {
//     if (!data.is_array() || data.size() != 3 ||
//         !data[0].is_number() || !data[1].is_number() ||
//         !data[2].is_number()) {
//         throw std::invalid_argument("Vectors must be arrays of three numbers");
//     }

//     return Vector3D(
//         data[0].get<double>(),
//         data[1].get<double>(),
//         data[2].get<double>()
//     );
// }
// }

ActionDispatcher::ActionDispatcher(Manager& manager) : manager(manager){}

json ActionDispatcher::dispatch(const json& request) {
    json response;

    try {
        if (!request.is_array()) {
            throw std::invalid_argument("Request must be an array");
        }
        if (request.size() < 2) {
            throw std::invalid_argument("Request must contain an action and operation");
        }

        if(request[0].get<int>() == 0 && request[1].is_number_integer()) {           
            if (request[1].get<int>() == 0) {
                if(manager.get_active_plane()) {
                    throw std::invalid_argument("There is an active Plane!!!");
                }
                if(request.size() != 7) {
                   throw std::invalid_argument("Plane's Create action must contain 7 elements!");
                } 
                if (!request[2].is_array() || !request[3].is_array() || !request[4].is_array() || !request[5].is_array() || (!request[6].is_number() && request[6] > 0)) {
                    throw std::invalid_argument("Incorrect input for Plane creation!");
                }
            }
            else if (request[1].get<int>() == 1 && (!manager.get_active_plane() || request.size() != 2)) { 
                throw std::invalid_argument("Wrong input for Saving Plane, read readme again, please!");
            }
            else if(request[1].get<int>() == 2 &&
                (request.size() != 3 || manager.get_active_plane())) {
                throw std::invalid_argument("Wrong input for Selecting Plane, read readme again, please!");
            } else if((request[1].get<int>() > 2) || (request[1].get<int>() < 0)) {
                throw std::invalid_argument("Unknown Plane operation!");
            }
            response["result"] = PlaneAction(&(this->manager)).execute(request);
        }
        else if(request[0].get<int>() == 1) {
            if (!manager.get_active_plane()) {
                throw std::logic_error("There is no active Plane for this Point action!");
            }
            
            Point* tmp = nullptr;
            if (request[1].get<int>() == 0 && request.size() != 3) {
                throw std::invalid_argument("Point creation request must contain 3 elements!");
            } else if(request[1].get<int>() == 1 && request.size() == 4){
                long long p_id = request[2].get<long long>();
                tmp = manager.get_active_plane()->get_point_by_id(p_id);
                if(!tmp) {
                    throw std::invalid_argument("There is no Point with ID - " + std::to_string(p_id) + " on the ACTIVE PLANE!");
                }
            } else if(request[1].get<int>() == 1) {
                throw std::logic_error("Point update request must contain 4 elements!");
            } else if((request[1].get<int>() > 1) || (request[1].get<int>() < 0)) {
                throw std::invalid_argument("Unknown Point operation!");
            }
            response["result"] = PointAction(this->manager.get_active_plane(), tmp).execute(request);
        }
        else if (request[0].get<int>() == 2 && manager.get_active_plane()) {
            if (!manager.get_active_plane()) {
                throw std::logic_error("There is no active Plane for this Line action!");
            }
            Line* tmp = nullptr;
            if(request[1].get<int>() == 0 && request.size() != 4){
                throw std::invalid_argument("Line creation request must contain 4 elements!");
            } else if(request[1] == 1 && request.size() == 5) {
                long long p_id = request[2].get<long long>();
                tmp = manager.get_active_plane()->get_line_by_id(p_id);
                if(!tmp) {
                    throw std::invalid_argument("There is no Line with ID - " + std::to_string(p_id) + " on the ACTIVE PLANE!");
                }
            } else if(request[1].get<int>() == 1) {
                throw std::logic_error("Line update request must contain 5 elements!");
            } else if((request[1].get<int>() > 1) || (request[1].get<int>() < 0)) {
                throw std::invalid_argument("Unknown Line operation!");
            }
            response["result"] = LineAction(this->manager.get_active_plane()).execute(request);
        }
        else if(request[0].get<int>() == 3) {
            if (!manager.get_active_plane()) {
                throw std::logic_error("There is no active Plane for this Circle action!");
            }
            if(request.size() < 5 || !request[1].is_number_integer() ||
               (request[1].get<int>() == 0 && !request[2].is_array()) ||
               (request[1].get<int>() == 1 && !request[2].is_number_integer())) {
                throw std::invalid_argument("Incorrect input for Circle Action!");
            }
            Circle* tmp = nullptr;
            if(request[1] == 1 && request.size() == 6) {
                long long p_id = request[2].get<long long>();
                tmp = manager.get_active_plane()->get_circle_by_id(p_id);
                if(!tmp) {
                    throw std::invalid_argument("There is no Circle with ID - " + std::to_string(p_id) + " on the ACTIVE PLANE!");
                }
            }   
            else if(request[1].get<int>() == 1) {
                throw std::logic_error("Circle update request must contain 6 elements!");
            } else if((request[1].get<int>() > 1) || (request[1].get<int>() < 0)) {
                throw std::invalid_argument("Unknown Circle operation!");
            }
            response["result"] = CircleAction(this->manager.get_active_plane()).execute(request);
        }
        else if ((request[0].get<int>() == 4 || request[0].get<int>() == 5) && request.size() == 2) {
            if (!manager.get_active_plane() && request[0].get<int>() == 4) {
                throw std::logic_error("There is no active Plane for Delete action!");
            }
            response["result"] = DeleteAction(manager.get_active_plane(), &manager).execute(request);
        } 
        else if(request[0].get<int>() == 6) {
            if(request.size() != 4 || (request[1].get<double>() < 1e-10) || !request[3].is_array()) {
                throw std::invalid_argument("Wrong input for Extrude Action!");
            }
            response["result"] = ExtrudeAction(&manager).execute(request);
        }
        else {
            throw std::invalid_argument(
                "Unknown action: " + std::to_string(request[0].get<int>())
            );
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