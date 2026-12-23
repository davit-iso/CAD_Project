#include <iostream>
#include "Line.hpp"

long long Line::id = 2000000001;

Line::Line(const Point& p1, const Point& p2) : m_p1{p1}, m_p2{p2} {
    m_id = id++;
}

Line::Line(const Vector3D& p1, const Vector3D& p2) : m_p1{p1}, m_p2{p2} {
    m_id = id++;
}

double Line::get_lenght() {
    double d1 = m_p1.get_vector().get_x() - m_p2.get_vector().get_x();
    double d2 = m_p1.get_vector().get_y() - m_p2.get_vector().get_y();
    double d3 = m_p1.get_vector().get_z() - m_p2.get_vector().get_z();

    return sqrt(d1*d1 + d2*d2 + d3*d3);
}

long long Line::get_id() const{
    return m_id;
}

Vector3D Line::get_unit_l() const{
    const double dx = m_p2.get_vector().get_x() - m_p1.get_vector().get_x();
    const double dy = m_p2.get_vector().get_y() - m_p1.get_vector().get_y();
    const double dz = m_p2.get_vector().get_z() - m_p1.get_vector().get_z();
    const double length = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (length <= 1e-10) {
        return Vector3D(0, 0, 0);
    }

    return Vector3D((dx / length), (dy / length), (dz / length));
}

void Line::update(double x1, double y1, double z1, double x2, double y2, double z2) {
    m_p1.update(x1, y1, z1);
    m_p2.update(x2, y2, z2);
}

Point Line::get_p1() const{
    return m_p1;
}

Point Line::get_p2() const{
    return m_p2;
}

void Line::set_parent(Plane* p) {
    parent = p;
}

Plane* Line::get_parent() {
    return parent;
}