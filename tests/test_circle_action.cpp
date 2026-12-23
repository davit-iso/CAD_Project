#include <gtest/gtest.h>

#include "CircleAction.hpp"
#include "Plane.hpp"

namespace {
void ExpectInvalidArgument(CircleAction& action, const json& request, const std::string& message) {
    try {
        action.execute(request);
        FAIL() << "Expected invalid_argument for request " << request.dump();
    } catch (const std::invalid_argument& error) {
        EXPECT_EQ(error.what(), message);
    }
}
}

TEST(CircleAction, CreatesAndUpdatesCircleOnActivePlane) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    const json create_response = action.execute({3, 0, {1, 2, 0}, 4.5, {0, 0, 1}});
    ASSERT_TRUE(create_response.contains("ID"));
    EXPECT_EQ(create_response["result"], "Circle created successfully");
    EXPECT_EQ(create_response["center"]["x"], 1);
    EXPECT_EQ(create_response["center"]["y"], 2);
    EXPECT_EQ(create_response["center"]["z"], 0);
    EXPECT_EQ(create_response["radius"], 4.5);
    Circle* created_circle = plane.get_circle_by_id(create_response["ID"].get<long long>());
    ASSERT_NE(created_circle, nullptr);
    EXPECT_EQ(created_circle->get_parent(), &plane);
    const Vector3D created_circle_normal = created_circle->get_normal();
    EXPECT_DOUBLE_EQ(created_circle_normal.get_x(), plane.get_cross_pr().get_x());
    EXPECT_DOUBLE_EQ(created_circle_normal.get_y(), plane.get_cross_pr().get_y());
    EXPECT_DOUBLE_EQ(created_circle_normal.get_z(), plane.get_cross_pr().get_z());

    const long long circle_id = create_response["ID"].get<long long>();
    ExpectInvalidArgument(action, {3, 1, circle_id, {1, 2, 3}, 2.5, {0, 0, 1}}, "Circle center must be on the active Plane");
    ExpectInvalidArgument(action, {3, 1, circle_id, {3, 4, 0}, 0, {0, 0, 1}}, "Circle radius must be a positive number( > 1e-10 )");
    ExpectInvalidArgument(action, {3, 1, circle_id, {3, 4, 0}, 2.5, {1, 0, 0}}, "Circle center must be on the active Plane");
    const json update_response = action.execute({3, 1, circle_id, {3, 4, 0}, 2.5, {0, 0, -1}});
    EXPECT_EQ(update_response["result"], "Circle updated successfully");
    EXPECT_EQ(update_response["center"]["x"], 3);
    EXPECT_EQ(update_response["center"]["y"], 4);
    EXPECT_EQ(update_response["center"]["z"], 0);
    EXPECT_EQ(update_response["radius"], 2.5);
    EXPECT_EQ(update_response["normal"]["x"], 0);
    EXPECT_EQ(update_response["normal"]["y"], 0);
    EXPECT_EQ(update_response["normal"]["z"], -1);
    EXPECT_EQ(plane.get_circle_by_id(circle_id), created_circle);
}

TEST(CircleAction, RejectsMalformedRequests) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    ExpectInvalidArgument(action, json::object(), "Invalid Circle action request");
    ExpectInvalidArgument(action, json({3}), "Invalid Circle action request");
    ExpectInvalidArgument(action, {3, 0.5, {1, 2, 0}, 4, {0, 0, 1}}, "Invalid Circle action request");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {0, 0, 1}, 99}, "Circle creation request must contain center, radius, and normal");
    ExpectInvalidArgument(action, {3, 1, 1, {1, 2, 0}, 4}, "Circle update request must contain ID, center, radius, and normal");
    ExpectInvalidArgument(action, {3, 1, 1.5, {1, 2, 0}, 4, {0, 0, 1}}, "Circle update request must contain ID, center, radius, and normal");
}

TEST(CircleAction, RejectsInvalidCircleData) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    ExpectInvalidArgument(action, {3, 0, {1, 2}, 4, {0, 0, 1}}, "Circle center must be an array of three numbers");
    ExpectInvalidArgument(action, {3, 0, {1, 2, "0"}, 4, {0, 0, 1}}, "Circle center must be an array of three numbers");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, "4", {0, 0, 1}}, "Circle request must contain center, radius, and normal");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 0, {0, 0, 1}}, "Circle radius must be a positive number( > 1e-10 )");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, -1, {0, 0, 1}}, "Circle radius must be a positive number( > 1e-10 )");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 1e-10, {0, 0, 1}}, "Circle radius must be a positive number( > 1e-10 )");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {0, 0}}, "Circle normal must be an array of three numbers");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {0, 0, "1"}}, "Circle normal must be an array of three numbers");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {0, 0, INFINITY}}, "Circle normal components must be finite");
}

TEST(CircleAction, RejectsCircleOutsidePlaneOrWithWrongNormal) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    ExpectInvalidArgument(action, {3, 0, {1, 2, 3}, 4, {0, 0, 1}}, "Circle center must be on the active Plane");
    ExpectInvalidArgument(action, {3, 0, {45, 0, 0}, 10, {0, 0, 1}}, "Circle center must be on the active Plane");
    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {1, 0, 0}}, "Circle center must be on the active Plane");
}

TEST(CircleAction, RejectsMissingCircleAndUnknownOperation) {
    Plane plane(Point(0, 0, 0), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    ExpectInvalidArgument(action, {3, 1, 4000000001LL, {1, 2, 0}, 4, {0, 0, 1}}, "There is no Circle with ID - 4000000001 on the ACTIVE PLANE!");
    ExpectInvalidArgument(action, {3, 2, {1, 2, 0}, 4, {0, 0, 1}}, "Unknown Circle operation");
}

TEST(CircleAction, RequiresActivePlane) {
    Circle circle(Point(0, 0, 0), 1, Vector3D(0, 0, 1));
    CircleAction action(&circle);

    ExpectInvalidArgument(action, {3, 0, {1, 2, 0}, 4, {0, 0, 1}}, "There isn't any active Plane for Circle action");
}

TEST(CircleAction, RejectsCircleExtendingBeyondPlaneSquare) {
    Plane plane(Point(0, 0, -1), 100, Vector3D(1, 0, 0), Vector3D(0, 1, 0), Vector3D(0, 0, 1));
    CircleAction action(&plane);

    EXPECT_THROW(action.execute({3, 0, {45, 0, 0}, 10, {0, 0, 1}}), std::invalid_argument);
    EXPECT_NO_THROW(action.execute({3, 0, {20, 0, 0}, 10, {0, 0, 1}}));
}