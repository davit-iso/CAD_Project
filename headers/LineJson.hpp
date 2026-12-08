#pragma once

#include <nlohmann/json.hpp>
#include "Line.hpp"
#include "PointJson.hpp"

using json = nlohmann::json;

inline void to_json(json& j, const Line& line) {
    j = {
        {"start_point", line.get_p1()},
        {"end_point", line.get_p2()}
    };
}

inline Line from_json(
    const json& j,
    nlohmann::detail::identity_tag<Line>
) {
    return Line(
        j.at("start_point").get<Point>(),
        j.at("end_point").get<Point>()
    );
}
