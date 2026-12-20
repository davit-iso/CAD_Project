#include <gtest/gtest.h>

#include "CircleAction.hpp"
#include "Plane.hpp"

TEST(CircleAction, CreatesAndUpdatesCircleOnActivePlane) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    const json create_response = action.execute({3, 0, {1, 2, 0}, 4.5, {0, 0, 1}});
    EXPECT_EQ(create_response["result"], "Circle created successfully");
    EXPECT_EQ(create_response["center"]["x"], 1);
    EXPECT_EQ(create_response["center"]["y"], 2);
    EXPECT_EQ(create_response["radius"], 4.5);
    const Vector3D created_circle_normal =
        plane.get_circle_by_id(create_response["ID"].get<long long>())->get_normal();
    EXPECT_DOUBLE_EQ(created_circle_normal.get_x(), plane.get_cross_pr().get_x());
    EXPECT_DOUBLE_EQ(created_circle_normal.get_y(), plane.get_cross_pr().get_y());
    EXPECT_DOUBLE_EQ(created_circle_normal.get_z(), plane.get_cross_pr().get_z());

    const long long circle_id = create_response["ID"].get<long long>();
    const json update_response = action.execute({3, 1, circle_id, {3, 4, 0}, 2.5, {0, 0, -1}});
    EXPECT_EQ(update_response["result"], "Circle updated successfully");
    EXPECT_EQ(update_response["center"]["x"], 3);
    EXPECT_EQ(update_response["center"]["y"], 4);
    EXPECT_EQ(update_response["radius"], 2.5);
    EXPECT_EQ(update_response["normal"]["z"], -1);
}

TEST(CircleAction, RejectsInvalidCenterAndRadius) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    EXPECT_THROW(action.execute({3, 0, {1, 2, 3}, 4, {0, 0, 1}}), std::invalid_argument);
    EXPECT_THROW(action.execute({3, 0, {1, 2, 0}, 0, {0, 0, 1}}), std::invalid_argument);
    EXPECT_THROW(action.execute({3, 0, {1, 2, 0}, 4, {1, 0, 0}}), std::invalid_argument);
    EXPECT_THROW(action.execute({3, 0, {1, 2, 0}, 4}), std::invalid_argument);
    EXPECT_THROW(action.execute({3, 1, 4000000001LL, {1, 2, 0}, 4}), std::invalid_argument);
}
