#pragma once

#include "PointJson.hpp"
#include "Circle.hpp"

inline void to_json(json& j, const Circle& c){
    j ={
        
        {"center", c.get_center()},
        {"radius", c.get_rad()},
        {"id", c.get_id()}
    };
}

inline void from_json(const json& j, Circle& c){
    c = Circle(j.at("center").get<Point>(), j.at("radius").get<double>());
}
