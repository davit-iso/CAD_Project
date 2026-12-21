#include "Plane.hpp"

#include <algorithm>

long long Plane::id = 6000000001;

Plane::Plane() : m_center(Point(0, 0, 0)), m_size(101), dir1(Vector3D(1, 0, 0)), dir2(Vector3D(0, 1, 0)), cross_product(Vector3D(0, 0, 1)) {
    m_plane_type = Front;
    m_id =id++;
}

Plane::Plane(const Point& center, double size, Vector3D direct1, Vector3D direct2, Vector3D cross_p) : m_plane_type(Front), m_center(center), m_size(size), dir1(direct1), dir2(direct2), cross_product(cross_p) {
    m_id = id++;
    if(cross_p == Vector3D(1, 0, 0)) m_plane_type == Right; // TODO chenge == 
    else if(cross_p == Vector3D(-1, 0, 0)) m_plane_type == Left;
    else if(cross_p == Vector3D(0, 1, 0)) m_plane_type == Top;
    else if(cross_p == Vector3D(0, -1, 0)) m_plane_type == Bottom;
    else if(cross_p == Vector3D(0, 0, 1)) m_plane_type == Front;
    else if(cross_p == Vector3D(0, 0, -1)) m_plane_type == Back;
    else{
        throw std::logic_error("Wrong cross product");
    }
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

}

Point* Plane::add_point(double x, double y, double z) {
    point_objects.push_back(std::make_unique<Point>(x, y, z));
    point_objects.back()->set_parent(this);
    return point_objects.back().get();
}

Line* Plane::add_line(const Point& start_point, const Point& end_point) {
    line_objects.push_back(std::make_unique<Line>(start_point, end_point));
    return line_objects.back().get();
}

Circle* Plane::add_circle(double x, double y, double z, double radius) {
    return add_circle(x, y, z, radius, cross_product);
}

Circle* Plane::add_circle(double x, double y, double z, double radius, Vector3D normal) {
    circle_objects.push_back(std::make_unique<Circle>(x, y, z, radius, normal));
    return circle_objects.back().get();
}

Point* Plane::get_point_by_id(long long id) {
    for(auto &p : point_objects) {
        if(p->get_id() == id) {
            return p.get();
        }
    }
    return nullptr;
}

Line* Plane::get_line_by_id(long long id) {
        for(auto &l : line_objects) {
        if(l->get_id() == id) {
            return l.get();
        }
    }
    return nullptr;
}

Circle* Plane::get_circle_by_id(long long id) {
    for(auto &c : circle_objects) {
        if(c->get_id() == id) {
            return c.get();
        }
    }
    return nullptr;
}

bool Plane::remove_object_by_id(long long id) {
    const auto erase_by_id = [id](auto& objects) {
        const auto it = std::find_if(objects.begin(), objects.end(), [id](const auto& object) {
            return object->get_id() == id;
        });
        if (it == objects.end()) {
            return false;
        }
        objects.erase(it);
        return true;
    };

    if (id >= 0 && id <= 2000000000LL) {
        return erase_by_id(point_objects);
    }
    if (id >= 2000000001LL && id <= 4000000000LL) {
        return erase_by_id(line_objects);
    }
    if (id >= 4000000001LL && id <= 6000000000LL) {
        return erase_by_id(circle_objects);
    }
    return false;
}

bool Plane::is_point_on_plane(double x, double y, double z) const{
    return (std::abs(x) < m_size / 2 && std::abs(y) < m_size / 2 && std::abs(z) < m_size/2) && 
           (std::abs(x * cross_product.get_x() + y * cross_product.get_y() + z * cross_product.get_z()) < 1e-10);

}