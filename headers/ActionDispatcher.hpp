#pragma once

#include "Action.hpp"
#include "PointAction.hpp"
#include "LineAction.hpp"
#include "CircleAction.hpp"
#include "PlaneAction.hpp"
#include "DeleteAction.hpp"
#include "Manager.hpp"
#include <exception>
#include <nlohmann/json.hpp>

class ActionDispatcher{
private:
    Manager& manager;

public:
    explicit ActionDispatcher(Manager& manager);

    json dispatch(const json& request);
};
