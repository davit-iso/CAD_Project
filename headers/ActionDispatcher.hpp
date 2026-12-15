#pragma once

#include "Action.hpp"
#include "PointAction.hpp"
#include "LineAction.hpp"
#include "CircleAction.hpp"
#include "PlaneAction.hpp"
#include "Manager.hpp"
#include <exception>
#include <nlohmann/json.hpp>

class ActionDispatcher{
private:
    Manager& manager;
    bool checkingPlaneAction(const json& request);
    bool checkingLineAction(const json& request);
    bool checkingCircleAction(const json& request);
    bool checkingPointAction(const json& request);
    bool checkingDeleteAction(const json& request);

public:
    explicit ActionDispatcher(Manager& manager);

    json dispatch(const json& request);
};
