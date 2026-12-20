#ifndef CIRCLE_H
#define CIRCLE_H

#include "Point.hpp"

class Plane;

class Circle {
public:
    Circle(const Point& c, double r, Vector3D norm);
    Circle(double d1, double d2, double d3, double r, Vector3D norm);
    Circle() = default;
    Point get_center() const;
    double get_rad() const;
    long long get_id() const;
    void update(const Point& p, double r, Vector3D norm);
    void update(double d1, double d2, double d3, double r, Vector3D norm);
    void set_parent(Plane* p);
    Vector3D get_normal() const;
    Plane* get_parent();
    ~Circle() = default;

private:
    Point m_center;
    Plane* parent;
    double m_rad;
    long long m_id;
    Vector3D normal;
    static long long id;
};

#endif