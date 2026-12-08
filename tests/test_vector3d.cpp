#include <gtest/gtest.h>

#include "Vector3D.hpp"

TEST(VectorTest, test1){
    Vector3D vec(1, 8, 6);
    EXPECT_FALSE(vec.is_unit());
}

TEST(VectorIsUnit, test2){
    Vector3D vec(1, 0, 0);
    EXPECT_TRUE(vec.is_unit());
}

