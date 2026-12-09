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
    explicit CircleAction(Circle& circle);

    json execute(const json& data) override;
private:
    Circle& circle;

    json getCircleState() const;
};