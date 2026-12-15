#include "LineJson.hpp"
#include "LineAction.hpp"
#include "PointJson.hpp"


LineAction::LineAction(Line* line) : line(line) {}

LineAction::LineAction(Plane* plane) : plane(plane) {}

json LineAction::getLineState() const {
    return {
        {"p1", line->get_p1()},
        {"p2", line->get_p2()},
        {"length", line->get_lenght()},
        {"unit", line->get_unit_l()}
    };
}

bool LineAction::checkingLineAction(const json& request) {

    return false;
}

json LineAction::execute(const json& data){

    if (!data.contains("operation") || !data["operation"].is_string()) {
        throw std::invalid_argument(
            "Missing operation"
        );
    }

    std::string operation = data["operation"];

    if (operation == "get_length") {
        return {
            {"length", line->get_lenght()}
        };
    }

    // if (operation == "get_length_2p") {

    //     Point p1 = data.at("p1").get<Point>();
    //     Point p2 = data.at("p2").get<Point>();

    //     return {
    //         {"length", line.get_lenght_2p(p1, p2)}
    //     };
    // }

    if (operation == "get_id") {
        return getLineState();
    }

    // if (operation == "is_parallel") {

    //     Line other = data.at("line").get<Line>();

    //     return {
    //         {"result", line.is_paralel(other)}
    //     };
    // }

    // if (operation == "is_point_on_line") {

    //     Point p = data.at("point").get<Point>();

    //     return {
    //         {"result", line.is_point_on_line(p)}
    //     };
    // }

    // if (operation == "is_uxxahayac") {

    //     Line other = data.at("line").get<Line>();

    //     return {
    //         {"result", line.is_uxxahayac(other)}
    //     };
    // }

    // if (operation == "cut_line_coefficients") {

    //     double d1 = data.at("d1").get<double>();
    //     double d2 = data.at("d2").get<double>();
    //     double d3 = data.at("d3").get<double>();
    //     bool flag = data.at("flag").get<bool>();

    //     line.cut_line(d1, d2, d3, flag);

    //     return getLineState();
    // }

    // if (operation == "extend_coefficients") {

    //     double d1 = data.at("d1").get<double>();
    //     double d2 = data.at("d2").get<double>();
    //     double d3 = data.at("d3").get<double>();
    //     bool flag = data.at("flag").get<bool>();

    //     line.extend(d1, d2, d3, flag);

    //     return getLineState();
    // }

    // if (operation == "cut_line_point") {

    //     Point p = data.at("point").get<Point>();
    //     bool flag = data.at("flag").get<bool>();

    //     line.cut_line(p, flag);

    //     return getLineState();
    // }

    // if (operation == "extend_point") {

    //     Point p = data.at("point").get<Point>();
    //     bool flag = data.at("flag").get<bool>();

    //     line.extend(p, flag);

    //     return getLineState();
    // }

    // if (operation == "get_p1") {
    //     return {
    //         {"p1", line.get_p1()}
    //     };
    // }

    // if (operation == "get_p2") {
    //     return {
    //         {"p2", line.get_p2()}
    //     };
    // }

    // if (operation == "get_unit_l") {
    //     return {
    //         {"unit", line.get_unit_l()}
    //     };
    // }

    throw std::invalid_argument(
        "Unknown Line operation: " + operation
    );
}
