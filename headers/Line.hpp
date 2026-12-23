#ifndef LINE_H
#define LINE_H

#include <cmath>
#include "Point.hpp"

class Plane;

class Line {
public:
    Line(const Point& p1, const Point& p2);
    Line(const Vector3D& p1, const Vector3D& p2);
    double get_lenght();
    long long get_id() const;
    void update(double x1, double y1, double z1, double x2, double y2, double z2);
    Point get_p1() const;
    Point get_p2() const;
    Vector3D get_unit_l() const;
    void set_parent(Plane* p);
    Plane* get_parent();
    ~Line() = default;

private:
    Point m_p1;
    Point m_p2;
    long long m_id;
    Plane* parent;
    static long long id;
};

#endif