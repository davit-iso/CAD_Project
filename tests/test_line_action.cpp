#include <gtest/gtest.h>

#include "LineAction.hpp"
#include "Plane.hpp"

namespace {
void ExpectInvalidArgument(LineAction& action, const json& request, const std::string& message) {
    try {
        action.execute(request);
        FAIL() << "Expected invalid_argument for request " << request.dump();
    } catch (const std::invalid_argument& error) {
        EXPECT_EQ(error.what(), message);
    }
}
}

TEST(LineAction, CreatesAndUpdatesLineOnPlane) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    const json create_request = {2, 0, {0, 0, 0}, {10, 5, 0}};
    const json create_response = action.execute(create_request);

    ASSERT_TRUE(create_response.contains("ID"));
    EXPECT_EQ(create_response["result"], "Line created successfully");
    const long long line_id = create_response["ID"].get<long long>();
    Line* created_line = plane.get_line_by_id(line_id);
    ASSERT_NE(created_line, nullptr);
    EXPECT_EQ(created_line->get_parent(), &plane);
    EXPECT_EQ(create_response["p1"]["x"].get<double>(), 0);
    EXPECT_EQ(create_response["p1"]["y"].get<double>(), 0);
    EXPECT_EQ(create_response["p1"]["z"].get<double>(), 0);
    EXPECT_EQ(create_response["p2"]["x"].get<double>(), 10);
    EXPECT_EQ(create_response["p2"]["y"].get<double>(), 5);
    EXPECT_EQ(create_response["p2"]["z"].get<double>(), 0);
    EXPECT_DOUBLE_EQ(create_response["length"].get<double>(), std::sqrt(125.0));
    EXPECT_NEAR(create_response["unit"]["x"].get<double>(), 10 / std::sqrt(125.0), 1e-10);
    EXPECT_NEAR(create_response["unit"]["y"].get<double>(), 5 / std::sqrt(125.0), 1e-10);
    EXPECT_DOUBLE_EQ(create_response["unit"]["z"].get<double>(), 0);

    ExpectInvalidArgument(action, {2, 1, line_id, {2, 3, 0}, {2, 3, 1}}, "Line endpoints must be on the active Plane");
    ExpectInvalidArgument(action, {2, 1, line_id, {2, 3, 0}, {2, 3, 0}}, "Line endpoints must be different");
    const json update_request = {2, 1, line_id, {2, 3, 0}, {7, 3, 0}};
    const json update_response = action.execute(update_request);

    EXPECT_EQ(update_response["result"], "Line updated successfully");
    EXPECT_EQ(update_response["ID"].get<long long>(), line_id);
    EXPECT_EQ(update_response["p1"]["x"].get<double>(), 2);
    EXPECT_EQ(update_response["p2"]["x"].get<double>(), 7);
    EXPECT_DOUBLE_EQ(update_response["length"].get<double>(), 5);
    EXPECT_DOUBLE_EQ(update_response["unit"]["x"].get<double>(), 1);
    EXPECT_DOUBLE_EQ(update_response["unit"]["y"].get<double>(), 0);
    EXPECT_DOUBLE_EQ(update_response["unit"]["z"].get<double>(), 0);
    EXPECT_EQ(plane.get_line_by_id(line_id), created_line);
}

TEST(LineAction, RejectsMalformedRequests) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    ExpectInvalidArgument(action, json::object(), "Invalid Line action request");
    ExpectInvalidArgument(action, json({2}), "Invalid Line action request");
    ExpectInvalidArgument(action, {2, 0.5, {0, 0, 0}, {1, 0, 0}}, "Invalid Line action request");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1, 0, 0}, 99}, "Line creation request must be 4 elements");
    ExpectInvalidArgument(action, {2, 1, 1, {0, 0, 0}}, "Line update request must be an integer ID and has two points");
    ExpectInvalidArgument(action, {2, 1, 1.5, {0, 0, 0}, {1, 0, 0}}, "Line update request must be an integer ID and has two points");
}

TEST(LineAction, RejectsInvalidEndpoints) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    ExpectInvalidArgument(action, {2, 0, {0, 0}, {1, 0, 0}}, "Line endpoints must be arrays of three numbers");
    ExpectInvalidArgument(action, {2, 0, {0, 0, "0"}, {1, 0, 0}}, "Line endpoints must be arrays of three numbers");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1, 0}}, "Line endpoints must be arrays of three numbers");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1, 0, "0"}}, "Line endpoints must be arrays of three numbers");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1, 1, 1}}, "Line endpoints must be on the active Plane");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {0, 0, 0}}, "Line endpoints must be different");
    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1e-11, 0, 0}}, "Line endpoints must be different");
}

TEST(LineAction, RejectsMissingLineAndUnknownOperation) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    ExpectInvalidArgument(action, {2, 1, 4000000001LL, {0, 0, 0}, {1, 0, 0}}, "There is no Line with ID - 4000000001 on the ACTIVE PLANE!");
    ExpectInvalidArgument(action, {2, 2, {0, 0, 0}, {1, 0, 0}}, "Unknown Line operation");
}

TEST(LineAction, RequiresActivePlane) {
    Line line(Vector3D(0, 0, 0), Vector3D(1, 0, 0));
    LineAction action(&line);

    ExpectInvalidArgument(action, {2, 0, {0, 0, 0}, {1, 0, 0}}, "There isn't any active Plane for this Line action");
}
