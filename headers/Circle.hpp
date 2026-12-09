#ifndef CIRCLE_H
#define CIRCLE_H

#include "Point.hpp"

class Shape;

class Circle : public Shape {
public:
    Circle(const Point& c, double r);
    Circle(double d1, double d2, double d3, double r);
    Circle() = default;
    Point get_center() const;
    double get_rad() const;
    long long get_id() const;
    bool is_point_on_circle(const Point& p);
    void update(const Point& p, double r);
    void update(double d1, double d2, double d3, double r);
    ~Circle() = default;
    //Line intersection
    //point in circle
    //circle intersection
    
private:
    Point m_center;
    double m_rad;
    long long m_id;
    static long long id;
};

#endif