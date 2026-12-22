# pragma once
#include "Plane.hpp"
#include <memory>
#include <vector>

class Manager{
    Manager() = default;
    std::vector<std::unique_ptr<Plane>> planes;
    Plane* active_plane = nullptr;
public:
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    static Manager& getInstance();
    void add_plane(const Point& center, double size, Vector3D direct1, Vector3D direct2, Vector3D cross_p);
    bool remove_plane(long long id);
    Plane* get_plane(long long id);
    Plane* get_active_plane();
    void save_active_plane();
    void set_active_plane(long long id);
    int get_planes_count() const;
    ~Manager() = default;
};