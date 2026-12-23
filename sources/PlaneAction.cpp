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

PlaneAction::PlaneAction(Manager* manager) : plane(manager->get_active_plane()), manager(manager) {}

PlaneAction::PlaneAction(Plane& plane) : plane(&plane), manager(nullptr) {}

void PlaneAction::checkingPlaneAction(const json& data) { 
    if (!data.is_array() || data.size() < 2 || !data[1].is_number_integer()) {
        throw std::invalid_argument("Invalid Plane action request");
    }

    if(data[1] == 0) {
        if (data.size() != 7 || !data[6].is_number()) {
            throw std::invalid_argument("Plane creation request must contain center, directions, normal, and size");
        }

        Vector3D center = parseVector(data[2]);
        Vector3D dir1 = parseVector(data[3]);
        Vector3D dir2 = parseVector(data[4]);
        Vector3D cross_product = parseVector(data[5]);
        Vector3D dirs_cross = dir1.cross_prod(dir2);
        Vector3D dirs_cr_op = -dirs_cross;
        bool flag_center = (center.check_center());
        bool flag = (dirs_cross == cross_product || dirs_cr_op == cross_product);
        double size = data[6];
        bool flag_center_cross = (center.scalar_product(cross_product) < 1e-10);
        bool center_limit = (std::abs(center.get_x()) < 1000 && std::abs(center.get_y()) < 1000 && std::abs(center.get_z()) < 1000);
        if((!flag_center || dir1.scalar_product(dir2) > 1e-10) || !dir1.only_1() || !dir2.only_1() || !cross_product.only_1() || !flag || !flag_center_cross || !center_limit || size > 2000 || size < 100){
            throw std::invalid_argument("Please, read readme again, incorrect input for Plane!");
        } 
    }
}

json PlaneAction::getPlaneState() const {
    Plane* active_plane = plane
        ? plane
        : (manager ? manager->get_active_plane() : nullptr);

    if (!active_plane) {
        throw std::invalid_argument("Plane is not available");
    }

    std::string pl_type;
    switch (active_plane->get_plane_type()) {
        case Front:
            pl_type = "Front";
            break;
        case Back:
            pl_type = "Back";
            break;
        case Top:
            pl_type = "Top";
            break;
        case Bottom:
            pl_type = "Bottom";
            break;
        case Left:
            pl_type = "Left";
            break;
        case Right:
            pl_type = "Right";
            break;
        default:
            throw std::logic_error("Invalid Plane type");
    }
    return {
        {"center", active_plane->get_center()},
        {"size", active_plane->get_size()},
        {"dir1", active_plane->get_dir1()},
        {"dir2", active_plane->get_dir2()},
        {"cross_product", active_plane->get_cross_pr()},
        {"ID", active_plane->get_id()},
        {"Plane type", pl_type}
    };
}

json PlaneAction::execute(const json& data) {
    json response;

    checkingPlaneAction(data);

    if(data[1] == 0) {
        const Point center = parsePoint(data[2]); 
        const Vector3D dir1 = parseVector(data[3]);
        const Vector3D dir2 = parseVector(data[4]);
        const Vector3D cross_product = parseVector(data[5]);

        try{
            manager->add_plane(center, data[6].get<double>(), dir1, dir2, cross_product);
            response = {{"result","Plane created successfully"}};
        }
        catch(const std::exception& e){
            throw;
        }
    }

    else if(data[1] == 1) {
        manager->save_active_plane();
        if(manager->get_active_plane()){
            throw std::logic_error("Error while saving the plane!");
        }
        return response = {"The Plane saved successfully"};
    }

    else if(data[1] == 2 && data[2].is_number()) {
        if(manager->get_active_plane()){
            throw std::logic_error("There is an active Plane!");
        }
        try{
            manager->set_active_plane(data[2]);
            response = {{"result","Plane selected successfully"}};
        }
        catch(const std::exception& e) {
            throw;
        }
    }
    response.update(getPlaneState());
    return response;
}