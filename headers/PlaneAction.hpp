#pragma once

#include "Action.hpp"
#include "Plane.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

class PlaneAction : public Action {
public:
    explicit PlaneAction(Plane& plane);

    json execute(const json& data) override;
private:
    Plane& plane;

    json getPlaneState() const;
};