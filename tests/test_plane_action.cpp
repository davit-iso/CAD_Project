#include <gtest/gtest.h>

#include "ActionDispatcher.hpp"

TEST(PlaneAction, CreatesPlaneFromRequestData) {
    Manager& manager = Manager::getInstance();
    ActionDispatcher dispatcher(manager);
    json request = {
        {"action", "plane"},
        {"data", {
            {"operation", "create_plane"},
            {"center", {{"x", 0}, {"y", 0}, {"z", 0}}},
            {"size", 10},
            {"dir1", {{"x", 1}, {"y", 0}, {"z", 2}}},
            {"dir2", {{"x", 1}, {"y", -0.5}, {"z", -0.5}}},
            {"cross_product", {{"x", 1}, {"y", 2.5}, {"z", -0.5}}}
        }}
    };

    json response = dispatcher.dispatch(request);

    ASSERT_TRUE(response["success"].get<bool>());
    EXPECT_EQ(
        response["result"]["result"],
        "Plane created successfully"
    );
}
