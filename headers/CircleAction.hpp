#pragma once

#include "Action.hpp"
#include "Circle.hpp"
#include "CircleJson.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

class CircleAction : public Action {
public:
    explicit CircleAction(Circle* circle);
    explicit CircleAction(Plane* plane);

    json execute(const json& data) override;
private:
    Circle* circle = nullptr;
    Plane* plane = nullptr;

    json getCircleState() const;
    bool checkingCircleAction(const json& request);
};