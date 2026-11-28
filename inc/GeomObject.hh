#ifndef GEOMOBJECT_HH
#define GEOMOBJECT_HH
#include "g3dVector.hh"
#include <mutex>

class GeomObject {
private:
    std::string Name;
    g3d::Vector _Pos_m;
    g3d::Vector _Orient_m;

    std::mutex _Guard;

public:
    GeomObject();
    const std::string &GetName() const;
    void SetName(const std::string &Name);
    const g3d::Vector GetPos_m() const;
    g3d::Vector &UsePos_m();
    const g3d::Vector GetOrient_m() const;
    g3d::Vector &UseOrient_m();

    std::mutex &UseGuard();
};

#endif