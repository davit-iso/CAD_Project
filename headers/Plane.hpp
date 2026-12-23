#ifndef PLANE_H
#define PLANE_H

#include <Line.hpp>
#include <Circle.hpp>
#include <unordered_map>
#include <memory>
#include <vector>
#include <stdexcept>

enum PlaneType{
    Front = 1,
    Back = 2,
    Top = 3,
    Bottom = 4,
    Left = 5,
    Right = 6
};

class Plane{
public:
    Plane();
    Plane(const Point& center, double size, const Vector3D& direct1, const Vector3D& direct2, const Vector3D& cross_p);
    double get_size() const;
    Point get_center() const;
    Vector3D get_cross_pr() const;
    Vector3D get_dir1() const;
    Vector3D get_dir2() const;
    long long get_id() const;
    PlaneType get_plane_type() const;
    void update();
    Point* add_point(double x, double y, double z);
    Line* add_line(const Vector3D& start_point, const Vector3D& end_point);
    Circle* add_circle(double x, double y, double z, double radius);
    Circle* add_circle(double x, double y, double z, double radius, Vector3D normal);
    Point* get_point_by_id(long long id);
    Line* get_line_by_id(long long id);
    Circle* get_circle_by_id(long long id);
    bool remove_object_by_id(long long id);
    bool is_point_on_plane(double x, double y, double z) const;
    ~Plane() = default;


private:
    std::vector<std::unique_ptr<Point>> point_objects;
    std::vector<std::unique_ptr<Line>> line_objects;
    std::vector<std::unique_ptr<Circle>> circle_objects;
    PlaneType m_plane_type;
    Point m_center;
    Vector3D dir1;
    Vector3D dir2;
    Vector3D cross_product;
    double m_size;
    long long m_id;
    static long long id;
};

#endif