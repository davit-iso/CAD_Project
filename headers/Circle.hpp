#ifndef CIRCLE_H
#define CIRCLE_H

#include "Point.hpp"

class Circle{
public:
    Circle(const Point& c, double r);
    Circle(double d1, double d2, double d3, double r);
    Point get_center() const;
    double get_rad() const;
    int get_id() const;
    bool is_point_on_circle(const Point& p);
    void update(const Point& p, double r);
    void update(double d1, double d2, double d3, double r);
    static int id;
    ~Circle() = default;

    //Line intersection
    //point in circle
    //circle intersection
    
private:
    Point m_center;
    double m_rad;
    int m_id;

    
};

#endif