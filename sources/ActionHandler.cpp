
#include "ActionHandler.hpp"

void ActionHandler::registerAction(const std::string& name, std::unique_ptr<Action> action){
    if (!action) {
        throw std::invalid_argument("Action is null");
    }

    auto [it, inserted] = actions.emplace(name, std::move(action));

    if (!inserted) {
        throw std::runtime_error("Action already registered: " + name);
    }
}

json ActionHandler::executeAction(
    const std::string& name,
    const json& data
) {
    auto it = actions.find(name);

    if (it == actions.end()) {
        throw std::runtime_error("Unknown action: " + name);
    }

    return it->second->execute(data);
}
