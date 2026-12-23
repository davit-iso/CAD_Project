#include "CircleAction.hpp"
#include "Plane.hpp"

#include <cmath>

namespace {
Vector3D parseCenter(const json& data)
{
    if (!data.is_array() || data.size() != 3 ||
        !data[0].is_number() || !data[1].is_number() || !data[2].is_number()) {
        throw std::invalid_argument("Circle center must be an array of three numbers");
    }

    return Vector3D(data[0].get<double>(), data[1].get<double>(), data[2].get<double>());
}

Vector3D parseNormal(const json& data)
{
    if (!data.is_array() || data.size() != 3 ||
        !data[0].is_number() || !data[1].is_number() || !data[2].is_number()) {
        throw std::invalid_argument("Circle normal must be an array of three numbers");
    }

    const Vector3D normal(data[0].get<double>(), data[1].get<double>(), data[2].get<double>());
    if (!std::isfinite(normal.get_x()) || !std::isfinite(normal.get_y()) ||
        !std::isfinite(normal.get_z())) {
        throw std::invalid_argument("Circle normal components must be finite");
    }
    return normal;
}
}

CircleAction::CircleAction(Circle* circle) : circle(circle) {}

CircleAction::CircleAction(Plane* plane) : plane(plane) {}

json CircleAction::getCircleState() const {
    if (!circle) {
        throw std::invalid_argument("Circle is not available");
    }

    return {
        {"ID", circle->get_id()},
        {"center", circle->get_center()},
        {"radius", circle->get_rad()},
        {"normal", circle->get_normal()}
    };
}

bool CircleAction::checkingCircleAction(const json& request) {
    if (!plane) {
        throw std::invalid_argument("There isn't any active Plane to create or update a Circle");
    }
    if (!request.is_array() || request.size() < 5 || !request[1].is_number_integer()) {
        throw std::invalid_argument("Invalid Circle action request");
    }

    const int op = request[1].get<int>();
    const int center_index = op == 0 ? 2 : 3;
    const int radius_index = op == 0 ? 3 : 4;
    const long unsigned normal_index = radius_index + 1;
    if (((request.size() != normal_index + 1)) || (!request[radius_index].is_number())) {
        throw std::invalid_argument("Circle request must contain center, radius, and normal");
    }

    const Vector3D center = parseCenter(request[center_index]);
    const double radius = request[radius_index].get<double>();
    if (radius <= 1e-10) {
        throw std::invalid_argument("Circle radius must be a positive number( > 1e-10 )");
    }

    const Vector3D circle_normal = parseNormal(request[normal_index]);
    const double plane_size = plane->get_size();
    const Vector3D plane_normal = plane->get_cross_pr();

    const Vector3D normals_cross = circle_normal.cross_prod(plane_normal);
    if (normals_cross.get_lenght() > 1e-10) {
        return false;
    }


    if(std::abs(center.get_x()) + radius < plane_size / 2 && std::abs(center.get_y()) + radius < plane_size / 2 && std::abs(center.get_z()) + radius < plane_size /2
    && plane->is_point_on_plane(center.get_x(), center.get_y(), center.get_z()))
    {
        return true;
    }
    return false;
}

json CircleAction::execute(const json& data) {
    if (!data.is_array() || data.size() < 5 || !data[1].is_number_integer()) {
        throw std::invalid_argument("Invalid Circle action request");
    }
    if (!plane) {
        throw std::invalid_argument("There isn't any active Plane for Circle action");
    }

    const int op = data[1].get<int>();
    if (op == 0) {
        if (data.size() != 5) {
            throw std::invalid_argument("Circle creation request must contain center, radius, and normal");
        }
        if (!checkingCircleAction(data)) {
            throw std::invalid_argument("Circle center must be on the active Plane");
        }

        const Vector3D center = parseCenter(data[2]);
        const Vector3D normal = parseNormal(data[4]);
        circle = plane->add_circle(center.get_x(), center.get_y(), center.get_z(), data[3].get<double>(), normal);
        if(!circle) {
            throw std::invalid_argument("Circle creation error!");
        }
        json response = {{"result", "Circle created successfully"}};
        circle->set_parent(plane);
        response.update(getCircleState());
        return response;
    }

    if (op == 1) {
        if (data.size() != 6 || !data[2].is_number_integer()) {
            throw std::invalid_argument("Circle update request must contain ID, center, radius, and normal");
        }

        const long long circle_id = data[2].get<long long>();
        circle = plane->get_circle_by_id(circle_id);
        if (!circle) {
            throw std::invalid_argument("There is no Circle with ID - " + std::to_string(circle_id) + " on the ACTIVE PLANE!");
        }
        if (!checkingCircleAction(data)) {
            throw std::invalid_argument("Circle center must be on the active Plane");
        }

        const Vector3D center = parseCenter(data[3]);
        const Vector3D normal = parseNormal(data[5]);
        circle->update(center, data[4].get<double>(), normal);
        json response = {{"result", "Circle updated successfully"}};
        response.update(getCircleState());
        return response;
    }

    throw std::invalid_argument("Unknown Circle operation");
}