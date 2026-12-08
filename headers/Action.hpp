#pragma once

#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Action {
public:
    virtual ~Action() = default;

    virtual json execute(const json& data) = 0;
};