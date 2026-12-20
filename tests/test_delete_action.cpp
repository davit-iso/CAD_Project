#include <gtest/gtest.h>

#include "DeleteAction.hpp"
#include "Plane.hpp"

TEST(DeleteAction, RemovesPointLineAndCircleFromActivePlane) {
    Plane plane(Point(0, 0, 0), 100,
                Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    Point* point = plane.add_point(1, 2, 0);
    Line* line = plane.add_line(Point(0, 0, 0), Point(0, 1, 0));
    Circle* circle = plane.add_circle(0, 0, 0, 2);
    const long long point_id = point->get_id();
    const long long line_id = line->get_id();
    const long long circle_id = circle->get_id();
    DeleteAction action(&plane);

    const json response = action.execute({4, {point_id, line_id, circle_id, 9999999999LL}});

    EXPECT_EQ(response["deleted"], json({point_id, line_id, circle_id}));
    EXPECT_EQ(response["skipped"], json({9999999999LL}));
    EXPECT_EQ(plane.get_point_by_id(point_id), nullptr);
    EXPECT_EQ(plane.get_line_by_id(line_id), nullptr);
    EXPECT_EQ(plane.get_circle_by_id(circle_id), nullptr);
}

TEST(DeleteAction, RejectsMalformedDeleteRequests) {
    Plane plane(Point(0, 0, 0), 100,
                Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    DeleteAction action(&plane);

    EXPECT_THROW(action.execute({4, {}}), std::invalid_argument);
    EXPECT_THROW(action.execute({4, {"not an ID"}}), std::invalid_argument);
    EXPECT_THROW(action.execute({4, 123}), std::invalid_argument);
}
