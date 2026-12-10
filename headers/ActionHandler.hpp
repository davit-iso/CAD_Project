#pragma once

#include "Action.hpp"

#include <memory>
#include <string>
#include <stdexcept>

class ActionHandler {
public:
    json executeAction(const std::string& name, const json& data, std::unique_ptr<Action> action);
};
