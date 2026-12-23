#include <gtest/gtest.h>

#include "Plane.hpp"
#include "Line.hpp"
#include "Point.hpp"
#include "Vector3D.hpp"

TEST(LineTestGetPoint, t1) {
    Point p(0, 0, 0);
    Point p2(1, 1, 0);
    Line l(p, p2);
    EXPECT_TRUE(l.get_p1().get_vector() == Vector3D(0, 0, 0));
    EXPECT_TRUE(l.get_p2().get_vector() == Vector3D(1, 1, 0));
}

TEST(LineGetUnit, t1) {
    Point p(1, 2, 3);
    Point p2(4, 6, 15);
    Line l(p, p2);
    Vector3D unit = l.get_unit_l();
    EXPECT_NEAR(unit.get_x(), 3.0 / 13.0, 1e-10);
    EXPECT_NEAR(unit.get_y(), 4.0 / 13.0, 1e-10);
    EXPECT_NEAR(unit.get_z(), 12.0 / 13.0, 1e-10);
}

TEST(LineTestSetParent, t1) {
    Plane parent = Plane();
    Point p(1, 2, 3);
    Point p2(4, 6, 15);
    Line l(p, p2);
    l.set_parent(&parent);
    EXPECT_FALSE(l.get_parent() != &parent);
}

TEST(LineTestUpdate, t1) {
    Point p(1, 2, 3);
    Point p2(4, 6, 15);
    Line l(p, p2);
    l.update(4, 4, 4, 5, 5, 5);
    EXPECT_TRUE(l.get_p1().get_vector().get_x() == 4);
    EXPECT_TRUE(l.get_p1().get_vector().get_y() == 4);
    EXPECT_TRUE(l.get_p1().get_vector().get_z() == 4);
    EXPECT_TRUE(l.get_p2().get_vector().get_x() == 5);
    EXPECT_TRUE(l.get_p2().get_vector().get_y() == 5);
    EXPECT_TRUE(l.get_p2().get_vector().get_z() == 5);
}

