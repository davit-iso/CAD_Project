#include <gtest/gtest.h>

#include "Point.hpp"
#include "Plane.hpp"

TEST(Point, ConstructsFromCoordinatesAndVector) {
    const Point coordinate_point(1, 2, 3);
    const Point vector_point(Vector3D(4, 5, 6));

    EXPECT_DOUBLE_EQ(coordinate_point.get_vector().get_x(), 1);
    EXPECT_DOUBLE_EQ(coordinate_point.get_vector().get_y(), 2);
    EXPECT_DOUBLE_EQ(coordinate_point.get_vector().get_z(), 3);
    EXPECT_DOUBLE_EQ(vector_point.get_vector().get_x(), 4);
    EXPECT_DOUBLE_EQ(vector_point.get_vector().get_y(), 5);
    EXPECT_DOUBLE_EQ(vector_point.get_vector().get_z(), 6);
}

TEST(Point, ComputesLengthUnitAndUnitStatus) {
    Point point(3, 4, 0);

    EXPECT_DOUBLE_EQ(point.get_lenght(), 5);
    EXPECT_FALSE(point.is_unit());

    const Vector3D unit = point.get_unit();
    EXPECT_DOUBLE_EQ(unit.get_x(), 0.6);
    EXPECT_DOUBLE_EQ(unit.get_y(), 0.8);
    EXPECT_DOUBLE_EQ(unit.get_z(), 0);

    point.update(1, 0, 0);
    EXPECT_TRUE(point.is_unit());
}

TEST(Point, RejectsUnitForZeroVector) {
    Point point(0, 0, 0);

    EXPECT_THROW(point.get_unit(), std::invalid_argument);
}

TEST(Point, UpdatesFromCoordinatesAndVector) {
    Point point(1, 2, 3);

    point.update(4, 5, 6);
    EXPECT_DOUBLE_EQ(point.get_vector().get_x(), 4);
    EXPECT_DOUBLE_EQ(point.get_vector().get_y(), 5);
    EXPECT_DOUBLE_EQ(point.get_vector().get_z(), 6);

    point.update(Vector3D(7, 8, 9));
    EXPECT_DOUBLE_EQ(point.get_vector().get_x(), 7);
    EXPECT_DOUBLE_EQ(point.get_vector().get_y(), 8);
    EXPECT_DOUBLE_EQ(point.get_vector().get_z(), 9);
}

TEST(Point, ComparesPointsByVector) {
    Point first(1, 2, 3);
    Point equal(1, 2, 3);
    Point different(1, 2, 4);

    EXPECT_TRUE(first == equal);
    EXPECT_FALSE(first == different);
}

TEST(Point, AssignsUniqueIDsAndParentPlane) {
    Point first(1, 2, 3);
    Point second(4, 5, 6);
    Plane plane;

    EXPECT_NE(first.get_id(), second.get_id());
    first.set_parent(&plane);
    EXPECT_EQ(first.get_parent(), &plane);
}