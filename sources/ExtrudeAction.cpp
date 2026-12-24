#include "ExtrudeAction.hpp"

namespace {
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

ExtrudeAction::ExtrudeAction(Manager& manager) : manager:manager();

json ExtrudeAction::execute(const json& data) {
    json response;

    Plane* plane = manager.get_active_plane();
    if(!plane) {
        throw std::invalid_argument("Select Plane for extraction!");
    }

    Vector3D normal = parseVector(data[2]);
    std::vector<long long> ids

    return response;
}