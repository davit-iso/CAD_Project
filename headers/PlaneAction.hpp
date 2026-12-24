#pragma once

#include "Action.hpp"
#include "Plane.hpp"
//#include "PointJson.hpp"

#include <nlohmann/json.hpp>
#include "Manager.hpp"
#include <stdexcept>
#include <string>

using json = nlohmann::json;

class PlaneAction : public Action {
public:
    explicit PlaneAction(Manager* manager, Plane* plane);
    PlaneAction(Manager* manager);
    PlaneAction(Plane& plane);

    json execute(const json& data) override;
private:
    Plane* plane;
    Manager* manager;
    json getPlaneState() const;
    void checkingPlaneAction(const json& request);
};