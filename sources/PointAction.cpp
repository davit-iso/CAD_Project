#include "PointAction.hpp"
#include "Plane.hpp"

PointAction::PointAction(Point *point) : point(point) {}

PointAction::PointAction(Plane *plane, Point *point) : plane(plane), point(point) {}

json PointAction::getPointState() const
{
    return {
        {"ID", point->get_id()},
        {"x", point->get_vector().get_x()},
        {"y", point->get_vector().get_y()},
        {"z", point->get_vector().get_z()}};
}

bool PointAction::checkingPointAction(const json &request, Plane *plane)
{
    const std::size_t coordinates_index = request[1] == 0 ? 2 : 3;
    if (!request[coordinates_index].is_array() || request[coordinates_index].size() != 3 ||
        !request[coordinates_index][0].is_number() ||
        !request[coordinates_index][1].is_number() ||
        !request[coordinates_index][2].is_number()) {
        throw std::invalid_argument("Point coordinates must be an array of three numbers");
    }

    if(request[1] == 1 && point->get_parent() != plane){
        throw std::logic_error("The updated Point must be on Active Plane!");
    }

    double tmp_x = request[coordinates_index][0].get<double>();
    double tmp_y = request[coordinates_index][1].get<double>();
    double tmp_z = request[coordinates_index][2].get<double>();
    double tmp_plane_half_size = plane->get_size() / 2;
    Vector3D plane_norm = plane->get_cross_pr();

    // if(tmp_x < tmp_plane_half_size && tmp_y < tmp_plane_half_size && tmp_z < tmp_plane_half_size &&
    //     (std::abs(plane_norm.get_x() * tmp_x + plane_norm.get_y() * tmp_y + plane_norm.get_z() * tmp_z) < 1e-10)
    // ){
    //     return true;
    // }
    // return false;

    if(plane->is_point_on_plane(tmp_x, tmp_y, tmp_z)){
        return true;
    }
    return false;
}

json PointAction::execute(const json &data)
{
    json response;

    if (data[1] == 0)
    {
        if (!plane)
        {
            throw std::invalid_argument("There isn't any active Plane to create on it Point");
        }
        if (!checkingPointAction(data, plane))
        {
            throw std::invalid_argument("Point isn't on Plane!");
        }

        point = plane->add_point(data[2][0], data[2][1], data[2][2]);
        response = {{"result", "Point created successfully"}};
        response.update(getPointState());
        return response;
    }

    if (data[1] == 1)
    {
        if (!point)
        {
            throw std::invalid_argument("Point is not available");
        }
        if (!checkingPointAction(data, plane)) {
            throw std::invalid_argument("Point isn't on Plane!");
        }
        point->update(data[3][0], data[3][1], data[3][2]);
        response = {{"result", "Point updated successfully"}};
        response.update(getPointState());
        return response;
    }

    throw std::invalid_argument("Unknown Point operation");
}
