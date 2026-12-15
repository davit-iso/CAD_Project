#include <gtest/gtest.h>

#include "Line.hpp"
#include "Point.hpp"
#include "Vector3D.hpp"

// bool is_parallel_t(Line l1, Line l2){
//     Point vec1 = l1.get_p1(), vec2 = l1.get_p2(), vec3 = l2.get_p1(), vec4 = l2.get_p2();
//     double d1 = Vector3D::round_10((vec1.get_vector().get_x() - vec2.get_vector().get_x())/(vec3.get_vector().get_x() - vec4.get_vector().get_x()));
//     double d2 = Vector3D::round_10((vec1.get_vector().get_y() - vec2.get_vector().get_y())/(vec3.get_vector().get_y() - vec4.get_vector().get_y()));
//     double d3 = Vector3D::round_10((vec1.get_vector().get_z() - vec2.get_vector().get_z())/(vec3.get_vector().get_z() - vec4.get_vector().get_z()));
//     return ((d1 == d2) == d3);
// }

// TEST(LineParallel, t1){
//     Point vec1(1, 2, 3), vec2(3, 6, 5), vec3(0, -1, 4), vec4(3, 5, 7);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t2){
//     Point vec1(1, 2, 3), vec2(3, 4, 5), vec3(2, 1, 4), vec4(4, 5, 6);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t3){
//     Point vec1(1, 2, 3), vec2(3, 4, 5), vec3(2, 1, 3), vec4(4, 5, 6);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t4){
//     Point vec1(0, 1, 2), vec2(2, 4, 5), vec3(1, 2, 3), vec4(3, 5, 6);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t5){
//     Point vec1(1, 0, 2), vec2(3, 2, 4), vec3(4, 4, 3), vec4(4, 4, 3);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t6){
//     Point vec1(0, 0, 0), vec2(0, 0, 0), vec3(0, 0, 0), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t7){
//     Point vec1(1, 0, 2), vec2(3, 2, 4), vec3(4, 4, 3), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t8){
//     Point vec1(1, 0, 2), vec2(3, 2, 4), vec3(0, 0, 0), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t9){
//     Point vec1(1, 0, 2), vec2(0, 0, 0), vec3(0, 0, 0), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t10){
//     Point vec1(0, 0, 0), vec2(3, 2, 4), vec3(1, 1, 1), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineParallel, t11){
//     Point vec1(0, 0, 0), vec2(0, 0, 0), vec3(1, 1, 1), vec4(0, 0, 0);
//     Line l1(vec1, vec2), l2(vec3, vec4);
//     EXPECT_TRUE(is_parallel_t(l1, l2) == l1.is_paralel(l2));
// }

// TEST(LineCuting, t1){
//     Point p1(1, 1, 1);
//     Point p2(2, 2, 2);
//     Point p3(3, 3, 3);
//     Line l(p1, p3);
//     l.cut_line(p1, true);
//     //Point tmp = l.get_p1();
//     //EXPECT_TRUE(p1 == l.get_p1());
//     EXPECT_TRUE(p1 == l.get_p1());
// }

///////////////////////////Zero case
///////////////////////////(1, 1, 1) (1, 1, 1)