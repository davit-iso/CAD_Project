#include "ActionHandler.hpp"

json ActionHandler::executeAction(const std::string& name, const json& data, std::unique_ptr<Action> action) {
    if (!action) {
        throw std::invalid_argument("Action is null");
    }
    return action->execute(data);
}
