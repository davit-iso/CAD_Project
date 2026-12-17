#include <iostream>
#include "Vector3D.hpp"

Vector3D::Vector3D(double x, double y, double z) : m_x{x}, m_y{y}, m_z{z} {}
Vector3D::Vector3D(){};

Vector3D Vector3D::get_unit(){
    if(this->get_lenght() == 0){
        throw std::invalid_argument("Missing or invalid data");
    }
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

double Vector3D::scalar_product(const Vector3D& other) const {
    return round_10(m_x * other.get_x() + m_y * other.get_y() + m_z * other.get_z());
}

bool Vector3D::only_1() const {
    if((m_x != 0 && std::abs(m_x) != 1) || (m_y != 0 && std::abs(m_y) != 1) || (m_z != 0 && std::abs(m_z) != 1)){
        return false;
    }
    int count = 0;
    if(std::abs(m_x) == 1){
        ++count;
    }
        if(std::abs(m_y) == 1){
        ++count;
    }
        if(std::abs(m_z) == 1){
        ++count;
    }
    return count == 1;
}

Vector3D Vector3D::cross_prod(const Vector3D& other) const{
    double x = round_10(get_y()*other.get_z() - other.get_y()*get_z());
    double y = round_10(-1 * (get_x()*other.get_z() - get_z()*other.get_x()));
    double z = round_10(get_x()*other.get_y() - get_y()*other.get_x());
    return Vector3D(x, y, z);
}

bool Vector3D::check_center(){
    short count = 0;
    if(std::abs(m_x) > 1e-10) {
        ++count;
    }
    if(std::abs(m_y) > 1e-10) {
        ++count;
    }
    if(std::abs(m_z) > 1e-10) {
        ++count;
    }
    if(count > 2) {
        return false;
    }
    return true;
}

Vector3D Vector3D::operator-(){
    return Vector3D(-m_x, -m_y, -m_z);
}