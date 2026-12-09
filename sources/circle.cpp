#include <iostream>
#include "Circle.hpp"

long long Circle::id = 4000000001;

Circle::Circle(const Point& p, double r){
    m_center = p;
    m_rad = r;
    m_id = id++;
}

Circle::Circle(double d1, double d2, double d3, double r){
    m_center.update(d1, d2, d3);
    m_rad = r;
    m_id = id++;
}

Point Circle::get_center() const{
    return m_center;
}

double Circle::get_rad() const{
    return m_rad;
}

long long Circle::get_id() const{
    return m_id;
}

bool Circle::is_point_on_circle(const Point& p){
    if(Vector3D::round_10(((m_center.get_vector().get_x() - p.get_vector().get_x())*(m_center.get_vector().get_x() - p.get_vector().get_x()) + (m_center.get_vector().get_y() - p.get_vector().get_y())*(m_center.get_vector().get_y() - p.get_vector().get_y()) + (m_center.get_vector().get_z() - p.get_vector().get_z())*(m_center.get_vector().get_z() - p.get_vector().get_z()))) == Vector3D::round_10(m_rad)){
        return true;
    }
    return false;
}

void Circle::update(const Point& p, double r){
    m_center = p;
    m_rad = r;
}

void Circle::update(double d1, double d2, double d3, double r){
    m_center.update(d1, d2, d3);
    m_rad = r;
}
