# pragma once
#include "Plane.hpp"
#include <memory>
#include <vector>

class Manager{
public:
    Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    void add_plane(const Point& center, double size, Vector3D direct1, Vector3D direct2, Vector3D cross_p);
    void remove_plane(int id);
    Plane* get_plane(int id);
    ~Manager();
private:
    std::vector<std::unique_ptr<Plane>> planes;
};