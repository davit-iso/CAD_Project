#include <gtest/gtest.h>

#include "ActionDispatcher.hpp"

namespace {
json ValidPlaneRequest(double size = 100) {
    return {
        0,
        0,
        {1, 1, 0},
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        size
    };
}

void ExpectDispatcherFailure(const json& request, const std::string& error) {
    Manager& manager = Manager::getInstance();
    ActionDispatcher dispatcher(manager);

    const json response = dispatcher.dispatch(request);

    ASSERT_FALSE(response["success"].get<bool>());
    EXPECT_EQ(response["error"], error);
}
}

TEST(ActionDispatcher, RejectsMalformedRequests) {
    ExpectDispatcherFailure(json::object(), "Request must be an array");
    ExpectDispatcherFailure(json({0}), "Request must contain an action and operation");
    ExpectDispatcherFailure({0, 0.5}, "Unknown action: 0");
}

TEST(ActionDispatcher, RejectsInvalidPlaneCreationRequests) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);

    const json missing_element = {
        0, 0, {1, 1, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}
    };
    const json missing_element_response = dispatcher.dispatch(missing_element);
    ASSERT_FALSE(missing_element_response["success"].get<bool>());
    EXPECT_EQ(missing_element_response["error"],
              "Plane's Create action must contain 7 elements!");

    const json invalid_size = ValidPlaneRequest(99);
    const json invalid_size_response = dispatcher.dispatch(invalid_size);
    ASSERT_FALSE(invalid_size_response["success"].get<bool>());
    EXPECT_EQ(invalid_size_response["error"],
              "Please, read readme again, incorrect input for Plane!");

    const json invalid_center = {
        0, 0, {1, 1, 1}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 100
    };
    const json invalid_center_response = dispatcher.dispatch(invalid_center);
    ASSERT_FALSE(invalid_center_response["success"].get<bool>());
    EXPECT_EQ(invalid_center_response["error"],
              "Please, read readme again, incorrect input for Plane!");
}

TEST(ActionDispatcher, RejectsCreateWhenPlaneIsAlreadyActive) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);

    ASSERT_TRUE(dispatcher.dispatch(ValidPlaneRequest())["success"].get<bool>());

    const json response = dispatcher.dispatch(ValidPlaneRequest());

    ASSERT_FALSE(response["success"].get<bool>());
    EXPECT_EQ(response["error"], "There is an active Plane!!!");
    manager.save_active_plane();
}

TEST(ActionDispatcher, SavesAndSelectsExistingPlane) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);

    const json create_response = dispatcher.dispatch(ValidPlaneRequest(2000));
    ASSERT_TRUE(create_response["success"].get<bool>());
    const long long plane_id = create_response["result"]["ID"].get<long long>();

    const json save_response = dispatcher.dispatch({0, 1});
    ASSERT_TRUE(save_response["success"].get<bool>());
    EXPECT_EQ(save_response["result"], "The Plane saved successfully");
    EXPECT_EQ(manager.get_active_plane(), nullptr);

    const json select_response = dispatcher.dispatch({0, 2, plane_id});
    ASSERT_TRUE(select_response["success"].get<bool>());
    EXPECT_EQ(select_response["result"]["result"], "Plane selected successfully");
    EXPECT_EQ(manager.get_active_plane()->get_id(), plane_id);
    manager.save_active_plane();
}

TEST(ActionDispatcher, RejectsInvalidSaveAndSelectRequests) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);

    const json save_without_plane = dispatcher.dispatch({0, 1});
    ASSERT_FALSE(save_without_plane["success"].get<bool>());
    EXPECT_EQ(save_without_plane["error"],
              "Wrong input for Saving Plane, read readme again, please!");

    const json missing_id = dispatcher.dispatch({0, 2});
    ASSERT_FALSE(missing_id["success"].get<bool>());
    EXPECT_EQ(missing_id["error"],
              "Wrong input for Selecting Plane, read readme again, please!");

    const json nonexistent_id = dispatcher.dispatch({0, 2, 4000000001LL});
    ASSERT_FALSE(nonexistent_id["success"].get<bool>());
    EXPECT_EQ(nonexistent_id["error"], "Wrong ID while selecting Plane!");

    ASSERT_TRUE(dispatcher.dispatch(ValidPlaneRequest())["success"].get<bool>());
    const json select_with_active_plane = dispatcher.dispatch({0, 2, 1});
    ASSERT_FALSE(select_with_active_plane["success"].get<bool>());
    EXPECT_EQ(select_with_active_plane["error"],
              "Wrong input for Selecting Plane, read readme again, please!");
    manager.save_active_plane();
}

TEST(ActionDispatcher, RejectsUnknownPlaneOperation) {
    Manager& manager = Manager::getInstance();
    manager.save_active_plane();
    ActionDispatcher dispatcher(manager);

    const json response = dispatcher.dispatch({0, 99});

    ASSERT_FALSE(response["success"].get<bool>());
    EXPECT_EQ(response["error"], "Unknown Plane operation!");
}
