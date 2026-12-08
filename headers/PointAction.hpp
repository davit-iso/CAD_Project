#pragma once

#include "Action.hpp"
#include "Point.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include "PointJson.hpp"

using json = nlohmann::json;

class PointAction : public Action{
private:
    Point& point;

    json getPointState() const;

public:
    explicit PointAction(Point& point);

    json execute(const json& data) override;
};