#ifndef POINT_H
#define POINT_H

#include "Vector3D.hpp"

class Point{
public:
    Point(double x, double y, double z);
    Point(Vector3D const& vector);
    Point(){};
    bool operator==(const Point& p);
    Vector3D get_unit();

    double get_lenght() const;
    Vector3D get_vector() const;
    int get_id() const;
    bool is_unit();
    void update(double x, double y, double z);
    void update(const Vector3D& vec);
    // double get_x() const;
    // double get_y() const;
    // double get_z() const;
    ~Point() = default;

    static int id;
private:
    Vector3D m_vector;
    int m_id;
};

#endif