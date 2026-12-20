#pragma once

#include "Action.hpp"
#include "Plane.hpp"

#include <nlohmann/json.hpp>

using json = nlohmann::json;

class DeleteAction : public Action {
public:
	explicit DeleteAction(Plane* plane);
	json execute(const json& data) override;

private:
	Plane* plane = nullptr;
};
