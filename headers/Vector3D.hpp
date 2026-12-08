#ifndef VECTOR_3D_H
#define VECTOR_3D_H

#include <cmath>

class Vector3D {
public:
    Vector3D(double x, double y, double z);
    Vector3D();
    Vector3D get_unit();
    double get_x() const;
    double get_y() const;
    double get_z() const;
    double get_lenght() const;
    int get_vector_count() const;
    bool operator==(const Vector3D& vect);
    bool is_unit();
    void update(double x, double y, double z);
    static double round_10(double value);
    ~Vector3D() = default;
private:
    double m_x;
    double m_y;
    double m_z;
};

#endif