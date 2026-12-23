#include <gtest/gtest.h>

#include "ActionDispatcher.hpp"

TEST(PlaneAction, CreatesPlaneFromRequestData) {
    Manager& manager = Manager::getInstance();
    ActionDispatcher dispatcher(manager);
    const json request = {
        0,
        0,
        {1, 1, 0},
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        100
    };

    const json response = dispatcher.dispatch(request);

    ASSERT_TRUE(response["success"].get<bool>());
    EXPECT_EQ(response["result"]["result"], "Plane created successfully");

    const Plane* plane = manager.get_active_plane();
    ASSERT_NE(plane, nullptr);
    EXPECT_DOUBLE_EQ(plane->get_size(), 100);
    EXPECT_DOUBLE_EQ(plane->get_center().get_vector().get_x(), 1);
    EXPECT_DOUBLE_EQ(plane->get_center().get_vector().get_y(), 1);
    EXPECT_DOUBLE_EQ(plane->get_center().get_vector().get_z(), 0);
    EXPECT_DOUBLE_EQ(plane->get_dir1().get_x(), 1);
    EXPECT_DOUBLE_EQ(plane->get_dir1().get_y(), 0);
    EXPECT_DOUBLE_EQ(plane->get_dir1().get_z(), 0);
    EXPECT_DOUBLE_EQ(plane->get_dir2().get_x(), 0);
    EXPECT_DOUBLE_EQ(plane->get_dir2().get_y(), 1);
    EXPECT_DOUBLE_EQ(plane->get_dir2().get_z(), 0);
    EXPECT_DOUBLE_EQ(plane->get_cross_pr().get_x(), 0);
    EXPECT_DOUBLE_EQ(plane->get_cross_pr().get_y(), 0);
    EXPECT_DOUBLE_EQ(plane->get_cross_pr().get_z(), 1);
    EXPECT_EQ(response["result"]["Plane type"], "Front");
}

TEST(PlaneAction, ReturnsNoErrorForValidRequest) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);
    const json request = {
        0,
        0,
        {1, 1, 0},
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        100
    };

    const json response = dispatcher.dispatch(request);

    ASSERT_TRUE(response["success"].get<bool>());
    EXPECT_FALSE(response.contains("error"));
}

TEST(PlaneAction, UsesOriginAndBasisForBoundsNotLegacyCenter) {
    const Plane plane(Point(0, 0, -1), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));

    EXPECT_TRUE(plane.is_point_on_plane(25, -25, 0));
    EXPECT_FALSE(plane.is_point_on_plane(0, 200, 0));
    EXPECT_FALSE(plane.is_point_on_plane(0, 0, -1));
}

TEST(PlaneAction, AppliesSquareBoundsToRotatedPlaneAxes) {
    const Plane plane(Point(0, 5, -7), 100, Vector3D(0, 1, 0), Vector3D(0, 0, 1), Vector3D(-1, 0, 0));

    EXPECT_TRUE(plane.is_point_on_plane(0, 20, 20));
    EXPECT_FALSE(plane.is_point_on_plane(0, 60, 0));
    EXPECT_FALSE(plane.is_point_on_plane(1, 20, 20));
}

TEST(ActionDispatcher, ReportsUnknownActionCode) {
    Manager& manager = Manager::getInstance();
    ActionDispatcher dispatcher(manager);

    const json response = dispatcher.dispatch({11, 23});

    ASSERT_FALSE(response["success"].get<bool>());
    EXPECT_EQ(response["error"], "Unknown action: 11");
}
