#include "CircleAction.hpp"

CircleAction::CircleAction(Circle* circle) : circle(circle) {}

CircleAction::CircleAction(Plane* plane) : plane(plane) {}

json CircleAction::getCircleState() const {
    return {
        {"center", circle->get_center()},
        {"radius", circle->get_rad()}
    };
}

bool CircleAction::checkingCircleAction(const json& request) {

    return false;
}

json CircleAction::execute(const json& data){
    if(!data.contains("operation") || !data["operation"].is_string()){
        throw std::invalid_argument("Missing operation");
    }

    std::string operation = data["operation"];

    if(operation == "get_circle_state"){
        return getCircleState();
    }

    if(operation == "is_point_on_circle") {
        Point p = data.at("point").get<Point>();
        Circle c = data.at("circle").get<Circle>();
        return {{"result", c.is_point_on_circle(p)}};
    }
    return getCircleState();
}