#include "Plane.hpp"

long long Plane::id = 6000000001;

Plane::Plane() : m_center(Point(0, 0, 0)), m_size(1), dir1(Vector3D(1, 0, 0)), dir2(Vector3D(0, 1, 0)), cross_product(Vector3D(0, 0, 1)) {
    m_plane_type = Front;
    m_id =id++;
}

Plane::Plane(const Point& center, double size, Vector3D direct1, Vector3D direct2, Vector3D cross_p) : m_plane_type(Front), m_center(center), m_size(size), dir1(direct1), dir2(direct2), cross_product(cross_p) {
    m_id = id++;
    // որոշել, թե ինչ տեսակի հարթություն է
}

double Plane::get_size() const {
    return m_size;
}

long long Plane::get_id() const {
    return m_id;
}

Point Plane::get_center() const {
    return m_center;
}

Vector3D Plane::get_cross_pr() const {
    return cross_product;
}

Vector3D Plane::get_dir1() const {
    return dir1;
}

Vector3D Plane::get_dir2() const {
    return dir2;
}

PlaneType Plane::get_plane_type() const {
    return m_plane_type;
}

void Plane::update() {
    // Update the plane's properties if needed
}

