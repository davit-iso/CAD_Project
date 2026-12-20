#ifndef POINT_H
#define POINT_H

#include "Vector3D.hpp"

class Plane;

class Point {
public:
    Point(double x, double y, double z);
    Point(Vector3D const& vector);
    Point() : m_id(0){};
    bool operator==(const Point& p);
    Vector3D get_unit();

    double get_lenght() const;
    Vector3D get_vector() const;
    long long get_id() const;
    bool is_unit();
    void update(double x, double y, double z);
    void update(const Vector3D& vec);
    Plane* get_parent();
    void set_parent(Plane* pl);
    ~Point() = default;

private:
    Vector3D m_vector;
    Plane* parent;
    static long long id;
    long long m_id;
};

#endif