#include "DeleteAction.hpp"

#include <stdexcept>
#include <vector>

DeleteAction::DeleteAction(Plane* plane) : plane(plane) {}

json DeleteAction::execute(const json& data) {
	if (!plane) {
		throw std::invalid_argument("There isn't any active Plane for this Delete action");
	}
	if (!data.is_array() || data.size() != 2 || data[0] != 4 || !data[1].is_array() ||
		data[1].empty()) {
		throw std::invalid_argument("Delete request must have the format [4, [id, ...]]");
	}

	std::vector<long long> ids;
	ids.reserve(data[1].size());
	for (const auto& value : data[1]) {
		if (!value.is_number_integer()) {
			throw std::invalid_argument("Delete IDs must be integers");
		}
		ids.push_back(value.get<long long>());
	}

	json deleted = json::array();
	json skipped = json::array();
	for (const long long id : ids) {
		if (plane->remove_object_by_id(id)) {
			deleted.push_back(id);
		} else {
			skipped.push_back(id);
		}
	}

	return {
		{"result", "Delete action completed"},
		{"deleted", deleted},
		{"skipped", skipped}
	};
}
