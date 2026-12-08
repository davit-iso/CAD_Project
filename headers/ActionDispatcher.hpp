
#pragma once

#include "ActionHandler.hpp"

class ActionDispatcher {
private:
    ActionHandler& handler;

public:
    explicit ActionDispatcher(ActionHandler& handler);

    json dispatch(const json& request);
};
