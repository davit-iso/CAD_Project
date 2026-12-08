#include <iostream>
#include "Line.hpp"

int Line::id = 2000;

Line::Line(const Point& p1, const Point& p2) : m_p1{p1}, m_p2{p2} {
    m_id = id++;
}

double Line::get_lenght() {
    double d1 = m_p1.get_vector().get_x() - m_p2.get_vector().get_x();
    double d2 = m_p1.get_vector().get_y() - m_p2.get_vector().get_y();
    double d3 = m_p1.get_vector().get_z() - m_p2.get_vector().get_z();

    return sqrt(d1*d1 + d2*d2 + d3*d3);
}

double Line::get_lenght_2p(const Point& p1, const Point& p2){
    double d1 = p1.get_vector().get_x() - p2.get_vector().get_x();
    double d2 = p1.get_vector().get_y() - p2.get_vector().get_y();
    double d3 = p1.get_vector().get_z() - p2.get_vector().get_z();

    return sqrt(d1*d1 + d2*d2 + d3*d3);
}

int Line::get_id() const{
    return m_id;
}

Vector3D Line::get_unit_l() const{
    //if(std::abs((m_p2.get_x() - m_p1.get_x())/ ))
    double d1 = Vector3D::round_10(std::abs(m_p1.get_vector().get_x() - m_p2.get_vector().get_x()));
    double d2 = Vector3D::round_10(std::abs(m_p1.get_vector().get_y() - m_p2.get_vector().get_y()));
    double d3 = Vector3D::round_10(std::abs(m_p1.get_vector().get_z() - m_p2.get_vector().get_z()));

    return Vector3D(d1, d2, d3);
}

bool Line::is_paralel(const Line& l){
    Vector3D vec_oposite = get_unit_l();
    vec_oposite.update(vec_oposite.get_x() * (-1), vec_oposite.get_y() * (-1), vec_oposite.get_z() * (-1));
    return (get_unit_l() == l.get_unit_l() || vec_oposite == l.get_unit_l());
}

bool Line::is_uxxahayac(const Line& l){
    const Vector3D direction(
        m_p2.get_vector().get_x() - m_p1.get_vector().get_x(),
        m_p2.get_vector().get_y() - m_p1.get_vector().get_y(),
        m_p2.get_vector().get_z() - m_p1.get_vector().get_z()
    );
    const Vector3D other_direction(
        l.m_p2.get_vector().get_x() - l.m_p1.get_vector().get_x(),
        l.m_p2.get_vector().get_y() - l.m_p1.get_vector().get_y(),
        l.m_p2.get_vector().get_z() - l.m_p1.get_vector().get_z()
    );

    if (direction.get_lenght() == 0 || other_direction.get_lenght() == 0) {
        return false;
    }

    const double dot_product =
        direction.get_x() * other_direction.get_x() +
        direction.get_y() * other_direction.get_y() +
        direction.get_z() * other_direction.get_z();

    return Vector3D::round_10(dot_product) == 0;
}

bool Line::is_point_on_line(const Point& p){
    if((((m_p1.get_vector().get_x() - m_p2.get_vector().get_x()) / (m_p1.get_vector().get_x() - p.get_vector().get_x())) == (m_p1.get_vector().get_y() - (m_p2.get_vector().get_y() / (m_p1.get_vector().get_y() - p.get_vector().get_y())))) == (m_p1.get_vector().get_z() - m_p2.get_vector().get_z()) / (m_p1.get_vector().get_z() - p.get_vector().get_z()))
    {
        return true;
    }
    return false;
}

// void Line::cut_line(const Point& p){
//     bool tmp = is_point_on_line(p);
//     if(tmp){
//         if((this->get_lenght_2p(m_p1, p) + this->get_lenght_2p(m_p2, p)) > this->get_lenght())
//         {
//             return;
//         }
//         std::cout << "Select the point for cut(1 or 2), 0 - do nothing" << std::endl;
//         std::cout << "1 -" <<"\t";
//         m_p1.get_vector().show_coordinates();
//         std::cout << "2 -" <<"\t";
//         m_p2.get_vector().show_coordinates();
//         int t = -1;
//         while(t != 0 && t != 1 && t != 2){
//             std::cin >> t;
//             if(t != 0 && t != 1 && t != 2){
//                 std::cout << "Try again!" << std::endl;
//             }
//             else{
//                 if(t == 1){
//                     m_p1.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
//                 }
//                 else if(t == 2){
//                     m_p2.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
//                 }
//                 std::cout << "Done!" << std::endl;
//             }
//         }
//     }
// }

void Line::cut_line(double d1, double d2, double d3, bool flag){
    Point p(d1, d2, d3);
    bool tmp = is_point_on_line(p);
    if(tmp){
        if(Vector3D::round_10((this->get_lenght_2p(m_p1, p) + this->get_lenght_2p(m_p2, p))) != Vector3D::round_10(this->get_lenght()))
        {
            //Point isn't on excert
            return;
        }
        if(flag){
            m_p1.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
        else{
            m_p2.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
    }
}

void Line::cut_line(const Point& p, bool flag){
    bool tmp = is_point_on_line(p);
    if(tmp){
        if(Vector3D::round_10((this->get_lenght_2p(m_p1, p) + this->get_lenght_2p(m_p2, p))) != Vector3D::round_10(this->get_lenght()))
        {
            //Point isn't on excert
            return;
        }
        if(flag){
            m_p1.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
        else{
            m_p2.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
    }
}

void Line::extend(const Point& p, bool flag){
    bool tmp = is_point_on_line(p);
    if(tmp){
        if(Vector3D::round_10(this->get_lenght_2p(m_p1, p) + this->get_lenght_2p(m_p2, p)) > Vector3D::round_10(this->get_lenght()))
        {
            //Point isn't on excert
            return;
        }
        if(flag){
            m_p1.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
        else{
            m_p2.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
    }
}

void Line::extend(double d1, double d2, double d3, bool flag){
    Point p(d1, d2, d3);
    bool tmp = is_point_on_line(p);
    if(tmp){
        if(Vector3D::round_10(this->get_lenght_2p(m_p1, p) + this->get_lenght_2p(m_p2, p)) > Vector3D::round_10(this->get_lenght()))
        {
            //Point isn't on excert
            return;
        }
        if(flag){
            m_p1.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
        else{
            m_p2.update(p.get_vector().get_x(), p.get_vector().get_y(), p.get_vector().get_z());
        }
    }
}

Point Line::get_p1() const{
    return m_p1;
}

Point Line::get_p2() const{
    return m_p2;
}