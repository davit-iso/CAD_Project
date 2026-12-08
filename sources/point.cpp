#include <iostream>
#include "Point.hpp"

int Point::id = 1000;  // TODO: Make rase IDs collision in different types of entities.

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

int Point::get_id() const{
    return m_id;
}

bool Point::is_unit(){
    return m_vector.is_unit();
}

void Point::update(double x, double y, double z){
    m_vector.update(x, y, z);
}

void Point::update(const Vector3D& vec){
    m_vector = vec;
}