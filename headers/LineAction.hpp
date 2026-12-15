#pragma once

#include "Action.hpp"
#include "Line.hpp"
#include "Point.hpp"
#include "Vector3D.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

class LineAction : public Action{
private:
    Line* line = nullptr;
    Plane* plane = nullptr;
    json getLineState() const;
    bool checkingLineAction(const json& request);

public:
    explicit LineAction(Line* line);
    explicit LineAction(Plane* plane);
    json execute(const json& data) override;
};