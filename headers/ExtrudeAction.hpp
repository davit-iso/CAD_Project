#pragma once

#include "Action.hpp"
#include "Manager.hpp"

#include <vector>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class ExtrudeAction : public Action {
public:
    ExtrudeAction(Manager& manager);
    json execute(const json& data) override;
private:
    Manager& manager;
};