
#include "PointAction.hpp"

PointAction::PointAction(Point& point) : point(point) {}

json PointAction::getPointState() const {
    return {
        {"id", point.get_id()},
        {"x", point.get_vector().get_x()},
        {"y", point.get_vector().get_y()},
        {"z", point.get_vector().get_z()}
    };
}

json PointAction::execute(const json& data) {

    if (!data.contains("operation") || !data["operation"].is_string()){
        throw std::invalid_argument(
            "Missing operation"
        );
    }

    std::string operation = data["operation"];

    if (operation == "get_id") {
        return {
            {"id", point.get_id()}
        };
    }

    if(operation == "update_by_vector"){
        Vector3D vec = data.at("vector").get<Vector3D>();
        point.update(vec);

        return getPointState();
    }

    if(operation == "update_by_coordinates"){
        double x = data.at("x").get<double>();
        double y = data.at("y").get<double>();
        double z = data.at("z").get<double>();
        point.update(x, y, z);

        return getPointState();
    }

    if(operation == "get_unit"){
        Vector3D vec = data.at("vector").get<Vector3D>();
        vec = vec.get_unit();

        return {
            {"unit_vector", vec}
        };
    }

    throw std::invalid_argument(
        "Unknown Point operation: " + operation
    );
}
