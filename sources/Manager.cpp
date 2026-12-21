#include "Manager.hpp"

#include <stdexcept>

Manager& Manager::getInstance(){
    static Manager instance;
    return instance;
}

void Manager::add_plane(const Point& center, double size, Vector3D direct1, Vector3D direct2, Vector3D cross_p) {
    planes.push_back(std::make_unique<Plane>(center, size, direct1, direct2, cross_p));
    if(!active_plane){
        active_plane = planes[planes.size() - 1].get();
    }
}

Plane* Manager::get_plane(long long id) {
    for (const auto& plane : planes) {
        if (plane->get_id() == id) {
            return plane.get();
        }
    }
    return nullptr;
}

bool Manager::remove_plane(long long id) {
    for(auto it = planes.begin(); it != planes.end(); ++it) {
        if ((*it)->get_id() == id) {
            if(it->get() ==  active_plane){
                active_plane = nullptr;
            }
            // if(planes.size() > 1){
            //     if(it == planes.end() - 1){
            //         active_plane = (--it)->get();
            //     } else {
            //         active_plane = (planes.end() - 1)->get();
            //     }
            // } else {
            //     active_plane = nullptr;
            // }
            planes.erase(it);
            return true;
        }
    }
    return false;
}

Plane* Manager::get_active_plane(){
    return active_plane;
}

void Manager::save_active_plane(){
    active_plane = nullptr;
}

void Manager::set_active_plane(long long id){
    if(active_plane == nullptr){
        Plane* tmp = get_plane(id);
        if(tmp) {
            active_plane = tmp;
            return;
        }
        throw std::logic_error("Wrong ID while selecting Plane!");
    }
    throw std::invalid_argument("Save ara active planed");
}
