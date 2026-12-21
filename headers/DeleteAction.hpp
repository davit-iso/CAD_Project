#pragma once

#include "Action.hpp"
#include "Plane.hpp"
#include "Manager.hpp"

#include <nlohmann/json.hpp>

using json = nlohmann::json;

class DeleteAction : public Action {
public:
	DeleteAction(Plane* plane, Manager* manager = nullptr);
	json execute(const json& data) override;

private:
	Plane* plane = nullptr;
	Manager* manager = nullptr;
};
