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
    Line& line;

    json getLineState() const;

public:
    explicit LineAction(Line& line);

    json execute(const json& data) override;
};