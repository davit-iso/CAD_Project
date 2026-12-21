#include <gtest/gtest.h>

#include "Circle.hpp"

TEST(CircleTestGetRadius, t1) {
    Circle circle(12, 23, 34, 5, Vector3D(1, 1, 2));
    EXPECT_DOUBLE_EQ(5, circle.get_rad());
}

TEST(CircleTestGetCenter, t1) {
    Circle circle(12, 23, 34, 5, Vector3D(1, 1, 2));
    EXPECT_TRUE(Vector3D(12, 23, 34) == circle.get_center().get_vector());
}

// TEST(CircleTestGetID, t1) {
//     Circle circle(12, 23, 34, 5, Vector3D(1, 1, 2));
//     EXPECT_EQ(4000000003, circle.get_id());
// }

TEST(CircleTestUpdateCenter, t1) {
    Circle circle(12, 23, 34, 5, Vector3D(1, 1, 2));
    Point point(11, 11, 11);
    circle.update(point, 2, Vector3D(1, 2, 3));
    EXPECT_TRUE(circle.get_center() == point.get_vector());
}