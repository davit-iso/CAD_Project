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
    bool checkingDeleteAction(const json& request);

public:
    explicit ActionDispatcher(Manager& manager);

    json dispatch(const json& request);
};
