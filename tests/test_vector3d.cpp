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

TEST(VectorOnly1, t1){
    Vector3D vec(1,1,0);
    EXPECT_FALSE(vec.only_1());
}

TEST(VectorOnly1, t2){
    Vector3D vec(0, -1, 0);
    EXPECT_TRUE(vec.only_1());
}

TEST(VectorScalarProd, t1){
    Vector3D vec1(1, 0, 0);
    Vector3D vec2(0, 1, 0);
    EXPECT_TRUE(vec1.scalar_product(vec2) == 0);
}

TEST(VectorScalarProd, t2){
    Vector3D vec1(1, 1, 0);
    Vector3D vec2(0, 1, 0);
    EXPECT_FALSE(vec1.scalar_product(vec2) == 0);
}

TEST(VectorScalarProd, t3){
    Vector3D vec1(5, -2, 0);
    Vector3D vec2(0, -1, 0);
    EXPECT_FALSE(vec1.scalar_product(vec2) < 1e-10);
}

TEST(VectorOpeEq, t1){
    Vector3D vec1(1, 1, 0);
    Vector3D vec2(1, 1, 0);
    EXPECT_TRUE(vec1 == vec2);
}

TEST(VectorOpeEq, t2){
    Vector3D vec1(1, 1, 0);
    Vector3D vec2(1, 1, 1);
    EXPECT_FALSE(vec1 == vec2);
}

TEST(VectorOpos, t1){
    Vector3D vec1(1, 1, 0);
    Vector3D vec2 = -vec1;
    Vector3D vec3 = -vec2;
    EXPECT_TRUE(vec1 == vec3);
}

TEST(VectorOpos, t2){
    Vector3D vec1(1, 1, 0);
    Vector3D vec2 = -vec1;
    EXPECT_TRUE(vec1 == -vec2);
}

TEST(VectorCrossProd, t1){
    Vector3D vec1(1, 0, 0);
    Vector3D vec2(0, 1, 0);
    Vector3D vec3(0, 0, 1);
    EXPECT_TRUE(vec3 == vec1.cross_prod(vec2));
}

TEST(VectorCrossProd, t2){
    Vector3D vec1(2, 3, 4);
    Vector3D vec2(5, 6, 7);
    Vector3D vec3(-3, 6, -3);
    EXPECT_TRUE(vec3 == vec1.cross_prod(vec2));
}

TEST(VectorCrossProd, t3){
    Vector3D vec1(2, 3, 4);
    Vector3D vec2(5, 6, 7);
    Vector3D vec3(-3, 6, -2);
    EXPECT_FALSE(vec3 == vec1.cross_prod(vec2));
}

TEST(VectorCrossProd, t4){
    Vector3D vec1(-1, 2, -3);
    Vector3D vec2(4, 0, -2);
    Vector3D vec3(-4, -14, -8);
    EXPECT_TRUE(vec3 == vec1.cross_prod(vec2));
}

TEST(VectorCrossProd, t5){
    Vector3D vec1(-1, 2, -3);
    Vector3D vec2(4, 0, -2);
    Vector3D vec3(-4, -14, -8);
    EXPECT_TRUE(-vec3 == vec2.cross_prod(vec1));
}

TEST(VectorCheckCenter, t1) {
    EXPECT_FALSE(Vector3D(1, 2, 3).check_center());
}

TEST(VectorCheckCenter, t2) {
    EXPECT_TRUE(Vector3D(0, 0, 0).check_center());
}

TEST(VectorCheckCenter, t3) {
    EXPECT_TRUE(Vector3D(0, 2.4, 3).check_center());
}
