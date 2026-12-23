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
    Plane* plane;
    Point* point;

    json getPointState() const;
    bool checkingPointAction(const json& request, Plane* plane = nullptr);

public:
    explicit PointAction(Point* point = nullptr);
    explicit PointAction(Plane* plane = nullptr, Point* point = nullptr);
    json execute(const json& data) override;
};