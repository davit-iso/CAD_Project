#include <gtest/gtest.h>

#include "LineAction.hpp"
#include "Plane.hpp"

TEST(LineAction, CreatesAndUpdatesLineOnPlane) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    const json create_request = {2, 0, {0, 0, 0}, {10, 5, 0}};
    const json create_response = action.execute(create_request);

    EXPECT_EQ(create_response["result"], "Line created successfully");
    const long long line_id = create_response["ID"].get<long long>();
    EXPECT_DOUBLE_EQ(create_response["length"].get<double>(), std::sqrt(125.0));
    EXPECT_NEAR(create_response["unit"]["x"].get<double>(), 10 / std::sqrt(125.0), 1e-10);
    EXPECT_NEAR(create_response["unit"]["y"].get<double>(), 5 / std::sqrt(125.0), 1e-10);
    EXPECT_DOUBLE_EQ(create_response["unit"]["z"].get<double>(), 0);

    const json update_request = {2, 1, line_id, {2, 3, 0}, {7, 3, 0}};
    const json update_response = action.execute(update_request);

    EXPECT_EQ(update_response["result"], "Line updated successfully");
    EXPECT_EQ(update_response["ID"].get<long long>(), line_id);
    EXPECT_EQ(update_response["p1"]["x"].get<double>(), 2);
    EXPECT_EQ(update_response["p2"]["x"].get<double>(), 7);
    EXPECT_DOUBLE_EQ(update_response["length"].get<double>(), 5);
    EXPECT_DOUBLE_EQ(update_response["unit"]["x"].get<double>(), 1);
    EXPECT_DOUBLE_EQ(update_response["unit"]["y"].get<double>(), 0);
}

TEST(LineAction, RejectsEndpointsOutsidePlane) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    LineAction action(&plane);

    EXPECT_THROW(action.execute(json({2, 0, {0, 0, 0}, {1, 1, 1}})), std::invalid_argument);
}
