#include <iostream>
#include <cmath>
#include "Circle.hpp"

long long Circle::id = 4000000001;

Circle::Circle(const Point& p, double r, Vector3D norm) : m_center(p), m_rad(r), normal(norm){
    m_id = id++;
}

Circle::Circle(double d1, double d2, double d3, double r, Vector3D norm) : m_center(d1, d2, d3), m_rad(r), normal(norm){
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

Vector3D Circle::get_normal() const{
    return normal;
}

void Circle::set_parent(Plane* p){
    parent = p;
}

Plane* Circle::get_parent(){
    return parent;
}

void Circle::update(const Point& p, double r, Vector3D norm){
    m_center = p;
    m_rad = r;
    normal = norm;
}

void Circle::update(double d1, double d2, double d3, double r, Vector3D norm){
    m_center.update(d1, d2, d3);
    m_rad = r;
    normal = norm;
}
