#include <iostream>
#include "Point.hpp"

long long Point::id = 1;

Point::Point(double x, double y, double z) : m_vector(x, y, z){
    m_id = id++;
}

Point::Point(Vector3D const& vector) : m_vector{vector} {
    m_id = id++;
}

bool Point::operator==(const Point& p){
    return (m_vector == p.get_vector());
}

Vector3D Point::get_unit(){
    return m_vector.get_unit();
}

double Point::get_lenght() const{
    return m_vector.get_lenght();
}

Vector3D Point::get_vector()const{
    return m_vector;
}

long long Point::get_id() const{
    return m_id;
}

bool Point::is_unit(){
    return m_vector.is_unit();
}

void Point::update(double x, double y, double z){
    m_vector.update(x, y, z);
}

Plane* Point::get_parent() {
    return parent;
}

void Point::set_parent(Plane* pl) {
    parent = pl;
}

void Point::update(const Vector3D& vec){
    m_vector = vec;
}