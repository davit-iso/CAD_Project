#include "PlaneAction.hpp"

namespace {
Point parsePoint(const json& data) {
    if (!data.is_array() || data.size() != 3 ||
        !data[0].is_number() || !data[1].is_number() ||
        !data[2].is_number()) {
        throw std::invalid_argument("Coordinates must be an array of three numbers");
    }

    return Point(
        data[0].get<double>(),
        data[1].get<double>(),
        data[2].get<double>()
    );
}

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

PlaneAction::PlaneAction(Manager* manager, Plane* plane) : plane(plane), manager(manager) {}

PlaneAction::PlaneAction(Manager* manager) : plane(nullptr), manager(manager) {}

PlaneAction::PlaneAction(Plane& plane) : plane(&plane), manager(nullptr) {}

bool PlaneAction::checkingPlaneAction(const json& data) { 
        Vector3D dir1 = parseVector(data[3]);
        Vector3D dir2 = parseVector(data[4]);
        Vector3D cross_product = parseVector(data[5]);
        Vector3D dirs_cross = dir1.cross_prod(dir2);
        Vector3D dirs_cr_op = -dirs_cross;
        bool flag = (dirs_cross == cross_product || dirs_cr_op == cross_product);
        if((dir1.scalar_product(dir2) == 0) && dir1.only_1() && dir2.only_1() && cross_product.only_1() && flag){
            return true;
        } 
        else{
            std::string error_message;
            if(dir1.scalar_product(dir2) == 0) {
                error_message = "Direction 1 must contains only 1 component |1|, and other must be 0\n";
            } 
            if(!dir1.only_1()) {
                error_message += "Direction 1 must contains only 1 component |1|, and other must be 0\n";
            } 
            if(!dir2.only_1()) {
                error_message += "Direction 2 must contains only 1 component |1|, and other must be 0\n";
            } 
            if(!cross_product.only_1()) {
                error_message += "Cross product(normal) must contains only 1 component |1|, and other must be 0\n";
            }  
            if(flag) {
                error_message += "Cross product must be perpendicular to Direction 1 and Direction 2\n";
            }
        }
    
    throw std::invalid_argument("Incorrect input for plane: + " + error_message);
}

json PlaneAction::getPlaneState() const {
    if (!plane) {
        throw std::invalid_argument("Plane is not available");
    }

    return {
        {"center", plane->get_center()},
        {"size", plane->get_size()},
        {"dir1", plane->get_dir1()},
        {"dir2", plane->get_dir2()},
        {"cross_product", plane->get_cross_pr()},
        //{"plane_type", static_cast<int>(plane->get_plane_type())}
    };
}

json PlaneAction::execute(const json& data) {

    if(!checkingPlaneAction(data)){
        throw std::invalid_argument("Logic error when was created plane!");
    }

    const Point center = parsePoint(data[2]);
    const Vector3D dir1 = parseVector(data[3]);
    const Vector3D dir2 = parseVector(data[4]);
    const Vector3D cross_product = parseVector(data[5]);

    manager->add_plane(center, data[6].get<double>(), dir1, dir2, cross_product);

    return {{"result", "Plane created successfully"}};
}