#include <gtest/gtest.h>

#include "CircleAction.hpp"
#include "Plane.hpp"

TEST(PlaneGeometry, UsesOriginAndBasisForBoundsNotLegacyCenter) {
    const Plane plane(Point(0, 0, -1), 100,
                      Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));

    EXPECT_TRUE(plane.is_point_on_plane(25, -25, 0));
    EXPECT_FALSE(plane.is_point_on_plane(0, 200, 0));
    EXPECT_FALSE(plane.is_point_on_plane(0, 0, -1));
}

TEST(PlaneGeometry, AppliesSquareBoundsToRotatedPlaneAxes) {
    const Plane plane(Point(0, 5, -7), 100,
                      Vector3D(0, 1, 0), Vector3D(0, 0, 1), Vector3D(-1, 0, 0));

    EXPECT_TRUE(plane.is_point_on_plane(0, 20, 20));
    EXPECT_FALSE(plane.is_point_on_plane(0, 60, 0));
    EXPECT_FALSE(plane.is_point_on_plane(1, 20, 20));
}

TEST(CircleAction, RejectsCircleExtendingBeyondPlaneSquare) {
    Plane plane(Point(0, 0, -1), 100,
                Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    EXPECT_THROW(action.execute({3, 0, {45, 0, 0}, 10, {0, 0, 1}}), std::invalid_argument);
    EXPECT_NO_THROW(action.execute({3, 0, {20, 0, 0}, 10, {0, 0, 1}}));
}