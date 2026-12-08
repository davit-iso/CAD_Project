#ifndef LINE_H
#define LINE_H

#include <cmath>
#include "Point.hpp"

class Line{
public:
    Line(const Point& p1, const Point& p2);
    

    double get_lenght();
    double get_lenght_2p(const Point& p1, const Point& p2);
    int get_id() const;
    bool is_paralel(const Line& l);
    bool is_point_on_line(const Point& p);
    bool is_uxxahayac(const Line& l);
    //void cut_line(const Point& p);
    void cut_line(double d1, double d2, double d3, bool flag);
    void extend(double d1, double d2, double d3, bool flag);
    void cut_line(const Point& p, bool flag);
    void extend(const Point& p, bool flag);
    //void extend(const Point& p);
    Point get_p1() const;
    Point get_p2() const;
    Vector3D get_unit_l() const;
    ~Line() = default;

    static int id;
private:
    Point m_p1;
    Point m_p2;
    int m_id;
    

};

#endif