#include "PlaneAction.hpp"

PlaneAction::PlaneAction(Manager* manager, Plane* plane) : plane(plane), manager(manager) {}

PlaneAction::PlaneAction(Manager* manager) : plane(nullptr), manager(manager) {}

PlaneAction::PlaneAction(Plane& plane) : plane(&plane), manager(nullptr) {}

json PlaneAction::getPlaneState() const {
    if (!plane) {
        throw std::invalid_argument("Plane is not available");
    }

    return {
        {"id", plane->get_id()},
        {"center", plane->get_center()},
        {"size", plane->get_size()},
        {"dir1", plane->get_dir1()},
        {"dir2", plane->get_dir2()},
        {"cross_product", plane->get_cross_pr()},
        {"plane_type", static_cast<int>(plane->get_plane_type())}
    };
}

json PlaneAction::execute(const json& data) {
    if (!data.contains("operation") || !data["operation"].is_string()) {
        throw std::invalid_argument("Missing operation");
    }

    std::string operation = data["operation"];

    if(operation == "create_plane"){
        if (!manager) {
            throw std::invalid_argument("Manager is not available");
        }

        Point center = data.at("data").at("center").get<Point>();
        double size = data.at("data").at("size").get<double>();
        Vector3D dir1 = data.at("data").at("dir1").get<Vector3D>();
        Vector3D dir2 = data.at("data").at("dir2").get<Vector3D>();
        Vector3D cross_product = data.at("data").at("cross_product").get<Vector3D>();
        /*
        

            Avelacnel PlaneType deduction & avelacnel ayn vorpes funkciaji parametr


        */
        manager->add_plane(center, size, dir1, dir2, cross_product);
        return {
            {"result", "Plane created successfully"},
        };
    }

    if (operation == "get_plane_state") {
        return getPlaneState();
    }

    return getPlaneState();
}