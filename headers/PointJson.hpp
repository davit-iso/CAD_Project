// #pragma once

// #include <nlohmann/json.hpp>
// #include "Point.hpp"

// using json = nlohmann::json;

// void to_json(json& j, const Point& p){
//     j = {
//         {"x", p.get_vector().get_x()},
//         {"y", p.get_vector().get_y()},
//         {"z", p.get_vector().get_z()}
//     };
// }

// void from_json(const json& j, Point& p){
//     p = Point(j.at("x").get<double>(), j.at("y").get<double>(), j.at("z").get<double>());
// }

// void from_json(const json& j, Vector3D& v){
//     v = Vector3D(
//         j.at("x").get<double>(),
//         j.at("y").get<double>(),
//         j.at("z").get<double>()
//     );
// }



#pragma once

#include <nlohmann/json.hpp>
#include "Point.hpp"
#include "Vector3D.hpp"

using json = nlohmann::json;

inline void to_json(json& j, const Vector3D& v) {
    j = {
        {"x", v.get_x()},
        {"y", v.get_y()},
        {"z", v.get_z()}
    };
}

inline void to_json(json& j, const Point& p) {
    const Vector3D v = p.get_vector();

    j = {
        {"x", v.get_x()},
        {"y", v.get_y()},
        {"z", v.get_z()}
    };
}

inline void from_json(const json& j, Point& p) {
    p = Point(
        j.at("x").get<double>(),
        j.at("y").get<double>(),
        j.at("z").get<double>()
    );
}

inline void from_json(const json& j, Vector3D& v) {
    v = Vector3D(
        j.at("x").get<double>(),
        j.at("y").get<double>(),
        j.at("z").get<double>()
    );
}
