#pragma once

#include "Action.hpp"
#include "Point.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include "PointJson.hpp"
#include <cmath>

using json = nlohmann::json;

class Plane;

class PointAction : public Action{
private:
    Point* point = nullptr;
    Plane* plane = nullptr;

    json getPointState() const;
    bool checkingPointAction(const json& request, Plane* plane = nullptr);

public:
    explicit PointAction(Point* point);
    explicit PointAction(Plane* plane, Point* point = nullptr);
    json execute(const json& data) override;
};