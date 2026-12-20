#include "LineJson.hpp"
#include "LineAction.hpp"
#include "Plane.hpp"
#include "PointJson.hpp"

namespace {
Point parsePoint(const json& data)
{
    if (!data.is_array() || data.size() != 3 ||
        !data[0].is_number() || !data[1].is_number() || !data[2].is_number()) {
        throw std::invalid_argument("Line endpoints must be arrays of three numbers");
    }

    return Point(data[0].get<double>(), data[1].get<double>(), data[2].get<double>());
}
}

LineAction::LineAction(Line *line) : line(line) {}

LineAction::LineAction(Plane *plane) : plane(plane) {}

json LineAction::getLineState() const
{
    return {
        {"ID", line->get_id()},
        {"p1", line->get_p1()},
        {"p2", line->get_p2()},
        {"length", line->get_lenght()},
        {"unit", line->get_unit_l()}};
}

bool LineAction::checkingLineAction(const json &request)
{
    if (!plane) {
        throw std::invalid_argument("There isn't any active Plane to create or update a Line");
    }

    if (!request.is_array() || request.size() < 4) {
        throw std::invalid_argument("Invalid Line action request");
    }

    const int op = request[1].get<int>();
    const int start_point_index = op == 0 ? 2 : 3;
    const Point start_point = parsePoint(request[start_point_index]);
    const Point end_point = parsePoint(request[start_point_index + 1]);

    if (!plane->is_point_on_plane(start_point.get_vector().get_x(),
                                  start_point.get_vector().get_y(),
                                  start_point.get_vector().get_z()) ||
        !plane->is_point_on_plane(end_point.get_vector().get_x(),
                                  end_point.get_vector().get_y(),
                                  end_point.get_vector().get_z())) {
        return false;
    }

    const double dx = end_point.get_vector().get_x() - start_point.get_vector().get_x();
    const double dy = end_point.get_vector().get_y() - start_point.get_vector().get_y();
    const double dz = end_point.get_vector().get_z() - start_point.get_vector().get_z();
    if (std::sqrt(dx * dx + dy * dy + dz * dz) <= 1e-10) {
        throw std::invalid_argument("Line endpoints must be different");
    }

    return true;
}

json LineAction::execute(const json &data)
{
    if (!data.is_array() || data.size() < 4 || !data[1].is_number_integer()) {
        throw std::invalid_argument("Invalid Line action request");
    }
    if (!plane) {
        throw std::invalid_argument("There isn't any active Plane for this Line action");
    }

    const int op = data[1].get<int>();
    if (op == 0) {
        if (data.size() != 4) {
            throw std::invalid_argument("Line creation request must be 4 elements");
        }
        if (!checkingLineAction(data)) {
            throw std::invalid_argument("Line endpoints must be on the active Plane");
        }

        const Point start_point = parsePoint(data[2]);
        const Point end_point = parsePoint(data[3]);
        line = plane->add_line(start_point, end_point);
        line->set_parent(plane);

        json response = {{"result", "Line created successfully"}};
        response.update(getLineState());
        return response;
    }

    if (op == 1) {
        if (data.size() != 5 || !data[2].is_number_integer()) {
            throw std::invalid_argument("Line update request must be an integer ID and has two points");
        }

        const long long line_id = data[2].get<long long>();
        line = plane ? plane->get_line_by_id(line_id) : nullptr;
        if (!line) {
            throw std::invalid_argument("There is no Line with ID - " + std::to_string(line_id) +" on the ACTIVE PLANE!");
        }
        if (!checkingLineAction(data)) {
            throw std::invalid_argument("Line endpoints must be on the active Plane");
        }

        const Point start_point = parsePoint(data[3]);
        const Point end_point = parsePoint(data[4]);
        line->update(start_point.get_vector().get_x(), start_point.get_vector().get_y(),
                     start_point.get_vector().get_z(), end_point.get_vector().get_x(),
                     end_point.get_vector().get_y(), end_point.get_vector().get_z());

        json response = {{"result", "Line updated successfully"}};
        response.update(getLineState());
        return response;
    }

    throw std::invalid_argument("Unknown Line operation");
}
