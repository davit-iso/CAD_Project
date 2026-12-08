
#pragma once

#include "Action.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <stdexcept>

class ActionHandler {
private:
    std::unordered_map<std::string, std::unique_ptr<Action>> actions;

public:
    void registerAction(
        const std::string& name,
        std::unique_ptr<Action> action
    );

    json executeAction(
        const std::string& name,
        const json& data
    );
};
