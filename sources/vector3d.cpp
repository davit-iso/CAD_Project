#include <iostream>
#include "Vector3D.hpp"

Vector3D::Vector3D(double x, double y, double z) : m_x{x}, m_y{y}, m_z{z} {}
Vector3D::Vector3D(){};

Vector3D Vector3D::get_unit(){
    return Vector3D(round_10(m_x/this->get_lenght()), round_10(m_y/this->get_lenght()), round_10(m_z/this->get_lenght()));
}

void Vector3D::update(double x, double y, double z){
    m_x = x;
    m_y = y;
    m_z = z;
    
}

bool Vector3D::operator==(const Vector3D& vect){
    m_x = round_10(m_x);
    m_y = round_10(m_y);
    m_z = round_10(m_z);
    if(m_x == round_10(vect.get_x()) && m_y == round_10(vect.get_y()) && m_z == round_10(vect.get_z())){
        return true;
    }
    return false;
}

bool Vector3D::is_unit(){
    double eps = 1e-10;
    if(std::abs(1 - this->get_lenght()) < eps){
        return true;
    }
    return false;
}

double Vector3D::get_x() const{
    return m_x;
}

double Vector3D::get_y() const{
    return m_y;
}

double Vector3D::get_z() const{
    return m_z;
}

double Vector3D::get_lenght() const{
    return sqrt(m_x*m_x + m_y*m_y + m_z*m_z);
}

double Vector3D::round_10(double value){
    return std::round(value * 1e10) / 1e10;
}