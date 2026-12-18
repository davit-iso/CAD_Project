#include "PointAction.hpp"
#include "Plane.hpp"

PointAction::PointAction(Point* point) : point(point) {}

PointAction::PointAction(Plane* plane) : plane(plane) {}

json PointAction::getPointState() const {
    return {
        {"x", point->get_vector().get_x()},
        {"y", point->get_vector().get_y()},
        {"z", point->get_vector().get_z()}
    };
}

bool PointAction::checkingPointAction(const json& request, Plane* plane) {
    if(
        (std::abs(request[2][0].get<double>()) > plane->get_size()/2) ||
        (std::abs(request[2][1].get<double>()) > plane->get_size()/2) ||
        (std::abs(request[2][2].get<double>()) > plane->get_size()/2) 
    ){
        throw std::out_of_range("The Point is out of the Plane's bounds!");
    }
    if (request[1] == 0) {
        const Vector3D point(request[2][0], request[2][1], request[2][2]);
        return (std::abs(point.scalar_product(plane->get_cross_pr())) < 1e-10);
    }

    if (request[1] == 1) {
        const Vector3D point(request[2][0], request[2][1], request[2][2]);
        return point.scalar_product(plane->get_cross_pr()) < 1e-10;
    }

    return false;
}

json PointAction::execute(const json& data) {
    if (data[1] == 0) {
        if(!plane) {
            throw std::invalid_argument("There isn't any active Plane to create on it Point");
        }
        if (!checkingPointAction(data, plane)) {
            throw std::invalid_argument("Point isn't on Plane!");
        }

        plane->add_point(data[2][0], data[2][1], data[2][2]);
        return {{"result", "Point created successfully"}};
    }

    if (data[1] == 1) {
        if (!point) {
            throw std::invalid_argument("Point is not available");
        }

        point->update(data[2][0], data[2][1], data[2][2]);
        return getPointState();
    }

    throw std::invalid_argument("Unknown Point operation");
}
