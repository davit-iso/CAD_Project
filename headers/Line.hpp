#ifndef LINE_H
#define LINE_H

#include <cmath>
#include "Point.hpp"

class Plane;

class Line {
public:
    Line(const Point& p1, const Point& p2);
    double get_lenght();
    //double get_lenght_2p(const Point& p1, const Point& p2);
    long long get_id() const;
    //bool is_paralel(const Line& l);
    //bool is_point_on_line(const Point& p);
    //bool is_uxxahayac(const Line& l);
    //void cut_line(double d1, double d2, double d3, bool flag);
    //void extend(double d1, double d2, double d3, bool flag);
    //void cut_line(const Point& p, bool flag);
    //void extend(const Point& p, bool flag);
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